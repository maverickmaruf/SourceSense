import React, { useState, useMemo } from 'react';
import { format } from 'date-fns';
import { Filter, Download, ChevronUp, ChevronDown, CheckCircle, Zap } from 'lucide-react';
import QualityFlagBadge from './QualityFlagBadge';
import { humanize, sourceLabel } from '../utils/format';
import { isPhysicalNode } from '../utils/nodeKind';

export default function EventLogTable({ events = [], onExport, nodes = [] }) {
  const nodeById = useMemo(() => Object.fromEntries(nodes.map((n) => [n.id, n])), [nodes]);
  const [filterAction, setFilterAction] = useState('');
  const [filterFlag, setFilterFlag] = useState('');
  const [sortDir, setSortDir] = useState('desc');

  const filtered = useMemo(() => {
    let e = [...events];
    if (filterAction) e = e.filter((ev) => ev.relay_action === filterAction);
    if (filterFlag) {
      e = e.filter((ev) => {
        const flags = ev.quality_flags || {};
        return (
          Object.values(flags).includes(filterFlag) ||
          Object.keys(flags).some((k) => k.startsWith('mq') && flags[k] === filterFlag)
        );
      });
    }
    e.sort((a, b) => {
      const d = new Date(a.timestamp) - new Date(b.timestamp);
      return sortDir === 'desc' ? -d : d;
    });
    return e;
  }, [events, filterAction, filterFlag, sortDir]);

  return (
    <div className="space-y-3">
      {/* Controls Bar */}
      <div className="flex items-center justify-between flex-wrap gap-3 pb-3 border-b border-slate-100">
        <div className="flex items-center gap-2">
          <div className="w-6 h-6 rounded-lg bg-violet-50 text-violet-600 flex items-center justify-center">
            <Filter size={13} />
          </div>
          <span className="text-xs font-extrabold text-slate-800 uppercase tracking-wide">
            Action events
          </span>
          <span className="text-[10px] font-mono font-bold text-slate-600 bg-slate-100/90 px-2 py-0.5 rounded-md border border-slate-200">
            {filtered.length} records
          </span>
        </div>

        <div className="flex gap-2 flex-wrap items-center">
          <select
            className="tech-select font-mono text-xs"
            value={filterAction}
            onChange={(e) => setFilterAction(e.target.value)}
          >
            <option value="">All actions</option>
            <option value="ON">Action dispatched</option>
            <option value="OFF">Action stood down</option>
          </select>

          <select
            className="tech-select font-mono text-xs"
            value={filterFlag}
            onChange={(e) => setFilterFlag(e.target.value)}
          >
            <option value="">All data quality flags</option>
            <option value="failed_read">Failed read</option>
            <option value="sensor_glitch">Sensor glitch</option>
            <option value="logging_gap">Logging gap</option>
            <option value="below_detection">Below detection</option>
          </select>

          {onExport && (
            <button className="tech-btn" onClick={onExport}>
              <Download size={13} />
              <span>Export CSV</span>
            </button>
          )}
        </div>
      </div>

      {/* Table Container */}
      <div className="overflow-x-auto rounded-xl border border-slate-200/80">
        <table className="w-full text-left font-mono text-xs">
          <thead className="bg-slate-50/80 backdrop-blur-md text-slate-600 uppercase text-[10px] border-b border-slate-200/80">
            <tr>
              <th
                onClick={() => setSortDir((d) => (d === 'desc' ? 'asc' : 'desc'))}
                className="p-3 cursor-pointer select-none hover:text-slate-900"
              >
                <div className="flex items-center gap-1">
                  <span>Timestamp</span>
                  {sortDir === 'desc' ? <ChevronDown size={12} /> : <ChevronUp size={12} />}
                </div>
              </th>
              <th className="p-3">Node</th>
              <th className="p-3">Cloud action</th>
              <th className="p-3">PM10 (Corr.)</th>
              <th className="p-3">Pollutant source</th>
              <th className="p-3">Confidence</th>
              <th className="p-3">Quality flags</th>
              <th className="p-3">Action rationale</th>
            </tr>
          </thead>
          <tbody className="divide-y divide-slate-100 bg-white/70">
            {filtered.length === 0 ? (
              <tr>
                <td colSpan={8} className="p-8 text-center text-slate-400 font-mono text-xs">
                  No mitigation events match current filters.
                </td>
              </tr>
            ) : (
              filtered.map((ev, idx) => (
                <tr key={idx} className="hover:bg-slate-50/80 transition-colors">
                  <td className="p-3 text-slate-600 whitespace-nowrap">
                    {format(new Date(ev.timestamp), 'yyyy-MM-dd HH:mm:ss')}
                  </td>
                  <td className="p-3 whitespace-nowrap">
                    {(() => {
                      const node = nodeById[ev.node_id];
                      const physical = isPhysicalNode(node || { id: ev.node_id });
                      return (
                        <span className="flex items-center gap-1.5">
                          <span className="text-slate-700 truncate max-w-[140px]" title={node?.name || ''}>{node?.name || `#${ev.node_id}`}</span>
                          <span className={`text-[9px] font-bold uppercase px-1 py-0.5 rounded border ${physical ? 'bg-emerald-50 text-emerald-700 border-emerald-200' : 'bg-amber-50 text-amber-700 border-amber-200'}`}>
                            {physical ? 'Real' : 'Sim'}
                          </span>
                        </span>
                      );
                    })()}
                  </td>
                  <td className="p-3">
                    <span
                      className={`inline-flex items-center gap-1 px-2 py-0.5 rounded-md text-[10px] font-bold ${
                        ev.relay_action === 'ON'
                          ? 'bg-rose-50 text-rose-700 border border-rose-200'
                          : 'bg-slate-100 text-slate-600 border border-slate-200'
                      }`}
                    >
                      {ev.relay_action === 'ON' ? <Zap size={10} className="text-rose-600" /> : null}
                      {ev.relay_action === 'ON'
                        ? humanize(ev.action_type, 'Dispatched')
                        : 'Stood down'}
                    </span>
                  </td>
                  <td className="p-3 font-extrabold text-slate-900">
                    {ev.pm10_corrected != null ? `${Number(ev.pm10_corrected).toFixed(1)} µg/m³` : '—'}
                  </td>
                  <td className="p-3 text-violet-700 font-bold">
                    {sourceLabel(ev.classifier_label)}
                  </td>
                  <td className="p-3 text-slate-700 font-semibold">
                    {ev.classifier_confidence != null ? `${(ev.classifier_confidence * 100).toFixed(0)}%` : '—'}
                  </td>
                  <td className="p-3">
                    <QualityFlagBadge flags={ev.quality_flags || {}} compact />
                  </td>
                  <td className="p-3 text-slate-600 max-w-[280px] truncate" title={ev.trigger_reason || ''}>
                    {ev.trigger_reason || '—'}
                  </td>
                </tr>
              ))
            )}
          </tbody>
        </table>
      </div>
    </div>
  );
}
