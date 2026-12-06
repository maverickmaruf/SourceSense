import React, { useState, useEffect, useCallback, useMemo } from 'react';
import {
  Activity,
  Zap,
  TrendingUp,
  ShieldCheck,
  Download,
  BarChart3,
  Server,
  DollarSign,
  FileText,
  Radio
} from 'lucide-react';
import AppNavbar from '../components/AppNavbar';
import CyberPhysicalPipeline from '../components/CyberPhysicalPipeline';
import NodeMap from '../components/NodeMap';
import ActionWindow from '../components/ActionWindow';
import ActionPropertiesCard from '../components/ActionPropertiesCard';
import LiveReadingsCard from '../components/LiveReadingsCard';
import LabelSessionPanel from '../components/LabelSessionPanel';
import KpiTile from '../components/ui/KpiTile';
import PageHeader from '../components/ui/PageHeader';
import { humanize } from '../utils/format';
import AQIBadge from '../components/AQIBadge';
import TimelineChart from '../components/TimelineChart';
import DataQualityPanel from '../components/DataQualityPanel';
import DeviceHealthMonitor from '../components/DeviceHealthMonitor';
import EconomicAnalysis from '../components/EconomicAnalysis';
import { useWebSocket } from '../hooks/useWebSocket';
import { api } from '../utils/api';
import RecordStrip from '../components/RecordStrip';
import { isPhysicalNode as isPhysical, readingIntervalLabel } from '../utils/nodeKind';

function greeting() {
  const h = new Date().getHours();
  return h < 5 ? 'Good evening' : h < 12 ? 'Good morning' : h < 17 ? 'Good afternoon' : 'Good evening';
}

export default function Dashboard() {
  const [nodes, setNodes] = useState([]);
  const [selectedNodeId, setSelectedNodeId] = useState(null);
  const [latestReadings, setLatestReadings] = useState({});
  const [prevReadings, setPrevReadings] = useState({});
  const [readings, setReadings] = useState([]);
  const [_loading, setLoading] = useState(true);
  const [activeTab, setActiveTab] = useState('health');

  // Every live packet is merged as it arrives, so a burst (or a backlog the
  // device flushes after a Wi-Fi drop) never loses a reading on screen.
  const handlePacket = useCallback((pkt) => {
    if (!pkt || pkt.node_id == null) return;
    const ts = (r) => new Date(r?.timestamp || 0).getTime();
    setLatestReadings((prev) => {
      const old = prev[pkt.node_id];
      if (old && ts(old) > ts(pkt)) return prev; // late backlog packet: keep the newer one on top
      if (old) setPrevReadings((p) => ({ ...p, [pkt.node_id]: old }));
      return { ...prev, [pkt.node_id]: pkt };
    });
    setReadings((prev) => {
      if (prev.length && prev[0].node_id !== pkt.node_id) return prev;
      const rest = prev.filter((r) => r.id !== pkt.id);
      return [...rest, pkt].sort((a, b) => ts(b) - ts(a)).slice(0, 200);
    });
  }, []);
  const { connected: wsConnected, packets: wsPackets, lastPacketAt } = useWebSocket(selectedNodeId, handlePacket);

  // Load all nodes on mount
  useEffect(() => {
    api.getNodes()
      .then((data) => {
        const nodeList = Array.isArray(data) ? data : [];
        setNodes(nodeList);
        if (nodeList.length > 0) {
          const defaultNode =
            nodeList.find((n) => n.id === 30 || n.name.toLowerCase().includes('physical') || n.name.toLowerCase().includes('edge')) ||
            nodeList.find((n) => n.name.includes('Judge')) ||
            nodeList.find((n) => n.name.includes('Gulshan') && n.name.startsWith('Node-01')) ||
            nodeList.find((n) => n.name.startsWith('Node-01')) ||
            nodeList[0];
          setSelectedNodeId(defaultNode.id);
        }
      })
      .catch(() => setNodes([]))
      .finally(() => setLoading(false));
  }, []);

  // Poll global latest readings for fleet map & KPIs
  useEffect(() => {
    const loadGlobalLatest = () => {
      api.getReadings(null, 100)
        .then((results) => {
          const list = Array.isArray(results) ? results : [];
          const latestMap = {};
          list.forEach((r) => {
            if (r && r.node_id && !latestMap[r.node_id]) {
              latestMap[r.node_id] = r;
            }
          });
          setLatestReadings((prev) => ({ ...prev, ...latestMap }));
        })
        .catch(() => {});
    };

    loadGlobalLatest();
    const interval = setInterval(loadGlobalLatest, 4000);
    return () => clearInterval(interval);
  }, []);

  // Load history when selected node changes
  const loadReadings = useCallback(() => {
    if (!selectedNodeId) return;
    api.getReadings(selectedNodeId, 100)
      .then((data) => {
        const list = Array.isArray(data) ? data : [];
        setReadings(list);
      })
      .catch(() => {});
  }, [selectedNodeId]);

  useEffect(() => {
    loadReadings();
  }, [loadReadings]);

  const selectedNode = nodes.find((n) => n.id === selectedNodeId);
  const currentReading = latestReadings[selectedNodeId];
  const prevReading = prevReadings[selectedNodeId];

  const isPhysicalNode = useMemo(() => isPhysical(selectedNode), [selectedNode]);
  const intervalLabel = useMemo(() => readingIntervalLabel(readings), [readings]);
  const physicalCount = useMemo(() => nodes.filter((n) => isPhysical(n)).length, [nodes]);

  // Fast live polling fallback (every 3s) for the physical node so continuous 5s packets show immediately
  useEffect(() => {
    if (!isPhysicalNode || !selectedNodeId) return;
    const pollPhysical = () => {
      api.getReadings(selectedNodeId, 100)
        .then((data) => {
          const list = Array.isArray(data) ? data : [];
          if (list.length > 0) {
            setReadings(list);
            setLatestReadings((prev) => ({ ...prev, [selectedNodeId]: list[0] }));
          }
        })
        .catch(() => {});
    };
    const timer = setInterval(pollPhysical, 3000);
    return () => clearInterval(timer);
  }, [isPhysicalNode, selectedNodeId]);

  const activeRelaysCount = nodes.filter((n) => latestReadings[n.id]?.relay_state).length;

  const fleetAvgAqi = useMemo(() => {
    const vals = nodes.map((n) => latestReadings[n.id]?.aqi).filter(Boolean);
    return vals.length ? Math.round(vals.reduce((a, b) => a + b, 0) / vals.length) : '—';
  }, [nodes, latestReadings]);

  const fleetAvgTrust = useMemo(() => {
    const vals = nodes.map((n) => latestReadings[n.id]?.sensor_trust_score).filter((v) => v != null);
    return vals.length ? Math.round(vals.reduce((a, b) => a + b, 0) / vals.length) : '—';
  }, [nodes, latestReadings]);

  // Recent relay events stream
  const eventLogs = useMemo(() => {
    const logs = [];
    if (!readings || readings.length < 2) return logs;
    for (let i = 0; i < readings.length - 1; i++) {
      if (readings[i].relay_state !== readings[i + 1].relay_state) {
        logs.push(readings[i]);
      }
    }
    if (logs.length === 0 && readings[0]?.relay_state) {
      logs.push(readings[0]);
    }
    return logs.slice(0, 8);
  }, [readings]);

  // Hotspots sorted list
  const sortedHotspots = useMemo(() => {
    return [...nodes].sort((a, b) => (latestReadings[b.id]?.aqi || 0) - (latestReadings[a.id]?.aqi || 0));
  }, [nodes, latestReadings]);

  return (
    <div className="min-h-screen bg-transparent text-slate-900 flex flex-col font-sans selection:bg-violet-100 selection:text-violet-900">
      {/* ── Clean Frosted Navbar ── */}
      <AppNavbar
        nodes={nodes}
        selectedNodeId={selectedNodeId}
        onSelectNode={setSelectedNodeId}
        wsConnected={wsConnected}
        activeRelaysCount={activeRelaysCount}
      />

      <main className="flex-1 max-w-[1780px] w-full mx-auto px-4 py-4 space-y-4">
        <PageHeader
          eyebrow={greeting()}
          title="Air quality overview"
          description={selectedNode
            ? `Showing ${selectedNode.name} · ${isPhysicalNode ? 'physical ESP32 node' : 'simulated node'} · ${nodes.length} nodes in the network`
            : 'Waiting for nodes to report'}
          actions={nodes.length > 0 && (
            <label className="flex items-center gap-2 text-[12px] text-slate-500">
              Node
              <select className="tech-select text-xs min-w-[220px]" value={selectedNodeId || ''}
                onChange={(e) => setSelectedNodeId(Number(e.target.value))}>
                {nodes.map((n) => (
                  <option key={n.id} value={n.id}>{n.name}{isPhysical(n) ? ' · Physical' : ' · Simulated'}</option>
                ))}
              </select>
            </label>
          )}
        />

        {/* ── 5-Stage Closed-Loop Pipeline Strip ── */}
        <CyberPhysicalPipeline
          reading={currentReading}
          selectedNode={selectedNode}
          intervalLabel={intervalLabel}
        />

        {/* ── Fleet KPIs ── */}
        <div className="grid grid-cols-2 md:grid-cols-5 gap-3">
          <KpiTile icon={Server} tone="emerald" value={physicalCount} unit="physical"
            label={`Nodes reporting · ${nodes.length - physicalCount} simulated`} />
          <KpiTile icon={Activity} tone="amber" value={typeof fleetAvgAqi === 'number' ? fleetAvgAqi : '—'} unit="AQI"
            label="Network average (CPCB)" />
          <KpiTile icon={Zap} tone={activeRelaysCount > 0 ? 'rose' : 'slate'} pulse={activeRelaysCount > 0}
            value={activeRelaysCount} unit="dispatched" label="Active mitigations" />
          <KpiTile icon={TrendingUp} tone="violet" value={intervalLabel}
            label={`Reporting interval · ${isPhysicalNode ? 'ESP32 node' : 'simulated node'}`} />
          <KpiTile icon={ShieldCheck} tone="emerald" className="col-span-2 md:col-span-1"
            value={typeof fleetAvgTrust === 'number' ? fleetAvgTrust : '—'} unit={typeof fleetAvgTrust === 'number' ? '%' : ''}
            label="Average sensor trust" />
        </div>

        {/* ── Primary Row: Geospatial Map + 3D Action Center ── */}
        <div className="grid grid-cols-1 lg:grid-cols-12 gap-4">
          {/* Left Column (7 cols): Map & Hotspot Drawer */}
          <div className="lg:col-span-7 flex flex-col gap-3 min-h-0">
            <div className="tech-card overflow-hidden flex-1 flex flex-col min-h-0 bg-white/80 backdrop-blur-xl border border-slate-200/80 rounded-2xl shadow-[0_8px_30px_rgb(0,0,0,0.04)]">
              <div className="tech-card-header">
                <span className="tech-card-title">
                  <span className="tech-card-title-dot" />
                  Network map
                </span>
                <div className="flex items-center gap-2">
                  <span className="text-[11px] font-mono text-slate-600">
                    Selected: <strong className="text-slate-900">{selectedNode?.name || 'None'}</strong>
                  </span>
                  <span className="tech-badge tech-badge-clean">
                    {nodes.length} nodes on map
                  </span>
                </div>
              </div>

              {/* Map View */}
              <div className="relative bg-slate-100/50 flex-1 min-h-[420px]">
                <div className="absolute inset-2">
                <NodeMap
                  height="100%"
                  nodes={nodes}
                  latestReadings={latestReadings}
                  selectedNodeId={selectedNodeId}
                  onSelectNode={setSelectedNodeId}
                />
                </div>
              </div>

              {/* Hotspots Quick Scroller */}
              <div className="p-2.5 shrink-0 bg-slate-50/70 backdrop-blur-md border-t border-slate-200/80 flex items-center gap-2 overflow-x-auto">
                <span className="text-[10px] font-mono font-bold text-slate-500 uppercase shrink-0 mr-1 flex items-center gap-1">
                  <Radio size={11} className="text-violet-600" />
                  Hotspots:
                </span>
                {sortedHotspots.slice(0, 6).map((n) => {
                  const r = latestReadings[n.id];
                  const aqi = r?.aqi ?? '—';
                  const isActuated = !!r?.relay_state;
                  const isSelected = selectedNodeId === n.id;

                  let aqiBadgeColor = 'text-emerald-700 bg-emerald-50/90 border-emerald-200';
                  if (typeof aqi === 'number') {
                    if (aqi > 200) aqiBadgeColor = 'text-rose-700 bg-rose-50/90 border-rose-200';
                    else if (aqi > 100) aqiBadgeColor = 'text-amber-700 bg-amber-50/90 border-amber-200';
                  }

                  return (
                    <button
                      key={n.id}
                      onClick={() => setSelectedNodeId(n.id)}
                      className={`flex items-center gap-2 px-3 py-1 rounded-xl text-xs font-mono transition-all shrink-0 border backdrop-blur-md ${
                        isSelected
                          ? 'bg-violet-50/90 border-violet-400 text-violet-900 shadow-sm font-bold ring-1 ring-violet-500/20'
                          : 'bg-white/80 border-slate-200/80 text-slate-700 hover:border-slate-300 hover:bg-white'
                      }`}
                    >
                      <span className={`w-1.5 h-1.5 rounded-full ${isActuated ? 'bg-rose-500 animate-pulse' : 'bg-emerald-500'}`} />
                      <span className="truncate max-w-[120px] font-sans font-medium">{n.name}</span>
                      <span className={`px-1.5 py-0.2 rounded-md border text-[10px] font-extrabold ${aqiBadgeColor}`}>
                        {aqi}
                      </span>
                    </button>
                  );
                })}
              </div>
            </div>
          </div>

          {/* Right Column (5 cols): Action Command Center */}
          <div className="lg:col-span-5 flex flex-col gap-4">
            {/* 3D Action Window */}
            <div className="h-[330px] shrink-0">
              <ActionWindow
                classifierLabel={currentReading?.classifier_label}
                isRelayOn={currentReading?.relay_state}
                confidence={currentReading?.classifier_confidence}
                reason={currentReading?.action_reason}
                isGoodAqi={(currentReading?.aqi || 0) <= 100}
                aqi={currentReading?.aqi}
                intensity={currentReading?.intensity || 75}
              />
            </div>

            {/* Cloud action plan: fixed height so the row never jumps */}
            <div className="h-[420px] shrink-0">
              <ActionPropertiesCard
                reading={currentReading}
                selectedNode={selectedNode}
              />
            </div>
          </div>
        </div>

        {/* ── Secondary Row: 4-Card Intelligence & Vitals ── */}
        <div className="grid grid-cols-1 md:grid-cols-2 lg:grid-cols-4 gap-4">
          {/* Card 1: CPCB AQI Matrix */}
          <div className="tech-card flex flex-col md:h-[320px] bg-white/80 backdrop-blur-xl border border-slate-200/80 rounded-2xl shadow-[0_8px_30px_rgb(0,0,0,0.03)]">
            <div className="tech-card-header">
              <span className="tech-card-title">
                <span className="tech-card-title-dot bg-amber-500" />
                Air quality index (AQI)
              </span>
              <span className="tech-badge tech-badge-muted">CPCB NAQI</span>
            </div>
            <div className="tech-card-body flex-1 min-h-0 flex items-center justify-center">
              <AQIBadge
                aqi={currentReading?.aqi}
                category={currentReading?.aqi_category}
                size="lg"
                pm25Subindex={currentReading?.aqi_pm25_subindex}
                pm10Subindex={currentReading?.aqi_pm10_subindex}
                prevAqi={prevReading?.aqi}
              />
            </div>
          </div>

          {/* Card 2: TinyML Source Classification */}
          <div className="tech-card flex flex-col md:h-[320px] bg-white/80 backdrop-blur-xl border border-slate-200/80 rounded-2xl shadow-[0_8px_30px_rgb(0,0,0,0.03)]">
            <div className="tech-card-header">
              <span className="tech-card-title">
                <span className="tech-card-title-dot bg-violet-500" />
                Likely pollution source
              </span>
              <span className="tech-badge tech-badge-cyber">Cloud classifier</span>
            </div>
            <div className="tech-card-body flex-1 min-h-0 flex flex-col">
              {currentReading?.classifier_label ? (
                <div className="flex-1 flex flex-col">
                  <div className="text-[10px] font-mono text-slate-500 uppercase">Most likely source</div>
                  <div className="text-lg font-extrabold text-violet-700 tracking-tight mt-0.5 font-sans">
                    {currentReading.classifier_label.replace(/_/g, ' ').replace(/^./, (c) => c.toUpperCase())}
                  </div>
                  <div className="mt-3">
                    <div className="flex justify-between text-xs font-mono mb-1">
                      <span className="text-slate-500">Model confidence</span>
                      <span className="text-slate-900 font-extrabold">
                        {currentReading.classifier_confidence != null ? `${(currentReading.classifier_confidence * 100).toFixed(1)}%` : '—'}
                      </span>
                    </div>
                    <div className="h-1.5 w-full bg-slate-200/70 rounded-full overflow-hidden">
                      <div
                        className="h-full bg-gradient-to-r from-violet-600 to-cyan-500 rounded-full transition-all duration-700"
                        style={{ width: `${(currentReading.classifier_confidence ?? 0) * 100}%` }}
                      />
                    </div>
                    <p className="text-[11px] text-slate-500 m-0 mt-2 leading-snug">When confidence is too low the classifier abstains and no action is sent.</p>
                  </div>
                  <div className="mt-auto p-2.5 rounded-xl bg-slate-50/70 backdrop-blur-md border border-slate-200/80 font-mono text-[10.5px] text-slate-600 space-y-1">
                    <div className="flex justify-between">
                      <span>Gas sensor array:</span>
                      <span className="text-emerald-700 font-bold">
                        {isPhysicalNode || currentReading?.mq4 == null ? '3-channel ESP32 (MQ-2/7/135)' : '7-channel legacy'}
                      </span>
                    </div>
                    <div className="flex justify-between">
                      <span>Training data:</span>
                      <span className="text-amber-700 font-medium">Synthetic, not yet validated</span>
                    </div>
                  </div>
                </div>
              ) : (
                <div className="flex-1 flex items-center justify-center text-center text-slate-400 text-xs">
                  Waiting for a classified reading
                </div>
              )}
            </div>
          </div>

          {/* Card 3: 30-Min Predictive Horizon */}
          <div className="tech-card flex flex-col md:h-[320px] bg-white/80 backdrop-blur-xl border border-slate-200/80 rounded-2xl shadow-[0_8px_30px_rgb(0,0,0,0.03)]">
            <div className="tech-card-header">
              <span className="tech-card-title">
                <span className="tech-card-title-dot bg-indigo-500" />
                30-minute PM10 outlook
              </span>
              <span className="tech-badge tech-badge-muted">Trend</span>
            </div>
            <div className="tech-card-body flex-1 min-h-0 flex flex-col gap-3">
              <div className="grid grid-cols-3 gap-2 text-center">
                <div className="p-2 rounded-xl bg-slate-50/70 backdrop-blur-md border border-slate-200/80">
                  <div className="text-[9.5px] font-mono text-slate-500">+10 min</div>
                  <div className="text-sm font-mono font-extrabold text-slate-800 mt-0.5">
                    {currentReading?.forecast_10m != null ? Math.round(currentReading.forecast_10m) : '—'} <span className="text-[9px] text-slate-400">µg</span>
                  </div>
                </div>
                <div className="p-2 rounded-xl bg-slate-50/70 backdrop-blur-md border border-slate-200/80">
                  <div className="text-[9.5px] font-mono text-slate-500">+20 min</div>
                  <div className="text-sm font-mono font-extrabold text-slate-800 mt-0.5">
                    {currentReading?.forecast_20m != null ? Math.round(currentReading.forecast_20m) : '—'} <span className="text-[9px] text-slate-400">µg</span>
                  </div>
                </div>
                <div className="p-2 rounded-xl bg-slate-50/70 backdrop-blur-md border border-slate-200/80">
                  <div className="text-[9.5px] font-mono text-slate-500">+30 min</div>
                  <div className="text-sm font-mono font-extrabold text-violet-700 mt-0.5">
                    {currentReading?.forecast_30m != null ? Math.round(currentReading.forecast_30m) : '—'} <span className="text-[9px] text-slate-400">µg</span>
                  </div>
                </div>
              </div>

              <div className="mt-auto p-2.5 rounded-xl bg-violet-50/70 backdrop-blur-md border border-violet-200/80 text-xs">
                <div className="flex items-center justify-between text-slate-600 font-mono text-[10.5px] mb-1">
                  <span>Trend trajectory:</span>
                  {currentReading?.forecast_30m != null && currentReading?.pm10_corrected != null ? (
                    <span className={`font-extrabold ${currentReading.forecast_30m > currentReading.pm10_corrected ? 'text-rose-600' : 'text-emerald-600'}`}>
                      {currentReading.forecast_30m > currentReading.pm10_corrected ? '▲ Rising' : '▼ Falling or flat'}
                    </span>
                  ) : (
                    <span className="font-extrabold text-slate-400">Not enough data</span>
                  )}
                </div>
                <p className="text-[10.5px] text-slate-600 m-0 leading-relaxed">
                  Extrapolates the smoothed PM10 slope of the last minutes. Its error has not been measured yet, so treat it as a trend, not a prediction.
                </p>
              </div>
            </div>
          </div>

          {/* Card 4: Sensor Trust & Quality Score */}
          <div className="tech-card flex flex-col md:h-[320px] bg-white/80 backdrop-blur-xl border border-slate-200/80 rounded-2xl shadow-[0_8px_30px_rgb(0,0,0,0.03)]">
            <div className="tech-card-header">
              <span className="tech-card-title">
                <span className="tech-card-title-dot bg-emerald-500" />
                Sensor trust and quality
              </span>
              <span className="tech-badge tech-badge-clean">Live checks</span>
            </div>
            <div className="tech-card-body flex-1 min-h-0 flex flex-col gap-3">
              <div className="flex items-center justify-between">
                <div>
                  <div className="text-[10px] font-mono text-slate-500">Active trust score</div>
                  <div className="text-2xl font-mono font-extrabold text-emerald-600 mt-0.5">
                    {currentReading?.sensor_trust_score != null ? `${Number(currentReading.sensor_trust_score).toFixed(1)}%` : '—'}
                  </div>
                </div>
                <div className="text-right">
                  <div className="text-[10px] font-mono text-slate-500">Calibration offset</div>
                  <div className="text-xs font-mono text-slate-700 mt-1 font-semibold">
                    a: {selectedNode?.calib_a ?? '—'} | b: {selectedNode?.calib_b ?? '—'}
                  </div>
                </div>
              </div>
              <div className="h-1.5 w-full bg-slate-200/70 rounded-full overflow-hidden">
                <div
                  className="h-full bg-gradient-to-r from-emerald-500 to-teal-400 rounded-full transition-all duration-700"
                  style={{ width: `${Math.max(0, Math.min(100, Number(currentReading?.sensor_trust_score ?? 0)))}%` }}
                />
              </div>

              <div className="mt-auto space-y-1.5 font-mono text-[10.5px] text-slate-600 border-t border-slate-200/60 pt-2">
                <div className="flex justify-between">
                  <span>Relative humidity factor:</span>
                  <span className="text-slate-900 font-medium">{(currentReading?.humidity_used ?? currentReading?.humidity_percent) != null ? `${Math.round(currentReading?.humidity_used ?? currentReading?.humidity_percent)}%` : '—'}</span>
                </div>
                <div className="flex justify-between">
                  <span>Validation flags:</span>
                  {(() => {
                    const flags = Object.entries(currentReading?.quality_flags || {}).filter(([k]) => k !== 'gap_minutes');
                    if (!currentReading) return <span className="text-slate-400 font-medium">—</span>;
                    return flags.length === 0
                      ? <span className="text-emerald-700 font-bold">None raised</span>
                      : (() => { const txt = flags.map(([k, v]) => `${k}: ${String(v).replace(/_/g, ' ')}`).join(', '); return <span className="text-amber-700 font-bold truncate max-w-[60%] text-right" title={txt}>{txt}</span>; })();
                  })()}
                </div>
                <div className="flex justify-between">
                  <span>Data source:</span>
                  <span className={`font-bold ${isPhysicalNode ? 'text-emerald-700' : 'text-amber-700'}`}>
                    {isPhysicalNode ? 'Physical ESP32 sensor' : 'Simulated node'}
                  </span>
                </div>
              </div>
            </div>
          </div>
        </div>

        {/* ── Live packet stream + stored record for the selected node ── */}
        <RecordStrip
          nodeId={selectedNodeId}
          nodeName={selectedNode?.name}
          isPhysicalNode={isPhysicalNode}
          connected={wsConnected}
          packets={wsPackets}
          lastPacketAt={lastPacketAt}
        />

        {/* ── Tertiary Row: Live Sensor Telemetry ── */}
        <div className="w-full">
          <LiveReadingsCard
            reading={currentReading}
            readings={readings}
            isPhysicalNode={isPhysicalNode}
            selectedNode={selectedNode}
          />
        </div>

        {/* ── Ground-truth recording for the source classifier (physical node only) ── */}
        {isPhysicalNode && selectedNodeId && (
          <div className="w-full">
            <LabelSessionPanel nodeId={selectedNodeId} />
          </div>
        )}

        {/* ── Quaternary Row: PM Timeseries Chart ── */}
        <div className="w-full">
          <TimelineChart
            readings={readings}
            pm10Threshold={selectedNode?.pm10_threshold || 50}
          />
        </div>

        {/* ── Deep Technical Console (Tabbed Frosted Glass Center) ── */}
        <div className="tech-card bg-white/80 backdrop-blur-xl border border-slate-200/80 rounded-2xl shadow-[0_8px_30px_rgb(0,0,0,0.04)] overflow-hidden">
          <div className="tech-card-header border-b border-slate-200/80 flex items-center justify-between flex-wrap gap-2">
            <div className="flex items-center gap-1 bg-slate-100/70 backdrop-blur-md p-1 rounded-xl border border-slate-200/80">
              <button
                onClick={() => setActiveTab('health')}
                className={`flex items-center gap-1.5 px-3.5 py-1.5 rounded-lg text-xs font-semibold tracking-normal transition-all ${
                  activeTab === 'health'
                    ? 'bg-white text-violet-700 shadow-sm border border-slate-200/80 font-bold'
                    : 'text-slate-600 hover:text-slate-900'
                }`}
              >
                <Server size={13} />
                <span>Device health</span>
              </button>

              <button
                onClick={() => setActiveTab('quality')}
                className={`flex items-center gap-1.5 px-3.5 py-1.5 rounded-lg text-xs font-semibold tracking-normal transition-all ${
                  activeTab === 'quality'
                    ? 'bg-white text-violet-700 shadow-sm border border-slate-200/80 font-bold'
                    : 'text-slate-600 hover:text-slate-900'
                }`}
              >
                <BarChart3 size={13} />
                <span>Data quality</span>
              </button>

              <button
                onClick={() => setActiveTab('economics')}
                className={`flex items-center gap-1.5 px-3.5 py-1.5 rounded-lg text-xs font-semibold tracking-normal transition-all ${
                  activeTab === 'economics'
                    ? 'bg-white text-violet-700 shadow-sm border border-slate-200/80 font-bold'
                    : 'text-slate-600 hover:text-slate-900'
                }`}
              >
                <DollarSign size={13} />
                <span>Cost model</span>
              </button>

              <button
                onClick={() => setActiveTab('events')}
                className={`flex items-center gap-1.5 px-3.5 py-1.5 rounded-lg text-xs font-semibold tracking-normal transition-all ${
                  activeTab === 'events'
                    ? 'bg-white text-violet-700 shadow-sm border border-slate-200/80 font-bold'
                    : 'text-slate-600 hover:text-slate-900'
                }`}
              >
                <FileText size={13} />
                <span>Recent actions</span>
              </button>
            </div>

            <div className="flex items-center gap-2">
              <button
                onClick={() => api.exportCSV(selectedNodeId)}
                className="tech-btn"
                title="Every stored reading for this node, all columns"
              >
                <Download size={13} />
                <span>Download full record</span>
              </button>
            </div>
          </div>

          <div className="p-4 bg-white/60 backdrop-blur-sm">
            {activeTab === 'health' && (
              <DeviceHealthMonitor nodes={nodes} latestReadings={latestReadings} />
            )}

            {activeTab === 'quality' && (
              <DataQualityPanel readings={readings} />
            )}

            {activeTab === 'economics' && (
              <EconomicAnalysis />
            )}

            {activeTab === 'events' && (
              <div>
                <div className="flex items-center justify-between mb-3">
                  <div className="text-xs font-mono text-slate-500 uppercase tracking-wide">
                    RECENT ACTUATION TRANSITIONS (LAST {eventLogs.length} EVENTS)
                  </div>
                  <span className="text-xs text-slate-400 font-mono">Live transition log</span>
                </div>

                {eventLogs.length === 0 ? (
                  <div className="text-center py-8 text-slate-400 font-mono text-xs">
                    No action dispatches recorded in current telemetry window.
                  </div>
                ) : (
                  <div className="overflow-x-auto rounded-xl border border-slate-200/80">
                    <table className="w-full text-left font-mono text-xs">
                      <thead className="bg-slate-50/80 backdrop-blur-md text-slate-600 uppercase text-[10px] border-b border-slate-200/80">
                        <tr>
                          <th className="p-2.5">Timestamp</th>
                          <th className="p-2.5">Cloud action</th>
                          <th className="p-2.5">Target classification</th>
                          <th className="p-2.5">PM10 Corrected</th>
                          <th className="p-2.5">Action rationale</th>
                        </tr>
                      </thead>
                      <tbody className="divide-y divide-slate-100 bg-white/70">
                        {eventLogs.map((log, idx) => (
                          <tr key={idx} className="hover:bg-slate-50/80 transition-colors">
                            <td className="p-2.5 text-slate-600">
                              {new Date(log.timestamp).toLocaleTimeString()}
                            </td>
                            <td className="p-2.5">
                              <span className={`px-2 py-0.5 rounded-md text-[10px] font-bold ${log.relay_state ? 'text-rose-700 bg-rose-50 border border-rose-200' : 'text-slate-600 bg-slate-100'}`}>
                                {log.relay_state ? 'Dispatched' : 'Stood down'}
                              </span>
                            </td>
                            <td className="p-2.5 text-violet-700 font-bold">
                              {humanize(log.classifier_label, 'Unknown')}
                            </td>
                            <td className="p-2.5 text-slate-800">
                              {log.pm10_corrected ? `${log.pm10_corrected.toFixed(1)} µg/m³` : '—'}
                            </td>
                            <td className="p-2.5 text-slate-600 truncate max-w-[320px]">
                              {log.action_reason || 'Autonomous regulation cycle'}
                            </td>
                          </tr>
                        ))}
                      </tbody>
                    </table>
                  </div>
                )}
              </div>
            )}
          </div>
        </div>
      </main>

      {/* ── Clean Frosted Footer ── */}
      <footer className="w-full border-t border-slate-200/80 bg-white/70 backdrop-blur-xl py-3 px-4 text-center text-xs text-slate-500 font-mono mt-8 shadow-sm">
        <div className="max-w-[1780px] mx-auto flex items-center justify-between flex-wrap gap-2">
          <span>SourceSense • Source-aware air quality monitoring and response</span>
          <span>ESP32 sensing node • Cloud random-forest classifier • Cloud action playbook</span>
          <span className="text-emerald-700 flex items-center gap-1.5 font-semibold">
            <span className={`w-1.5 h-1.5 rounded-full ${wsConnected ? 'bg-emerald-500 animate-pulse' : 'bg-rose-500'}`} /> {wsConnected ? 'Live connection' : 'No live connection'}
          </span>
        </div>
      </footer>
    </div>
  );
}
