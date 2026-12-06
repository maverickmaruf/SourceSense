import { useEffect, useState } from 'react';
import { Database, Download, Radio } from 'lucide-react';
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

export default function RecordStrip({ nodeId, nodeName, isPhysicalNode, connected, packets, lastPacketAt }) {
  const [summary, setSummary] = useState(null);
  const [now, setNow] = useState(Date.now());
  const [from, setFrom] = useState('');
  const [to, setTo] = useState('');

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
  const tone = !connected ? 'bg-slate-400' : quiet ? 'bg-amber-500' : 'bg-emerald-500';
  const label = !connected ? 'Reconnecting' : quiet ? 'Quiet' : 'Streaming';

  return (
    <div className="tech-card p-3 flex flex-wrap items-center gap-x-6 gap-y-3">
      <div className="flex items-center gap-3 min-w-[220px]">
        <span className="w-9 h-9 rounded-xl bg-violet-50 border border-violet-100 text-violet-600 flex items-center justify-center shrink-0">
          <Radio size={16} />
        </span>
        <div className="min-w-0">
          <div className="text-[12px] text-slate-500">Live packet stream</div>
          <div className="flex items-center gap-2 text-[13px] font-semibold text-slate-900">
            <span className="relative flex h-2 w-2">
              {connected && !quiet && <span className={`animate-ping absolute inline-flex h-full w-full rounded-full ${tone} opacity-60`} />}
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
        <label className="text-[11px] text-slate-500 flex items-center gap-1">
          From
          <input type="date" value={from} onChange={(e) => setFrom(e.target.value)} className="tech-input text-xs py-1 px-2 w-[130px]" />
        </label>
        <label className="text-[11px] text-slate-500 flex items-center gap-1">
          To
          <input type="date" value={to} onChange={(e) => setTo(e.target.value)} className="tech-input text-xs py-1 px-2 w-[130px]" />
        </label>
        <button
          className="tech-btn"
          disabled={!nodeId || summary?.count === 0}
          onClick={() => api.exportCSV(nodeId, { from, to })}
          title="Every stored reading in the range, all columns. Leave the dates empty for the whole record."
        >
          <Download size={13} />
          <span>{from || to ? 'Download range' : 'Download all'}</span>
        </button>
      </div>
    </div>
  );
}
