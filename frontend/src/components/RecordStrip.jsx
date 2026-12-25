import { useEffect, useState } from 'react';
import { CalendarRange, Database, Download, Radio } from 'lucide-react';
import { api } from '../utils/api';

// One row that answers two questions for the selected node:
// is the live packet stream flowing, and is every reading being kept?
// Counts come from the server (GET /api/v1/export/summary), not from the page.

function ago(ms) {
  if (ms == null) return '—';
  const s = Math.max(0, Math.round(ms / 1000));
  if (s < 60) return `${s}s ago`;
  const m = Math.round(s / 60);
  return m < 60 ? `${m} min ago` : `${Math.round(m / 60)} h ago`;
}

function when(iso) {
  if (!iso) return '—';
  const d = new Date(iso);
  return Number.isNaN(d.getTime()) ? '—' : d.toLocaleString([], { dateStyle: 'medium', timeStyle: 'short' });
}

// Value for <input type="datetime-local"> in the browser's own time zone.
function toLocalInput(d) {
  const pad = (n) => String(n).padStart(2, '0');
  return `${d.getFullYear()}-${pad(d.getMonth() + 1)}-${pad(d.getDate())}T${pad(d.getHours())}:${pad(d.getMinutes())}`;
}

export default function RecordStrip({ nodeId, nodeName, isPhysicalNode, connected, packets, lastPacketAt, offline = false }) {
  const [summary, setSummary] = useState(null);
  const [now, setNow] = useState(Date.now());
  const [rangeOpen, setRangeOpen] = useState(false);
  const [fromVal, setFromVal] = useState(() => toLocalInput(new Date(Date.now() - 24 * 3600 * 1000)));
  const [toVal, setToVal] = useState(() => toLocalInput(new Date()));
  const [rangeCount, setRangeCount] = useState(null);
  const fromTs = fromVal ? new Date(fromVal) : null;
  // The end minute is included in full
  const toTs = toVal ? new Date(new Date(toVal).getTime() + 59999) : null;
  const rangeBad = fromTs && toTs && fromTs > toTs;

  useEffect(() => {
    if (!rangeOpen || !nodeId || rangeBad) { setRangeCount(null); return undefined; }
    let alive = true;
    const t = setTimeout(() => {
      api.getExportSummary(nodeId, { fromTs, toTs }).then((d) => alive && setRangeCount(d?.count ?? null)).catch(() => {});
    }, 250);
    return () => { alive = false; clearTimeout(t); };
    // eslint-disable-next-line react-hooks/exhaustive-deps
  }, [rangeOpen, nodeId, fromVal, toVal]);

  useEffect(() => {
    if (!nodeId) return undefined;
    let alive = true;
    const load = () => api.getExportSummary(nodeId).then((d) => alive && setSummary(d)).catch(() => {});
    setSummary(null);
    load();
    const t = setInterval(load, 10000);
    return () => { alive = false; clearInterval(t); };
  }, [nodeId]);

  useEffect(() => {
    const t = setInterval(() => setNow(Date.now()), 1000);
    return () => clearInterval(t);
  }, []);

  const age = lastPacketAt ? now - lastPacketAt : null;
  // Physical node posts every 5 s; flag the stream as quiet after 3 missed packets.
  const quiet = connected && age != null && age > 15000;
  const tone = offline ? 'bg-rose-500' : !connected ? 'bg-slate-400' : quiet ? 'bg-amber-500' : 'bg-emerald-500';
  const label = offline ? 'Offline' : !connected ? 'Reconnecting' : quiet ? 'Quiet' : 'Streaming';

  return (
    <div className="tech-card p-3 flex flex-wrap items-center gap-x-6 gap-y-3">
      <div className={`flex items-center gap-3 min-w-[220px] ${offline ? 'opacity-50 grayscale' : ''}`}>
        <span className="w-9 h-9 rounded-xl bg-violet-50 border border-violet-100 text-violet-600 flex items-center justify-center shrink-0">
          <Radio size={16} />
        </span>
        <div className="min-w-0">
          <div className="text-[12px] text-slate-500">Live packet stream</div>
          <div className="flex items-center gap-2 text-[13px] font-semibold text-slate-900">
            <span className="relative flex h-2 w-2">
              {connected && !quiet && !offline && <span className={`animate-ping absolute inline-flex h-full w-full rounded-full ${tone} opacity-60`} />}
              <span className={`relative inline-flex rounded-full h-2 w-2 ${tone}`} />
            </span>
            {label}
            <span className="font-normal text-slate-500">· {packets} {packets === 1 ? 'packet' : 'packets'} · last {ago(age)}</span>
          </div>
        </div>
      </div>

      <div className="flex items-center gap-3 min-w-[240px]">
        <span className="w-9 h-9 rounded-xl bg-emerald-50 border border-emerald-100 text-emerald-600 flex items-center justify-center shrink-0">
          <Database size={16} />
        </span>
        <div className="min-w-0">
          <div className="text-[12px] text-slate-500">
            Stored for {nodeName || 'this node'}{isPhysicalNode ? ' (physical)' : ''}
          </div>
          <div className="text-[13px] font-semibold text-slate-900">
            {summary ? `${Number(summary.count).toLocaleString()} readings` : '…'}
            {summary?.count > 0 && (
              <span className="font-normal text-slate-500"> · {when(summary.first)} to {when(summary.last)}</span>
            )}
          </div>
        </div>
      </div>

      <div className="flex items-center gap-2 ml-auto">
        <button
          className={`tech-btn ${rangeOpen ? '!border-violet-300 !text-violet-700' : ''}`}
          disabled={!nodeId}
          onClick={() => setRangeOpen((v) => !v)}
          title="Download only the readings between two dates and times"
        >
          <CalendarRange size={13} />
          <span>Date and time range</span>
        </button>
        <button
          className="tech-btn"
          disabled={!nodeId || summary?.count === 0}
          onClick={() => api.exportCSV(nodeId)}
          title="Every reading stored for this node, with date and time, all columns"
        >
          <Download size={13} />
          <span>Download all</span>
        </button>
      </div>

      {rangeOpen && (
        <div className="basis-full flex flex-wrap items-end gap-3 pt-3 border-t border-slate-200/70 ss-swap">
          <label className="text-[12px] text-slate-500 flex flex-col gap-1">
            From
            <input type="datetime-local" className="tech-input text-[12.5px]" value={fromVal} max={toVal || undefined}
              onChange={(e) => setFromVal(e.target.value)} />
          </label>
          <label className="text-[12px] text-slate-500 flex flex-col gap-1">
            To
            <input type="datetime-local" className="tech-input text-[12.5px]" value={toVal} min={fromVal || undefined}
              onChange={(e) => setToVal(e.target.value)} />
          </label>
          <div className="flex gap-1.5 pb-0.5">
            {[['Last hour', 1], ['Last 24 h', 24], ['Last 7 days', 168]].map(([lab, h]) => (
              <button key={lab} className="tech-btn !py-1 !px-2 text-[11.5px]"
                onClick={() => { setFromVal(toLocalInput(new Date(Date.now() - h * 3600 * 1000))); setToVal(toLocalInput(new Date())); }}>
                {lab}
              </button>
            ))}
          </div>
          <div className="text-[12.5px] text-slate-600 pb-1.5">
            {rangeBad ? <span className="text-rose-600">"From" is after "To"</span>
              : rangeCount == null ? '…' : `${Number(rangeCount).toLocaleString()} readings in this range`}
          </div>
          <button
            className="tech-btn tech-btn-primary ml-auto"
            disabled={!nodeId || rangeBad || !rangeCount}
            onClick={() => api.exportCSV(nodeId, { fromTs, toTs })}
            title="Times are your local time; the file has UTC and local date/time columns"
          >
            <Download size={13} />
            <span>Download range</span>
          </button>
        </div>
      )}
    </div>
  );
}
