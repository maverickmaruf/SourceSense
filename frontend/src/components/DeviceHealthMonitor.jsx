import { useMemo, useState } from 'react';
import { Battery, Sun, AlertTriangle, CheckCircle, Wrench, Wifi, WifiOff, Activity, Database, Plug } from 'lucide-react';
import NodeStatusPill from './NodeStatusPill';
import { isPhysicalNode } from '../utils/nodeKind';
import { modeLabel } from '../utils/useNodeStatus';

// Node health from what the server actually received in the last hour:
// is it live, how complete is its data, how much do we trust its sensors.
// Battery and solar only exist on simulated units; the ESP32 node is
// USB/mains powered and has no battery monitor, so it is never scored on them.

const MISSING_TEXT = {
  pm: 'PM', pm10: 'PM10', pm_dual: 'PM near zero', humidity: 'humidity', temperature: 'temperature',
  mq2: 'MQ-2', mq7: 'MQ-7', mq135: 'MQ-135',
};

function scoreNode(node, st) {
  const physical = isPhysicalNode(node);
  const conn = st?.status === 'live' ? 40 : st?.status === 'delayed' ? 20 : 0;
  const complete = st?.complete_pct != null ? st.complete_pct * 0.3 : 0;
  const trust = st?.avg_trust != null ? Math.min(100, st.avg_trust) * 0.3 : 0;
  let score = conn + complete + trust;
  const issues = [];
  if (!st || st.status === 'never') issues.push('No data received yet');
  else if (st.status === 'offline') issues.push(physical ? 'Not sending: check power and Wi-Fi' : 'Not sending');
  else if (st.status === 'delayed') issues.push('Packets are late');
  if (st?.complete_pct != null && st.complete_pct < 90) issues.push(`Missing values in ${Math.round(100 - st.complete_pct)}% of packets: check sensor wiring`);
  if (st?.avg_trust != null && st.avg_trust < 50) issues.push('Low sensor trust: clean or recalibrate');
  if (!physical && st?.battery_level != null) {
    if (st.battery_level < 20) { score -= 15; issues.push('Battery low: replace'); }
    if (st.is_solar_charging === false) { score -= 5; issues.push('Solar panel not charging'); }
  }
  // A single serious problem decides the band, whatever the other parts score
  if (!st || st.status === 'never' || st.status === 'offline') score = Math.min(score, 20);
  else if (st.status === 'delayed') score = Math.min(score, 70);
  if (st?.avg_trust != null && st.avg_trust < 50) score = Math.min(score, 45);
  if (st?.complete_pct != null && st.complete_pct < 90) score = Math.min(score, 70);
  if (!physical && st?.battery_level != null && st.battery_level < 20) score = Math.min(score, 45);
  return { physical, score: Math.max(0, Math.round(score)), issues };
}

function band(score) {
  if (score >= 75) return { label: 'Healthy', color: '#16a34a', bg: 'bg-emerald-50/60 border-emerald-200/80', Icon: CheckCircle };
  if (score >= 50) return { label: 'Monitor', color: '#d97706', bg: 'bg-amber-50/60 border-amber-200/80', Icon: AlertTriangle };
  if (score >= 25) return { label: 'Needs maintenance', color: '#ea580c', bg: 'bg-orange-50/60 border-orange-200/80', Icon: Wrench };
  return { label: 'Critical', color: '#dc2626', bg: 'bg-rose-50/60 border-rose-200/80', Icon: AlertTriangle };
}

function Metric({ icon, label, value, sub, color = '#334155' }) {
  return (
    <div className="bg-white/80 border border-slate-200/80 rounded-xl p-2 h-full">
      <div className="flex items-center gap-1.5 text-[10.5px] text-slate-500 font-semibold uppercase tracking-wide">
        <span style={{ color }}>{icon}</span>{label}
      </div>
      <div className="text-[13px] font-bold tabular-nums mt-0.5" style={{ color }}>{value}</div>
      {sub && <div className="text-[10.5px] text-slate-400 truncate">{sub}</div>}
    </div>
  );
}

function NodeRow({ node, st, age }) {
  const { physical, score, issues } = scoreNode(node, st);
  const b = band(score);
  const live = st?.status === 'live';
  const missing = (st?.missing_now || []).map((k) => MISSING_TEXT[k] || k);
  return (
    <div className={`border rounded-2xl p-3.5 ${b.bg}`}>
      <div className="flex items-center justify-between gap-2 flex-wrap mb-2.5">
        <div className="flex items-center gap-2 min-w-0 flex-wrap">
          {live ? <Wifi size={14} className="text-emerald-600 shrink-0" /> : <WifiOff size={14} className="text-rose-600 shrink-0" />}
          <span className="text-[13px] font-semibold text-slate-900 truncate">{node.name}</span>
          <span className={`text-[10px] font-bold uppercase px-1.5 py-0.5 rounded border ${physical ? 'bg-emerald-50 text-emerald-700 border-emerald-200' : 'bg-slate-50 text-slate-500 border-slate-200'}`}>
            {physical ? 'Physical' : 'Simulated'}
          </span>
          <NodeStatusPill status={st} age={age} />
        </div>
        <div className="flex items-center gap-2">
          <span className="flex items-center gap-1 text-[12px] font-bold" style={{ color: b.color }}><b.Icon size={13} />{b.label}</span>
          <span className="text-[11px] font-bold text-slate-700 bg-white/80 px-2 py-0.5 rounded-md border border-slate-200/80 tabular-nums">{score}/100</span>
        </div>
      </div>

      <div className="grid grid-cols-2 md:grid-cols-5 gap-2">
        <Metric icon={<Activity size={11} />} label="Packets, last hour" value={st?.packets_1h ?? 0}
          sub={modeLabel(st?.mode) || '—'} />
        <Metric icon={<Database size={11} />} label="Complete data"
          value={st?.complete_pct != null ? `${Math.round(st.complete_pct)}%` : '—'}
          sub={missing.length ? `Missing now: ${missing.join(', ')}` : 'All sensors reporting'}
          color={st?.complete_pct == null ? '#64748b' : st.complete_pct >= 90 ? '#16a34a' : '#d97706'} />
        <Metric icon={<Activity size={11} />} label="Sensor trust"
          value={st?.avg_trust != null ? `${Math.round(st.avg_trust)}%` : '—'} sub="Average, last hour"
          color={st?.avg_trust == null ? '#64748b' : st.avg_trust >= 80 ? '#16a34a' : st.avg_trust >= 50 ? '#d97706' : '#dc2626'} />
        {physical ? (
          <div className="md:col-span-2">
            <Metric icon={<Plug size={11} />} label="Power" value="USB / mains" sub="No battery on this board" />
          </div>
        ) : (
          <>
            <Metric icon={<Battery size={11} />} label="Battery"
              value={st?.battery_level != null ? `${Math.round(st.battery_level)}%` : '—'}
              color={st?.battery_level == null ? '#64748b' : st.battery_level >= 50 ? '#16a34a' : st.battery_level >= 20 ? '#d97706' : '#dc2626'}
              sub="Simulated unit" />
            <Metric icon={<Sun size={11} />} label="Solar"
              value={st?.is_solar_charging == null ? '—' : st.is_solar_charging ? 'Charging' : 'Not charging'}
              color={st?.is_solar_charging === false ? '#dc2626' : '#16a34a'} sub="Simulated unit" />
          </>
        )}
      </div>

      {issues.length > 0 && (
        <div className="mt-2 text-[12px] text-slate-600 flex flex-wrap gap-x-3 gap-y-1">
          {issues.map((t) => <span key={t} className="flex items-center gap-1"><Wrench size={11} className="text-slate-400" />{t}</span>)}
        </div>
      )}
    </div>
  );
}

function Chip({ count, label, color, active, onClick }) {
  return (
    <button onClick={onClick}
      className={`flex-1 min-w-[120px] bg-white/80 border rounded-2xl p-3 text-center transition-all ${active ? 'border-violet-300 ring-2 ring-violet-100' : 'border-slate-200/80 hover:border-slate-300'}`}>
      <div className="text-xl font-extrabold tabular-nums" style={{ color }}>{count}</div>
      <div className="text-[11px] font-semibold mt-0.5" style={{ color }}>{label}</div>
    </button>
  );
}

export default function DeviceHealthMonitor({ nodes, statusById = {}, ageNow = () => null, maxHeight = 520 }) {
  const [filter, setFilter] = useState('all');
  const rows = useMemo(() => (nodes || []).map((node) => {
    const st = statusById[node.id];
    return { node, st, ...scoreNode(node, st) };
  }).sort((a, b) => (b.physical - a.physical) || (a.score - b.score)), [nodes, statusById]);

  if (!nodes || nodes.length === 0) {
    return <div className="p-8 text-slate-400 text-[12px] text-center">No nodes yet.</div>;
  }

  const notLive = (r) => !r.st || r.st.status !== 'live';
  const live = rows.filter((r) => !notLive(r)).length;
  const down = rows.filter(notLive).length;
  const maint = rows.filter((r) => r.score < 50).length;
  const shown = rows.filter((r) => filter === 'all'
    || (filter === 'live' && !notLive(r))
    || (filter === 'down' && notLive(r))
    || (filter === 'maint' && r.score < 50));

  return (
    <div className="space-y-3">
      <div className="flex gap-3 flex-wrap">
        <Chip count={rows.length} label="All nodes" color="#475569" active={filter === 'all'} onClick={() => setFilter('all')} />
        <Chip count={live} label="Live now" color="#16a34a" active={filter === 'live'} onClick={() => setFilter('live')} />
        <Chip count={down} label="Late or offline" color="#dc2626" active={filter === 'down'} onClick={() => setFilter('down')} />
        <Chip count={maint} label="Need maintenance" color="#ea580c" active={filter === 'maint'} onClick={() => setFilter('maint')} />
      </div>
      <div className="overflow-y-auto pr-1 space-y-2.5" style={{ maxHeight }}>
        {shown.map(({ node, st }) => <NodeRow key={node.id} node={node} st={st} age={ageNow(node.id)} />)}
        {shown.length === 0 && <div className="p-6 text-center text-[12px] text-slate-400">No nodes in this group.</div>}
      </div>
    </div>
  );
}
