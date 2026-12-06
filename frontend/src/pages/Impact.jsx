import { useCallback, useEffect, useMemo, useState } from 'react';
import { Play, Square, Trash2, Zap } from 'lucide-react';
import {
  CartesianGrid, Line, LineChart, ResponsiveContainer, Tooltip, XAxis, YAxis,
} from 'recharts';
import AppNavbar from '../components/AppNavbar';
import PageHeader from '../components/ui/PageHeader';
import AdminKeyControl from '../components/AdminKeyControl';
import AnimatedNumber from '../components/ui/AnimatedNumber';
import { api } from '../utils/api';
import { isPhysicalNode, nodeKindLabel } from '../utils/nodeKind';

// Colour follows the condition, not the run: every control run is blue, every action run orange.
const COLOR = { control: '#257de0', action: '#f47230' };
const LABEL = { control: 'Control (no action)', action: 'With action' };

const parseUtc = (s) => (s ? new Date(/[zZ]|[+-]\d{2}:?\d{2}$/.test(s) ? s : `${s}Z`) : null);
const fmt = (v, d = 1) => (v == null ? '—' : Number(v).toFixed(d));

function elapsed(fromIso) {
  const from = parseUtc(fromIso);
  if (!from) return '—';
  const s = Math.max(0, Math.round((Date.now() - from.getTime()) / 1000));
  return `${Math.floor(s / 60)}:${String(s % 60).padStart(2, '0')}`;
}

function SummaryTile({ cond, s }) {
  return (
    <div className="tech-card bg-white border border-slate-200/80 rounded-xl p-3">
      <div className="flex items-center gap-1.5 text-[10.5px] uppercase tracking-wide text-slate-500 font-semibold">
        <span className="w-2 h-2 rounded-full" style={{ background: COLOR[cond] }} /> {LABEL[cond]}
      </div>
      {s?.runs ? (
        <>
          <div className="text-2xl font-extrabold font-mono text-slate-900">
            <AnimatedNumber value={s.mean_half_life_min} decimals={1} /> <span className="text-xs font-semibold text-slate-500">min half-life</span>
          </div>
          <div className="text-[10.5px] text-slate-500 font-mono">
            k = {fmt(s.mean_k_per_min, 3)}/min{s.sd_k_per_min != null ? ` ± ${fmt(s.sd_k_per_min, 3)}` : ''} · {s.runs} run{s.runs > 1 ? 's' : ''}
          </div>
        </>
      ) : (
        <div className="text-sm text-slate-400 mt-1">No finished runs yet</div>
      )}
    </div>
  );
}

export default function Impact() {
  const [nodes, setNodes] = useState([]);
  const [nodeId, setNodeId] = useState('');
  const [condition, setCondition] = useState('control');
  const [source, setSource] = useState('incense');
  const [action, setAction] = useState('');
  const [notes, setNotes] = useState('');
  const [data, setData] = useState({ runs: [], summary: {} });
  const [error, setError] = useState(null);
  const [busy, setBusy] = useState(false);
  const [logScale, setLogScale] = useState(true);
  const [, setTick] = useState(0);

  useEffect(() => {
    api.getNodes().then((d) => {
      const list = Array.isArray(d) ? d : [];
      setNodes(list);
      const physical = list.find(isPhysicalNode);
      setNodeId(String((physical || list[0] || {}).id ?? ''));
    }).catch(() => setNodes([]));
  }, []);

  const load = useCallback(() => {
    if (!nodeId) return Promise.resolve();
    return api.getImpactRuns(nodeId).then(setData).catch(e => setError(e.message));
  }, [nodeId]);

  const active = data.runs.find(r => r.is_active);
  const activeId = active?.id;

  useEffect(() => {
    load();
    const t = setInterval(() => { load(); setTick(x => x + 1); }, activeId ? 5000 : 30000);
    return () => clearInterval(t);
  }, [load, activeId]);

  const act = async (fn) => {
    setBusy(true);
    setError(null);
    try { await fn(); await load(); } catch (e) { setError(e.message); } finally { setBusy(false); }
  };

  const start = () => act(() => api.startImpactRun({
    node_id: Number(nodeId), condition, source: source || null,
    action: condition === 'action' ? action || null : null, notes: notes || null,
  }));

  const finished = data.runs.filter(r => !r.is_active).sort((a, b) => b.id - a.id);
  const { summary } = data;
  const fewRuns = (summary.control?.runs || 0) < 3 || (summary.action?.runs || 0) < 3;
  const selectedNode = nodes.find(n => String(n.id) === String(nodeId));
  const latest = active?.series?.length ? active.series[active.series.length - 1].pm25 : null;

  const yDomain = useMemo(() => {
    const vals = data.runs.flatMap(r => (r.series || []).map(p => p.pm25)).filter(v => v > 0);
    if (!vals.length) return [1, 100];
    return logScale ? [Math.max(1, Math.floor(Math.min(...vals))), Math.ceil(Math.max(...vals) * 1.1)] : [0, Math.ceil(Math.max(...vals) * 1.1)];
  }, [data.runs, logScale]);

  return (
    <div className="min-h-screen bg-transparent text-slate-900 flex flex-col font-sans">
      <AppNavbar nodes={nodes} />

      <main className="flex-1 max-w-[1780px] w-full mx-auto px-4 py-4 space-y-4">
        <PageHeader
          eyebrow="Impact"
          title="Does the mitigation clear the air faster?"
          description={<>Box-test runs with and without the action. Each run fits C(t) = C₀·e<sup>−kt</sup> to PM2.5 after the peak (or after the action starts).</>}
        />

        <div className="grid grid-cols-1 xl:grid-cols-[380px_1fr] gap-4">
          <section className="space-y-4 self-start">
            {active ? (
              <div className="tech-card bg-white border-2 rounded-2xl p-4 space-y-3" style={{ borderColor: COLOR[active.condition] }}>
                <div className="flex items-center justify-between">
                  <div className="text-sm font-bold text-slate-800">Run #{active.id} recording</div>
                  <span className="tech-badge tech-badge-cyber">{LABEL[active.condition]}</span>
                </div>
                <div className="grid grid-cols-3 gap-2 text-center">
                  <div><div className="text-[10px] text-slate-500 uppercase">Elapsed</div><div className="font-mono font-bold text-lg">{elapsed(active.started_at)}</div></div>
                  <div><div className="text-[10px] text-slate-500 uppercase">PM2.5 now</div><div className="font-mono font-bold text-lg">{fmt(latest)}</div></div>
                  <div><div className="text-[10px] text-slate-500 uppercase">Readings</div><div className="font-mono font-bold text-lg">{active.n_readings}</div></div>
                </div>
                <div className="text-[11px] text-slate-500">
                  Source: {active.source || '—'}{active.action ? ` · Action: ${active.action}` : ''}
                  {active.action_at && ` · action started ${elapsed(active.action_at)} ago`}
                </div>
                <div className="flex gap-2">
                  {active.condition === 'action' && !active.action_at && (
                    <button className="tech-btn tech-btn-primary flex-1 justify-center" disabled={busy}
                      onClick={() => act(() => api.markImpactAction(active.id))}>
                      <Zap size={13} /> Action started
                    </button>
                  )}
                  <button className="tech-btn flex-1 justify-center" disabled={busy}
                    onClick={() => act(() => api.stopImpactRun(active.id))}>
                    <Square size={13} /> Stop run
                  </button>
                </div>
              </div>
            ) : (
              <div className="tech-card bg-white border border-slate-200/80 rounded-2xl p-4 space-y-3">
                <div className="text-sm font-bold text-slate-800">Start a run</div>
                <label className="block text-[11px] text-slate-600">
                  Node in the box
                  <select className="tech-select w-full mt-1 text-xs" value={nodeId} onChange={e => setNodeId(e.target.value)}>
                    {nodes.map(n => <option key={n.id} value={n.id}>{n.name} · {nodeKindLabel(n)}</option>)}
                  </select>
                </label>
                {selectedNode && !isPhysicalNode(selectedNode) && (
                  <div className="text-[11px] text-amber-700 bg-amber-50 border border-amber-200 rounded-lg p-2">
                    Simulated node selected. A box test only means something with the physical node.
                  </div>
                )}
                <div className="grid grid-cols-2 gap-2">
                  {['control', 'action'].map(c => (
                    <button key={c} onClick={() => setCondition(c)}
                      className={`rounded-lg border px-2 py-2 text-xs font-semibold ${condition === c ? 'bg-white shadow-sm' : 'bg-slate-50 text-slate-500 border-slate-200'}`}
                      style={condition === c ? { borderColor: COLOR[c], color: '#0f172a' } : undefined}>
                      <span className="inline-block w-2 h-2 rounded-full mr-1.5" style={{ background: COLOR[c] }} />
                      {LABEL[c]}
                    </button>
                  ))}
                </div>
                <label className="block text-[11px] text-slate-600">
                  Pollution source
                  <input className="tech-input w-full mt-1 text-xs" value={source} onChange={e => setSource(e.target.value)} placeholder="incense, match smoke, dust" />
                </label>
                {condition === 'action' && (
                  <label className="block text-[11px] text-slate-600">
                    Mitigation applied
                    <input className="tech-input w-full mt-1 text-xs" value={action} onChange={e => setAction(e.target.value)} placeholder="e.g. fan + HEPA filter, water mist" />
                  </label>
                )}
                <label className="block text-[11px] text-slate-600">
                  Notes
                  <input className="tech-input w-full mt-1 text-xs" value={notes} onChange={e => setNotes(e.target.value)} placeholder="box size, distance, room temperature" />
                </label>
                <button className="tech-btn tech-btn-primary w-full justify-center" disabled={busy || !nodeId || (condition === 'action' && !action)} onClick={start}>
                  <Play size={13} /> Start {condition} run
                </button>
              </div>
            )}
            {error && <div className="text-[11px] text-rose-700">{error}</div>}
            <AdminKeyControl onSaved={() => setError(null)} />

            <div className="tech-card bg-white border border-slate-200/80 rounded-2xl p-4 text-[11px] text-slate-600 space-y-1.5">
              <div className="font-semibold text-slate-700">Protocol</div>
              <ol className="list-decimal pl-4 m-0 space-y-1">
                <li>Put the node and the source in a closed box. Same box, same source amount every run.</li>
                <li>Start the run, light the source, let PM2.5 peak, then remove or put out the source.</li>
                <li>Control run: change nothing and stop once PM2.5 levels off.</li>
                <li>Action run: press <b>Action started</b> the moment the mitigation goes on; stop once it levels off.</li>
                <li>Alternate control and action runs, at least 3 of each, so one lucky run cannot carry the result.</li>
              </ol>
            </div>
          </section>

          <section className="space-y-4 min-w-0">
            <div className="grid grid-cols-1 md:grid-cols-3 gap-3">
              <SummaryTile cond="control" s={summary.control} />
              <SummaryTile cond="action" s={summary.action} />
              <div className="tech-card bg-white border border-slate-200/80 rounded-xl p-3">
                <div className="text-[10.5px] uppercase tracking-wide text-slate-500 font-semibold">Clearing speed-up</div>
                <div className="text-2xl font-extrabold font-mono text-slate-900">{summary.speedup != null ? <><AnimatedNumber value={summary.speedup} decimals={2} />×</> : '—'}</div>
                <div className="text-[10.5px] text-slate-500">
                  {summary.speedup != null
                    ? (fewRuns ? 'Fewer than 3 runs per condition: treat as a first indication.' : 'mean k with action ÷ mean k without')
                    : 'Needs at least one finished run of each kind'}
                </div>
              </div>
            </div>

            <div className="tech-card bg-white border border-slate-200/80 rounded-2xl p-4">
              <div className="flex items-center justify-between mb-1 flex-wrap gap-2">
                <div className="text-sm font-bold text-slate-800">PM2.5 in the box, every run</div>
                <label className="text-[11px] text-slate-600 flex items-center gap-1.5">
                  <input type="checkbox" checked={logScale} onChange={e => setLogScale(e.target.checked)} />
                  Log scale (exponential decay shows as a straight line)
                </label>
              </div>
              <div className="flex items-center gap-4 text-[11px] text-slate-700 mb-1">
                {['control', 'action'].map(c => (
                  <span key={c} className="inline-flex items-center gap-1.5">
                    <span className="w-3 h-0.5 rounded" style={{ background: COLOR[c] }} /> {LABEL[c]}
                  </span>
                ))}
              </div>
              {data.runs.length === 0 ? (
                <div className="h-[300px] flex items-center justify-center text-sm text-slate-400 text-center px-6">
                  No runs recorded for this node yet. Start a control run to get the baseline.
                </div>
              ) : (
                <ResponsiveContainer width="100%" height={320}>
                  <LineChart margin={{ top: 8, right: 16, bottom: 20, left: 4 }}>
                    <CartesianGrid stroke="#eef2f7" />
                    <XAxis type="number" dataKey="min" domain={[0, (max) => Math.ceil(max)]} allowDecimals={false} tick={{ fontSize: 10, fill: '#64748b' }} allowDuplicatedCategory={false}
                      label={{ value: 'Minutes since run start', position: 'insideBottom', offset: -8, fontSize: 10, fill: '#64748b' }} />
                    <YAxis type="number" scale={logScale ? 'log' : 'linear'} domain={yDomain} allowDataOverflow tick={{ fontSize: 10, fill: '#64748b' }} width={40}
                      label={{ value: 'PM2.5 µg/m³', angle: -90, position: 'insideLeft', fontSize: 10, fill: '#64748b' }} />
                    <Tooltip formatter={(v, n) => [`${Number(v).toFixed(1)} µg/m³`, n]} labelFormatter={(l) => `${Number(l).toFixed(1)} min`} />
                    {data.runs.map(r => (
                      <Line key={r.id} data={(r.series || []).filter(p => p.pm25 > 0)} dataKey="pm25" name={`#${r.id} ${r.condition}`}
                        stroke={COLOR[r.condition]} strokeWidth={r.is_active ? 2.5 : 2} strokeOpacity={r.is_active ? 1 : 0.75}
                        dot={false} isAnimationActive={false} />
                    ))}
                  </LineChart>
                </ResponsiveContainer>
              )}
            </div>

            <div className="tech-card bg-white border border-slate-200/80 rounded-2xl p-4">
              <div className="text-sm font-bold text-slate-800 mb-2">Finished runs</div>
              {finished.length === 0 ? (
                <div className="text-xs text-slate-400">None yet.</div>
              ) : (
                <div className="overflow-auto">
                  <table className="w-full text-[11px]">
                    <thead className="text-slate-500">
                      <tr className="border-b border-slate-200">
                        <th className="text-left px-2 py-1.5">Run</th><th className="text-left px-2">Condition</th>
                        <th className="text-left px-2">Source</th><th className="text-left px-2">Action</th>
                        <th className="text-left px-2">Started (UTC)</th><th className="text-right px-2">Readings</th>
                        <th className="text-right px-2">Peak</th><th className="text-right px-2">End</th>
                        <th className="text-right px-2">k /min</th><th className="text-right px-2">Half-life</th>
                        <th className="text-right px-2">Fit R²</th><th />
                      </tr>
                    </thead>
                    <tbody className="font-mono text-slate-700">
                      {finished.map(r => (
                        <tr key={r.id} className="border-b border-slate-100">
                          <td className="px-2 py-1.5">#{r.id}</td>
                          <td className="px-2 font-sans">
                            <span className="inline-flex items-center gap-1.5"><span className="w-2 h-2 rounded-full" style={{ background: COLOR[r.condition] }} />{r.condition}</span>
                          </td>
                          <td className="px-2 font-sans">{r.source || '—'}</td>
                          <td className="px-2 font-sans">{r.action || '—'}</td>
                          <td className="px-2">{r.started_at.replace('T', ' ').slice(0, 16)}</td>
                          <td className="text-right px-2">{r.n_readings}</td>
                          {r.fit ? (
                            <>
                              <td className="text-right px-2">{fmt(r.fit.peak)}</td>
                              <td className="text-right px-2">{fmt(r.fit.end)}</td>
                              <td className="text-right px-2">{fmt(r.fit.k_per_min, 3)}</td>
                              <td className="text-right px-2">{r.fit.half_life_min != null ? `${fmt(r.fit.half_life_min)} min` : '—'}</td>
                              <td className={`text-right px-2 ${r.fit.r2 < 0.8 ? 'text-amber-700' : ''}`}>{fmt(r.fit.r2, 2)}</td>
                            </>
                          ) : (
                            <td colSpan={5} className="px-2 text-slate-400 font-sans">Too few readings after the peak to fit</td>
                          )}
                          <td className="text-right px-2">
                            <button title="Delete run (readings are kept)" disabled={busy} className="text-slate-400 hover:text-rose-600"
                              onClick={() => act(() => api.deleteImpactRun(r.id))}>
                              <Trash2 size={12} />
                            </button>
                          </td>
                        </tr>
                      ))}
                    </tbody>
                  </table>
                  <p className="text-[10.5px] text-slate-500 mt-2 mb-0">A fit R² under 0.8 (amber) means the decay was not clean, for example the box was opened; consider repeating that run.</p>
                </div>
              )}
            </div>
          </section>
        </div>
      </main>
    </div>
  );
}
