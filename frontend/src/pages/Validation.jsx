import { useEffect, useMemo, useState } from 'react';
import { BadgeCheck, Download, FileUp, Info, Scale } from 'lucide-react';
import {
  CartesianGrid, Legend, Line, LineChart, ReferenceLine, ResponsiveContainer, Scatter, ScatterChart,
  Tooltip, XAxis, YAxis,
} from 'recharts';
import AppNavbar from '../components/AppNavbar';
import PageHeader from '../components/ui/PageHeader';
import ModelCardPanel from '../components/ModelCardPanel';
import { api } from '../utils/api';
import { isPhysicalNode, nodeKindLabel } from '../utils/nodeKind';
import { parseReferenceCsv } from '../utils/referenceCsv';

// Categorical slots 1-3, checked for colour-blind separation. Text stays in slate inks.
const C_REF = '#257de0';
const C_RAW = '#f47230';
const C_CORR = '#00b894';

// US EPA (2021) performance targets for PM2.5 air sensors, base testing on 24-hour averages.
// Shown for orientation only: this page compares shorter averages, which are harder to match.
const EPA = { r2: 0.7, slopeLo: 0.65, slopeHi: 1.35, interceptAbs: 5, rmse: 7 };

const TEMPLATE = 'timestamp,pm25,pm10\n2026-12-01 10:00,62.4,118\n2026-12-01 11:00,58.9,110\n2026-12-01 12:00,55.0,104\n';

function fmt(v, d = 1) {
  return v == null ? '—' : Number(v).toFixed(d);
}

function epaCheck(stats) {
  if (!stats) return null;
  return [
    { label: `R² ≥ ${EPA.r2}`, ok: stats.r2 >= EPA.r2 },
    { label: `slope ${EPA.slopeLo}–${EPA.slopeHi}`, ok: stats.slope >= EPA.slopeLo && stats.slope <= EPA.slopeHi },
    { label: `|intercept| ≤ ${EPA.interceptAbs}`, ok: Math.abs(stats.intercept) <= EPA.interceptAbs },
    { label: `RMSE ≤ ${EPA.rmse}`, ok: stats.rmse <= EPA.rmse },
  ];
}

function StatsTable({ stats }) {
  const rows = [
    ['PM2.5 raw', stats.pm25_raw],
    ['PM2.5 corrected', stats.pm25_corrected],
    ['PM10 raw', stats.pm10_raw],
    ['PM10 corrected', stats.pm10_corrected],
  ];
  return (
    <div className="overflow-auto">
      <table className="w-full text-[11px]">
        <thead className="text-slate-500">
          <tr className="border-b border-slate-200">
            <th className="text-left px-2 py-1.5 font-semibold">Series</th>
            <th className="text-right px-2 font-semibold">Pairs</th>
            <th className="text-right px-2 font-semibold">Mean ref</th>
            <th className="text-right px-2 font-semibold">Mean node</th>
            <th className="text-right px-2 font-semibold">Bias</th>
            <th className="text-right px-2 font-semibold">MAE</th>
            <th className="text-right px-2 font-semibold">RMSE</th>
            <th className="text-right px-2 font-semibold">R²</th>
            <th className="text-right px-2 font-semibold">Slope</th>
            <th className="text-right px-2 font-semibold">Intercept</th>
            <th className="text-left px-2 font-semibold">EPA PM2.5 targets</th>
          </tr>
        </thead>
        <tbody className="font-mono text-slate-700">
          {rows.map(([name, s]) => {
            const checks = name.startsWith('PM2.5') ? epaCheck(s) : null;
            return (
              <tr key={name} className="border-b border-slate-100">
                <td className="px-2 py-1.5 font-sans font-semibold text-slate-800">{name}</td>
                {s ? (
                  <>
                    <td className="text-right px-2">{s.n}</td>
                    <td className="text-right px-2">{fmt(s.mean_reference)}</td>
                    <td className="text-right px-2">{fmt(s.mean_node)}</td>
                    <td className="text-right px-2">{s.bias > 0 ? '+' : ''}{fmt(s.bias)}</td>
                    <td className="text-right px-2">{fmt(s.mae)}</td>
                    <td className="text-right px-2">{fmt(s.rmse)}</td>
                    <td className="text-right px-2 font-bold">{fmt(s.r2, 2)}</td>
                    <td className="text-right px-2">{fmt(s.slope, 2)}</td>
                    <td className="text-right px-2">{fmt(s.intercept)}</td>
                    <td className="px-2 font-sans">
                      {checks ? (
                        <span className="flex flex-wrap gap-1">
                          {checks.map(c => (
                            <span key={c.label} className={`tech-badge ${c.ok ? 'tech-badge-clean' : 'tech-badge-warning'}`}>
                              {c.ok ? '✓' : '✗'} {c.label}
                            </span>
                          ))}
                        </span>
                      ) : <span className="text-slate-400">—</span>}
                    </td>
                  </>
                ) : (
                  <td colSpan={10} className="px-2 text-slate-400 font-sans">Not enough pairs (needs 3 or more with both values)</td>
                )}
              </tr>
            );
          })}
        </tbody>
      </table>
    </div>
  );
}

function ScatterPanel({ pairs, pol }) {
  const ref = `${pol}_reference`;
  const raw = pairs.filter(p => p[ref] != null && p[`${pol}_node_raw`] != null).map(p => ({ x: p[ref], y: p[`${pol}_node_raw`] }));
  const corr = pairs.filter(p => p[ref] != null && p[`${pol}_node_corr`] != null).map(p => ({ x: p[ref], y: p[`${pol}_node_corr`] }));
  const max = Math.max(10, ...raw.map(p => Math.max(p.x, p.y)), ...corr.map(p => Math.max(p.x, p.y)));
  const top = Math.ceil(max / 10) * 10;
  return (
    <ResponsiveContainer width="100%" height={300}>
      <ScatterChart margin={{ top: 8, right: 16, bottom: 24, left: 4 }}>
        <CartesianGrid stroke="#eef2f7" />
        <XAxis type="number" dataKey="x" domain={[0, top]} tick={{ fontSize: 10, fill: '#64748b' }}
          label={{ value: 'Reference station (µg/m³)', position: 'insideBottom', offset: -12, fontSize: 10, fill: '#64748b' }} />
        <YAxis type="number" dataKey="y" domain={[0, top]} tick={{ fontSize: 10, fill: '#64748b' }}
          label={{ value: 'SourceSense node (µg/m³)', angle: -90, position: 'insideLeft', fontSize: 10, fill: '#64748b' }} />
        <ReferenceLine segment={[{ x: 0, y: 0 }, { x: top, y: top }]} stroke="#94a3b8" strokeDasharray="4 4"
          label={{ value: '1:1', position: 'insideTopRight', fontSize: 10, fill: '#64748b' }} />
        <Tooltip cursor={{ strokeDasharray: '3 3' }}
          formatter={(v, n) => [`${Number(v).toFixed(1)} µg/m³`, n === 'x' ? 'Reference' : 'Node']} />
        <Legend verticalAlign="top" height={24} iconSize={8} wrapperStyle={{ fontSize: 11, color: '#334155' }} />
        <Scatter name="Node raw" data={raw} fill={C_RAW} stroke="#fff" strokeWidth={1.5} isAnimationActive={false} />
        <Scatter name="Node corrected" data={corr} fill={C_CORR} stroke="#fff" strokeWidth={1.5} isAnimationActive={false} />
      </ScatterChart>
    </ResponsiveContainer>
  );
}

function TimelinePanel({ pairs, pol }) {
  const data = pairs.map(p => ({
    t: p.start.slice(5, 16).replace('T', ' '),
    reference: p[`${pol}_reference`],
    raw: p[`${pol}_node_raw`],
    corrected: p[`${pol}_node_corr`],
  }));
  return (
    <ResponsiveContainer width="100%" height={300}>
      <LineChart data={data} margin={{ top: 8, right: 16, bottom: 8, left: 4 }}>
        <CartesianGrid stroke="#eef2f7" vertical={false} />
        <XAxis dataKey="t" tick={{ fontSize: 10, fill: '#64748b' }} minTickGap={24} />
        <YAxis tick={{ fontSize: 10, fill: '#64748b' }} unit="" width={36} />
        <Tooltip formatter={(v) => (v == null ? '—' : `${Number(v).toFixed(1)} µg/m³`)} labelFormatter={(l) => `${l} UTC`} />
        <Legend verticalAlign="top" height={24} iconSize={8} wrapperStyle={{ fontSize: 11, color: '#334155' }} />
        <Line type="monotone" dataKey="reference" name="Reference" stroke={C_REF} strokeWidth={2} dot={false} connectNulls={false} isAnimationActive={false} />
        <Line type="monotone" dataKey="raw" name="Node raw" stroke={C_RAW} strokeWidth={2} dot={false} strokeDasharray="5 3" isAnimationActive={false} />
        <Line type="monotone" dataKey="corrected" name="Node corrected" stroke={C_CORR} strokeWidth={2} dot={false} isAnimationActive={false} />
      </LineChart>
    </ResponsiveContainer>
  );
}

export default function Validation() {
  const [nodes, setNodes] = useState([]);
  const [nodeId, setNodeId] = useState('');
  const [station, setStation] = useState('');
  const [tz, setTz] = useState('');
  const [interval, setIntervalMin] = useState(60);
  const [fileName, setFileName] = useState('');
  const [parsed, setParsed] = useState(null);
  const [result, setResult] = useState(null);
  const [error, setError] = useState(null);
  const [busy, setBusy] = useState(false);
  const [pol, setPol] = useState('pm25');

  useEffect(() => {
    api.getNodes().then((d) => {
      const list = Array.isArray(d) ? d : [];
      setNodes(list);
      const physical = list.find(isPhysicalNode);
      if (physical) setNodeId(String(physical.id));
      else if (list[0]) setNodeId(String(list[0].id));
    }).catch(() => setNodes([]));
  }, []);

  const onFile = (file) => {
    if (!file) return;
    setFileName(file.name);
    setResult(null);
    setError(null);
    file.text().then(t => setParsed(parseReferenceCsv(t)));
  };

  const run = async () => {
    if (!parsed?.rows?.length) return;
    setBusy(true);
    setError(null);
    try {
      const out = await api.compareReference({
        node_id: Number(nodeId),
        station_name: station || null,
        interval_minutes: Number(interval),
        timezone: tz || null,
        timestamps_mark: parsed.mark,
        rows: parsed.rows,
      });
      setResult(out);
    } catch (e) {
      setError(e.message);
    } finally {
      setBusy(false);
    }
  };

  const templateHref = useMemo(() => `data:text/csv;charset=utf-8,${encodeURIComponent(TEMPLATE)}`, []);
  const selectedNode = nodes.find(n => String(n.id) === String(nodeId));
  const okPairs = result ? result.pairs.length : 0;

  return (
    <div className="min-h-screen bg-transparent text-slate-900 flex flex-col font-sans">
      <AppNavbar nodes={nodes} />

      <main className="flex-1 max-w-[1780px] w-full mx-auto px-4 py-4 space-y-4">
        <PageHeader
          eyebrow="Validation"
          title="How accurate is the node?"
          description="Compare the low-cost node with a government reference monitor, and see what the source classifier has been tested on. Every number here is computed from recorded data."
        />

        <div className="grid grid-cols-1 xl:grid-cols-[380px_1fr] gap-4">
          {/* Input */}
          <section className="tech-card bg-white border border-slate-200/80 rounded-2xl p-4 space-y-3 self-start">
            <div className="text-sm font-bold text-slate-800">Compare with a reference station</div>
            <label className="block text-[11px] text-slate-600">
              Node (must sit next to the station)
              <select className="tech-select w-full mt-1 text-xs" value={nodeId} onChange={e => { setNodeId(e.target.value); setResult(null); }}>
                {nodes.map(n => <option key={n.id} value={n.id}>{n.name} · {nodeKindLabel(n)}</option>)}
              </select>
            </label>
            {selectedNode && !isPhysicalNode(selectedNode) && (
              <div className="text-[11px] text-amber-700 bg-amber-50 border border-amber-200 rounded-lg p-2">
                This is a simulated node. Simulated readings are excluded from the comparison, so pick the physical node.
              </div>
            )}
            <label className="block text-[11px] text-slate-600">
              Station name
              <input className="tech-input w-full mt-1 text-xs" value={station} onChange={e => setStation(e.target.value)}
                placeholder="e.g. DoE CAMS-3 Darus-Salam, or CPCB Bandra MPCB" />
            </label>
            <div className="grid grid-cols-2 gap-2">
              <label className="block text-[11px] text-slate-600">
                Averaging
                <select className="tech-select w-full mt-1 text-xs" value={interval} onChange={e => setIntervalMin(e.target.value)}>
                  <option value={15}>15 minutes</option>
                  <option value={30}>30 minutes</option>
                  <option value={60}>1 hour</option>
                  <option value={1440}>24 hours</option>
                </select>
              </label>
              <label className="block text-[11px] text-slate-600">
                Station time zone
                <input className="tech-input w-full mt-1 text-xs" value={tz} onChange={e => setTz(e.target.value)}
                  placeholder="server default" />
              </label>
            </div>

            <label className="flex flex-col items-center justify-center gap-1 border-2 border-dashed border-slate-200 rounded-xl p-4 cursor-pointer hover:border-violet-300 hover:bg-violet-50/40 text-center">
              <FileUp size={18} className="text-slate-400" />
              <span className="text-xs font-semibold text-slate-700">{fileName || 'Choose the station CSV'}</span>
              <span className="text-[10.5px] text-slate-500">Columns: timestamp (or From Date / To Date), PM2.5, PM10. "NA" cells are skipped.</span>
              <input type="file" accept=".csv,.txt,text/csv" className="hidden" onChange={e => onFile(e.target.files?.[0])} />
            </label>

            {parsed && (
              <div className={`text-[11px] rounded-lg p-2 border ${parsed.error ? 'bg-rose-50 border-rose-200 text-rose-700' : 'bg-slate-50 border-slate-200 text-slate-600'}`}>
                {parsed.error ? parsed.error : (
                  <>
                    {parsed.rows.length} rows read, {parsed.skipped} skipped. Time column “{parsed.columns.timestamp}” marks the
                    {parsed.mark === 'end' ? ' end' : ' start'} of each window. {parsed.rows[0].timestamp} → {parsed.rows[parsed.rows.length - 1].timestamp}
                  </>
                )}
              </div>
            )}

            <button className="tech-btn tech-btn-primary w-full justify-center" disabled={busy || !parsed?.rows?.length || parsed?.error || !nodeId} onClick={run}>
              {busy ? 'Comparing…' : 'Compare'}
            </button>
            {error && <div className="text-[11px] text-rose-700">{error}</div>}

            <div className="border-t border-slate-100 pt-3 text-[11px] text-slate-600 space-y-1.5">
              <div className="font-semibold text-slate-700 flex items-center gap-1"><Info size={12} /> Getting reference data</div>
              <p className="m-0">Place the node within a few metres of a regulatory monitor's inlet for at least a week, then download that station's hourly PM2.5/PM10:</p>
              <ul className="list-disc pl-4 m-0 space-y-0.5">
                <li>Bangladesh: Department of Environment CASE/CAMS station data.</li>
                <li>India: CPCB CCR (airquality.cpcb.gov.in) → Advanced search → station → hourly → Excel, saved as CSV.</li>
                <li>Anywhere: OpenAQ export for the station.</li>
              </ul>
              <a className="inline-flex items-center gap-1 text-violet-700 hover:underline" href={templateHref} download="reference_template.csv">
                <Download size={11} /> Template CSV
              </a>
            </div>
          </section>

          {/* Results */}
          <section className="space-y-4 min-w-0">
            {!result ? (
              <div className="tech-card bg-white border border-slate-200/80 rounded-2xl p-8 text-center text-sm text-slate-500">
                <Scale size={28} className="mx-auto mb-2 text-slate-300" />
                No comparison yet. Load a station CSV that overlaps a period when the node was recording next to the station.
                <div className="text-[11px] mt-2 text-slate-400">
                  Each window only counts when the node has at least 75% of its expected readings in it, so gaps do not bias the average.
                </div>
              </div>
            ) : (
              <>
                <div className="grid grid-cols-2 lg:grid-cols-4 gap-3">
                  {[
                    ['Matched windows', okPairs, `${result.interval_minutes}-min averages`],
                    ['Skipped (node gaps)', result.skipped_low_coverage, 'under 75% coverage'],
                    ['Node readings used', result.node_readings_in_range, 'real readings only'],
                    ['PM2.5 R² (corrected)', fmt(result.stats.pm25_corrected?.r2, 2), result.station_name || 'reference station'],
                  ].map(([k, v, sub]) => (
                    <div key={k} className="tech-card bg-white border border-slate-200/80 rounded-xl p-3">
                      <div className="text-[10.5px] uppercase tracking-wide text-slate-500 font-semibold">{k}</div>
                      <div className="text-2xl font-extrabold text-slate-900 font-mono">{v}</div>
                      <div className="text-[10.5px] text-slate-500">{sub}</div>
                    </div>
                  ))}
                </div>

                {okPairs === 0 ? (
                  <div className="tech-card bg-white border border-amber-200 rounded-2xl p-4 text-sm text-amber-800">
                    No window had both station data and enough node readings. Check that the time zone is right and that the node
                    was online during {result.range_utc[0].slice(0, 16)} → {result.range_utc[1].slice(0, 16)} UTC.
                  </div>
                ) : (
                  <>
                    <div className="tech-card bg-white border border-slate-200/80 rounded-2xl p-4">
                      <div className="flex items-center justify-between mb-2 flex-wrap gap-2">
                        <div className="text-sm font-bold text-slate-800">Accuracy against {result.station_name || 'the reference'}</div>
                        <span className="text-[10.5px] text-slate-500">Bias, MAE and RMSE in µg/m³. Slope and intercept: node = slope × reference + intercept.</span>
                      </div>
                      <StatsTable stats={result.stats} />
                      <p className="text-[10.5px] text-slate-500 mt-2 mb-0">
                        EPA targets are written for 24-hour averages; shorter windows are a stricter test. “Corrected” is the node's humidity correction.
                      </p>
                    </div>

                    <div className="flex gap-1">
                      {['pm25', 'pm10'].map(p => (
                        <button key={p} onClick={() => setPol(p)}
                          className={`px-3 py-1 rounded-lg text-xs font-semibold border ${pol === p ? 'bg-white border-slate-300 text-violet-700' : 'bg-slate-100 border-transparent text-slate-600'}`}>
                          {p === 'pm25' ? 'PM2.5' : 'PM10'}
                        </button>
                      ))}
                    </div>
                    <div className="grid grid-cols-1 2xl:grid-cols-2 gap-4">
                      <div className="tech-card bg-white border border-slate-200/80 rounded-2xl p-4">
                        <div className="text-sm font-bold text-slate-800 mb-1">Node vs reference, each {result.interval_minutes}-min window</div>
                        <ScatterPanel pairs={result.pairs} pol={pol} />
                      </div>
                      <div className="tech-card bg-white border border-slate-200/80 rounded-2xl p-4">
                        <div className="text-sm font-bold text-slate-800 mb-1">Over time</div>
                        <TimelinePanel pairs={result.pairs} pol={pol} />
                      </div>
                    </div>
                  </>
                )}
              </>
            )}

            <div>
              <div className="flex items-center gap-2 mb-2 text-sm font-bold text-slate-800">
                <BadgeCheck size={16} className="text-violet-600" /> Source classifier evidence
              </div>
              <ModelCardPanel nodeId={30} />
              <p className="text-[11px] text-slate-500 mt-2">
                Record labelled sessions (traffic, burning, dust…) from the Overview page; they become the real training and test set.
              </p>
            </div>
          </section>
        </div>
      </main>
    </div>
  );
}
