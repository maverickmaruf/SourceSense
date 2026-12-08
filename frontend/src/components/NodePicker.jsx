import { useEffect, useMemo, useRef, useState } from 'react';
import { Check, ChevronDown, Cpu, Radio, Search, X } from 'lucide-react';
import { STATUS_STYLE, agoLabel } from '../utils/useNodeStatus';
import { getAQIInfo } from '../utils/aqiColors';
import { isPhysicalNode } from '../utils/nodeKind';

// Short, scannable label for a node, plus an optional tag and place.
// "Live ESP32 node (physical) · IIT Bombay" -> { short: "ESP32 node", place: "IIT Bombay" }
// "Kanjurmarg station (sensor fault)"      -> { short: "Kanjurmarg station", tag: "Sensor fault" }
const ABBREV = [
  [/\bindustrial estate\b/i, 'Ind. Estate'],
  [/\bindustrial belt\b/i, 'Ind. Belt'],
  [/\bindustrial area\b/i, 'Ind. Area'],
  [/\bredevelopment\b/i, 'Redev.'],
  [/\bjunction\b/i, 'Jn.'],
  [/\bCentral Avenue\b/i, 'Central Ave'],
];
const KIND_TAGS = /^(physical|simulated)$/i;
function nodeLabel(name = '') {
  let [main, ...rest] = name.split(' · ');
  const place = rest.join(' · ');
  let tag = '';
  main = main.replace(/\s*\(([^)]+)\)\s*/g, (_, t) => {
    if (!KIND_TAGS.test(t.trim())) tag = t.trim().replace(/^./, (c) => c.toUpperCase());
    return ' ';
  }).trim();
  main = main.replace(/^Live\s+/i, '').replace(/\s+demo node$/i, ' demo').replace(/^(.+?)\s+node$/i, (m, a) => (a.split(' ').length > 1 && !/ESP32/i.test(a) ? a : m));
  ABBREV.forEach(([re, rep]) => { main = main.replace(re, rep); });
  return { short: main, place, tag };
}

const STATUS_RANK = { live: 0, delayed: 1, offline: 2, never: 3 };

// Same test the backend uses for the judge demo node (readings.py)
const isJudgeNode = (n) => /judge/i.test(n?.name || '') || ['Demo', 'Judge'].includes(n?.zone);

const FILTERS = [
  { id: 'all', label: 'All' },
  { id: 'live', label: 'Live' },
  { id: 'physical', label: 'Hardware' },
  { id: 'simulated', label: 'Simulated' },
];

function StatusDot({ status, size = 8 }) {
  const st = STATUS_STYLE[status] || STATUS_STYLE.never;
  return (
    <span className="relative inline-flex shrink-0" style={{ width: size, height: size }}>
      {status === 'live' && <span className={`animate-ping absolute inset-0 rounded-full ${st.dot} opacity-50`} />}
      <span className={`relative inline-flex rounded-full w-full h-full ${st.dot} ring-2 ring-white`} />
    </span>
  );
}

// AQI chip in the CPCB colour. A node that is not live shows its last value
// faded, so an old number never reads as current.
function AqiChip({ aqi, stale }) {
  if (aqi == null) return <span className="text-[11px] text-slate-400 tabular-nums w-[46px] text-right">—</span>;
  const info = getAQIInfo(aqi);
  return (
    <span
      className={`inline-flex items-center justify-center min-w-[46px] rounded-full px-2 py-[3px] text-[11px] font-bold tabular-nums ${stale ? 'opacity-45' : ''}`}
      style={{ background: `${info.color}1f`, color: info.color, boxShadow: `inset 0 0 0 1px ${info.color}40` }}
      title={stale ? `Last reading: AQI ${aqi} (${info.label}), node not live` : `AQI ${aqi} · ${info.label}`}
    >
      {aqi}
    </span>
  );
}

/**
 * Node switcher for the overview header: a glass popover with search, filters,
 * live status and the latest AQI for every node. Keyboard: arrows, Enter, Esc.
 */
export default function NodePicker({ nodes, selectedNodeId, onSelect, statusById = {}, latestReadings = {}, ageNow = () => null }) {
  const [open, setOpen] = useState(false);
  const [query, setQuery] = useState('');
  const [filter, setFilter] = useState('all');
  const [cursor, setCursor] = useState(0);
  const rootRef = useRef(null);
  const searchRef = useRef(null);
  const listRef = useRef(null);

  const statusOf = (id) => statusById[id]?.status || 'never';

  const counts = useMemo(() => ({
    all: nodes.length,
    live: nodes.filter((n) => statusOf(n.id) === 'live').length,
    physical: nodes.filter((n) => isPhysicalNode(n)).length,
    simulated: nodes.filter((n) => !isPhysicalNode(n)).length,
  // eslint-disable-next-line react-hooks/exhaustive-deps
  }), [nodes, statusById]);

  // Hardware first, then the judge demo node, then live before stale, then by name
  const groups = useMemo(() => {
    const q = query.trim().toLowerCase();
    const match = (n) => {
      if (filter === 'live' && statusOf(n.id) !== 'live') return false;
      if (filter === 'physical' && !isPhysicalNode(n)) return false;
      if (filter === 'simulated' && isPhysicalNode(n)) return false;
      if (!q) return true;
      return `${n.name} ${n.id} ${n.description || ''}`.toLowerCase().includes(q);
    };
    // The judge demo node is pinned to the top of the simulated group, so it
    // sits second in the list, right after the hardware node.
    const sort = (a, b) => (isJudgeNode(b) - isJudgeNode(a))
      || (STATUS_RANK[statusOf(a.id)] - STATUS_RANK[statusOf(b.id)])
      || a.name.localeCompare(b.name);
    const list = nodes.filter(match);
    return [
      { key: 'hw', label: 'Hardware', icon: Cpu, items: list.filter((n) => isPhysicalNode(n)).sort(sort) },
      { key: 'sim', label: 'Simulated city network', icon: Radio, items: list.filter((n) => !isPhysicalNode(n)).sort(sort) },
    ].filter((g) => g.items.length > 0);
  // eslint-disable-next-line react-hooks/exhaustive-deps
  }, [nodes, statusById, query, filter]);

  const flat = useMemo(() => groups.flatMap((g) => g.items), [groups]);
  const selected = nodes.find((n) => n.id === selectedNodeId);

  // Open: focus search and put the cursor on the selected node
  useEffect(() => {
    if (!open) return;
    const idx = flat.findIndex((n) => n.id === selectedNodeId);
    setCursor(idx >= 0 ? idx : 0);
    requestAnimationFrame(() => searchRef.current?.focus());
  // eslint-disable-next-line react-hooks/exhaustive-deps
  }, [open]);

  useEffect(() => { if (cursor >= flat.length) setCursor(Math.max(0, flat.length - 1)); }, [flat.length, cursor]);

  // Close on outside click
  useEffect(() => {
    if (!open) return;
    const onDown = (e) => { if (!rootRef.current?.contains(e.target)) setOpen(false); };
    document.addEventListener('mousedown', onDown);
    return () => document.removeEventListener('mousedown', onDown);
  }, [open]);

  // Keep the cursor row in view
  useEffect(() => {
    if (!open) return;
    listRef.current?.querySelector(`[data-idx="${cursor}"]`)?.scrollIntoView({ block: 'nearest' });
  }, [cursor, open]);

  const choose = (n) => {
    if (!n) return;
    onSelect(n.id);
    setOpen(false);
    setQuery('');
  };

  const onKeyDown = (e) => {
    if (e.key === 'ArrowDown') { e.preventDefault(); setCursor((c) => Math.min(flat.length - 1, c + 1)); }
    else if (e.key === 'ArrowUp') { e.preventDefault(); setCursor((c) => Math.max(0, c - 1)); }
    else if (e.key === 'Enter') { e.preventDefault(); choose(flat[cursor]); }
    else if (e.key === 'Escape') { e.preventDefault(); setOpen(false); }
  };

  const selStatus = statusOf(selectedNodeId);
  const selName = nodeLabel(selected?.name);
  const selAqi = latestReadings[selectedNodeId]?.aqi;

  let rowIdx = -1;

  return (
    <div ref={rootRef} className="relative z-40">
      <button
        type="button"
        data-testid="node-picker-trigger"
        aria-haspopup="listbox"
        aria-expanded={open}
        onClick={() => setOpen((o) => !o)}
        onKeyDown={(e) => { if (!open && (e.key === 'ArrowDown' || e.key === 'Enter' || e.key === ' ')) { e.preventDefault(); setOpen(true); } }}
        className={`ss-picker-trigger group ${open ? 'is-open' : ''}`}
      >
        <span className="ss-picker-icon">
          {isPhysicalNode(selected) ? <Cpu size={15} /> : <Radio size={15} />}
        </span>
        <span className="flex flex-col items-start min-w-0 text-left leading-tight">
          <span className="text-[10.5px] font-semibold text-violet-600 flex items-center gap-1.5">
            <StatusDot status={selStatus} size={6} />
            {isPhysicalNode(selected) ? 'Hardware node' : 'Simulated node'} · {(STATUS_STYLE[selStatus] || STATUS_STYLE.never).label}
          </span>
          <span className="text-[13px] font-semibold text-slate-900 truncate max-w-[220px]">{selName.short || 'Choose a node'}</span>
          {selName.place && <span className="text-[11px] text-slate-500 truncate max-w-[220px]">{selName.place}</span>}
        </span>
        <span className="ml-auto flex items-center gap-2 pl-2">
          <AqiChip aqi={selAqi} stale={selStatus !== 'live'} />
          <ChevronDown size={16} className={`text-slate-400 transition-transform duration-300 ${open ? 'rotate-180 text-violet-600' : 'group-hover:text-slate-600'}`} />
        </span>
      </button>

      {open && (
        <div className="ss-picker-panel" role="dialog" aria-label="Choose a node">
          {/* Search */}
          <div className="p-3 pb-2">
            <div className="ss-picker-search">
              <Search size={14} className="text-slate-400 shrink-0" />
              <input
                ref={searchRef}
                value={query}
                onChange={(e) => { setQuery(e.target.value); setCursor(0); }}
                onKeyDown={onKeyDown}
                placeholder="Search by name, place or id"
                className="flex-1 bg-transparent outline-none text-[13px] text-slate-800 placeholder:text-slate-400"
                aria-controls="ss-node-list"
              />
              {query && (
                <button type="button" onClick={() => { setQuery(''); searchRef.current?.focus(); }} className="text-slate-400 hover:text-slate-700" aria-label="Clear search">
                  <X size={14} />
                </button>
              )}
            </div>
            {/* Filters */}
            <div className="flex items-center gap-1 mt-2.5 p-1 rounded-full bg-white/50 border border-white/90">
              {FILTERS.map((f) => (
                <button
                  key={f.id}
                  type="button"
                  onClick={() => { setFilter(f.id); setCursor(0); searchRef.current?.focus(); }}
                  className={`flex-1 flex items-center justify-center gap-1.5 rounded-full px-2.5 py-1 text-[11.5px] font-semibold transition-all ${
                    filter === f.id ? 'bg-white text-violet-700 shadow-[0_4px_12px_-4px_rgba(106,76,226,0.35)]' : 'text-slate-500 hover:text-slate-800'
                  }`}
                >
                  {f.label}
                  <span className={`text-[10.5px] tabular-nums ${filter === f.id ? 'text-violet-500' : 'text-slate-400'}`}>{counts[f.id]}</span>
                </button>
              ))}
            </div>
          </div>

          {/* List */}
          <div ref={listRef} id="ss-node-list" role="listbox" className="max-h-[380px] overflow-y-auto px-2 pb-2">
            {groups.length === 0 && (
              <div className="py-10 text-center text-[12.5px] text-slate-500">No node matches “{query}”.</div>
            )}
            {groups.map((g) => (
              <div key={g.key} className="mb-1">
                <div className="flex items-center gap-1.5 px-2.5 pt-2 pb-1.5 text-[11px] font-semibold text-slate-500">
                  <g.icon size={12} className="text-violet-500" />
                  {g.label}
                  <span className="text-slate-400 font-medium">· {g.items.length}</span>
                </div>
                {g.items.map((n) => {
                  rowIdx += 1;
                  const idx = rowIdx;
                  const st = statusOf(n.id);
                  const { short, place, tag } = nodeLabel(n.name);
                  const isSel = n.id === selectedNodeId;
                  const isCur = idx === cursor;
                  const age = ageNow(n.id);
                  const when = st === 'never' ? 'no data' : agoLabel(age).replace(' ago', '').replace(' ', '');
                  return (
                    <button
                      key={n.id}
                      type="button"
                      role="option"
                      aria-selected={isSel}
                      data-idx={idx}
                      onMouseEnter={() => setCursor(idx)}
                      onClick={() => choose(n)}
                      title={`${n.name} · ${(STATUS_STYLE[st] || STATUS_STYLE.never).label}`}
                      className={`ss-picker-row ${isCur ? 'is-cursor' : ''} ${isSel ? 'is-selected' : ''}`}
                    >
                      <StatusDot status={st} />
                      <span className="flex-1 min-w-0 flex items-center gap-1.5 text-left">
                        <span className="text-[13px] font-semibold text-slate-800 truncate min-w-[60px]">{short}</span>
                        {tag && <span className="ss-picker-tag">{tag}</span>}
                        {place && <span className="text-[11.5px] text-slate-400 truncate hidden sm:inline shrink-[4] min-w-0">· {place}</span>}
                      </span>
                      <span className={`text-[11px] tabular-nums shrink-0 w-[42px] text-right ${(STATUS_STYLE[st] || STATUS_STYLE.never).text}`}>{when}</span>
                      <AqiChip aqi={latestReadings[n.id]?.aqi} stale={st !== 'live'} />
                      <span className="w-4 shrink-0 flex justify-center">
                        {isSel && <Check size={14} className="text-violet-600" />}
                      </span>
                    </button>
                  );
                })}
              </div>
            ))}
          </div>

          {/* Footer */}
          <div className="flex items-center justify-between gap-3 px-4 py-2.5 border-t border-white/80 bg-white/35 text-[11px] text-slate-500">
            <span className="flex items-center gap-1.5">
              <kbd className="ss-kbd">↑</kbd><kbd className="ss-kbd">↓</kbd> move
              <kbd className="ss-kbd ml-1.5">Enter</kbd> select
              <kbd className="ss-kbd ml-1.5">Esc</kbd> close
            </span>
            <span className="whitespace-nowrap">Faded AQI = last reading</span>
          </div>
        </div>
      )}
    </div>
  );
}
