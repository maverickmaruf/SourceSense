import React, { useState, useRef, useEffect } from 'react';
import { Canvas, useFrame } from '@react-three/fiber';
import { OrbitControls } from '@react-three/drei';
import * as THREE from 'three';
import { Label, Ground, SensorNode, PulseRing } from '../components/scene3d/kit';
import { Activity, AlertTriangle, Server, Leaf, Settings2, CheckCircle, RefreshCcw, Zap, Radio } from 'lucide-react';
import { LineChart, Line, CartesianGrid, Legend, XAxis, YAxis, Tooltip as RechartsTooltip, ResponsiveContainer } from 'recharts';
import AppNavbar from '../components/AppNavbar';
import PageHeader from '../components/ui/PageHeader';
import { api } from '../utils/api';
import { isPhysicalNode } from '../utils/nodeKind';

// --- State Machine Interfaces & Logic ---
const NODE_STATES = {
  NORMAL: 'NORMAL',
  ACTIVE: 'ACTIVE',
  PENDING_ACTION: 'PENDING_ACTION',
  FAULT: 'FAULT',
};

const STATE_COLORS = {
  [NODE_STATES.NORMAL]: '#10B981', // Emerald
  [NODE_STATES.ACTIVE]: '#7c5cff', // Blue
  [NODE_STATES.PENDING_ACTION]: '#D97706', // Amber
  [NODE_STATES.FAULT]: '#DC2626', // Crimson
};

const STATE_LABELS = {
  [NODE_STATES.NORMAL]: 'Normal',
  [NODE_STATES.ACTIVE]: 'Action dispatched',
  [NODE_STATES.PENDING_ACTION]: 'Pending (persistence delay)',
  [NODE_STATES.FAULT]: 'Sensor fault',
};

const initialNodes = [
  { id: 'N-01', location: 'Saki Vihar Road', state: NODE_STATES.NORMAL, pm25: 12, pm10: 25, flow: 0, dustRemoved: 1.2 },
  { id: 'N-02', location: 'Chandivali Farm Road', state: NODE_STATES.ACTIVE, pm25: 45, pm10: 80, flow: 120, dustRemoved: 4.5 },
  { id: 'N-03', location: 'Vikhroli industrial', state: NODE_STATES.PENDING_ACTION, pm25: 65, pm10: 110, flow: 0, dustRemoved: 2.1 },
  { id: 'N-04', location: 'Kanjurmarg industrial', state: NODE_STATES.NORMAL, pm25: 14, pm10: 28, flow: 0, dustRemoved: 1.4 },
  { id: 'N-05', location: 'Bhandup West', state: NODE_STATES.NORMAL, pm25: 15, pm10: 30, flow: 0, dustRemoved: 1.5 },
  { id: 'N-06', location: 'Marol MIDC', state: NODE_STATES.NORMAL, pm25: 18, pm10: 35, flow: 0, dustRemoved: 1.8 },
  { id: 'N-07', location: 'SEEPZ gate', state: NODE_STATES.NORMAL, pm25: 10, pm10: 20, flow: 0, dustRemoved: 1.0 },
  { id: 'N-08', location: 'Hiranandani Gardens', state: NODE_STATES.NORMAL, pm25: 22, pm10: 45, flow: 0, dustRemoved: 2.2 },
  { id: 'N-09', location: 'JVLR metro works', state: NODE_STATES.NORMAL, pm25: 25, pm10: 50, flow: 0, dustRemoved: 2.5 },
  { id: 'N-10', location: 'Chandivali towers', state: NODE_STATES.NORMAL, pm25: 20, pm10: 40, flow: 0, dustRemoved: 2.0 },
  { id: 'N-11', location: 'Vikhroli West', state: NODE_STATES.NORMAL, pm25: 30, pm10: 60, flow: 0, dustRemoved: 3.0 },
  { id: 'N-12', location: 'Raheja Vihar', state: NODE_STATES.NORMAL, pm25: 14, pm10: 28, flow: 0, dustRemoved: 1.4 },
  { id: 'N-13', location: 'Saki Naka junction', state: NODE_STATES.NORMAL, pm25: 16, pm10: 32, flow: 0, dustRemoved: 1.6 },
  { id: 'N-14', location: 'JVLR–IIT market gate', state: NODE_STATES.NORMAL, pm25: 35, pm10: 70, flow: 0, dustRemoved: 3.5 },
  { id: 'N-15', location: 'LBS Marg Kanjurmarg', state: NODE_STATES.NORMAL, pm25: 19, pm10: 38, flow: 0, dustRemoved: 1.9 },
  { id: 'N-16', location: 'EEH Vikhroli', state: NODE_STATES.NORMAL, pm25: 21, pm10: 42, flow: 0, dustRemoved: 2.1 },
  { id: 'N-17', location: 'Marol Naka', state: NODE_STATES.NORMAL, pm25: 17, pm10: 34, flow: 0, dustRemoved: 1.7 },
  { id: 'N-18', location: 'Hiranandani Avenue', state: NODE_STATES.NORMAL, pm25: 28, pm10: 56, flow: 0, dustRemoved: 2.8 },
  { id: 'N-19', location: 'Powai Lake road', state: NODE_STATES.NORMAL, pm25: 24, pm10: 48, flow: 0, dustRemoved: 2.4 },
  { id: 'N-20', location: 'Kanjurmarg dumping ground', state: NODE_STATES.NORMAL, pm25: 23, pm10: 46, flow: 0, dustRemoved: 2.3 },
  { id: 'N-21', location: 'Filterpada', state: NODE_STATES.NORMAL, pm25: 26, pm10: 52, flow: 0, dustRemoved: 2.6 },
  { id: 'N-22', location: 'Powai Lake shore', state: NODE_STATES.NORMAL, pm25: 29, pm10: 58, flow: 0, dustRemoved: 2.9 },
  { id: 'N-23', location: 'Vihar Lake', state: NODE_STATES.NORMAL, pm25: 13, pm10: 26, flow: 0, dustRemoved: 1.3 },
  { id: 'N-24', location: 'Aarey Road', state: NODE_STATES.NORMAL, pm25: 11, pm10: 22, flow: 0, dustRemoved: 1.1 },
  { id: 'N-25', location: 'Kanjurmarg station', state: NODE_STATES.NORMAL, pm25: 27, pm10: 54, flow: 0, dustRemoved: 2.7 },
];

// --- 3D state view: the node itself, showing what each state means ---
// The status light, ground ring and label all follow the selected state, so a
// viewer can read the state machine without knowing the colour code.
const TWIN_TEXT = {
  [NODE_STATES.NORMAL]: { node: 'Measuring normally', response: null },
  [NODE_STATES.ACTIVE]: { node: 'Reading confirmed', response: 'Response running here' },
  [NODE_STATES.PENDING_ACTION]: { node: 'High reading, re-checking', response: 'Response held until it persists' },
  [NODE_STATES.FAULT]: { node: 'Sensor fault: data held back', response: 'All dispatches blocked' },
};

function HoldTimer() {
  // Amber arc that fills up: the persistence delay counting down.
  const ref = useRef();
  useFrame(({ clock }) => {
    if (!ref.current) return;
    // Rebuild the arc only when it grows by one of 48 steps, not every frame.
    const step = Math.floor(((clock.getElapsedTime() * 0.25) % 1) * 48) + 1;
    if (ref.current.userData.step === step) return;
    ref.current.userData.step = step;
    ref.current.geometry.dispose();
    ref.current.geometry = new THREE.RingGeometry(0.95, 1.05, step, 1, Math.PI / 2, (Math.PI * 2 * step) / 48);
  });
  return (
    <mesh ref={ref} position={[0, 0.02, 0]} rotation={[-Math.PI / 2, 0, 0]}>
      <ringGeometry args={[0.95, 1.05, 48]} />
      <meshBasicMaterial color={STATE_COLORS[NODE_STATES.PENDING_ACTION]} side={THREE.DoubleSide} />
    </mesh>
  );
}

const DigitalTwin = ({ nodeState, overrideLevel }) => {
  const color = STATE_COLORS[nodeState];
  const text = TWIN_TEXT[nodeState];
  const isFault = nodeState === NODE_STATES.FAULT;
  return (
    <>
      <ambientLight intensity={0.85} />
      <directionalLight position={[6, 10, 6]} intensity={1.3} />
      <hemisphereLight args={['#f5f3ff', '#cbd5e1', 0.7]} />
      <group position={[0, -0.75, 0]}>
        <Ground size={[3.2, 2.4]} />
        <SensorNode led={color} blink={!isFault} pulse={nodeState === NODE_STATES.NORMAL}
          tilt={isFault ? 0.12 : 0} shake={isFault} />
        {nodeState === NODE_STATES.ACTIVE && (
          <PulseRing color={color} radius={0.6 + (overrideLevel / 100) * 0.9} speed={0.9} />
        )}
        {nodeState === NODE_STATES.PENDING_ACTION && <HoldTimer />}
        <Label position={[0.25, 1.1, 0.13]} kind={isFault ? 'source' : 'node'} align="right">{text.node}</Label>
        {text.response && (
          <Label position={[-0.2, 0.55, 0.13]} align="left" kind={nodeState === NODE_STATES.ACTIVE ? 'action' : isFault ? 'source' : 'waiting'}>
            {text.response}
          </Label>
        )}
      </group>
    </>
  );
};

export default function JudgeView() {
  const [nodes, setNodes] = useState(initialNodes);
  const [selectedNode, setSelectedNode] = useState(nodes[1]);
  const [overrideLevel, setOverrideLevel] = useState(50);

  // Derived stats
  const pendingCount = nodes.filter((n) => n.state === NODE_STATES.PENDING_ACTION).length;
  const activeCount = nodes.filter((n) => n.state === NODE_STATES.ACTIVE).length;
  const faultCount = nodes.filter((n) => n.state === NODE_STATES.FAULT).length;

  // Real recorded readings from the physical node (not the sandbox), so the page shows what the hardware measures.
  const [physical, setPhysical] = useState(null);
  const [recorded, setRecorded] = useState([]);
  const [transitions, setTransitions] = useState([]);

  useEffect(() => {
    let alive = true;
    const load = async () => {
      try {
        const list = await api.getNodes();
        const node = (Array.isArray(list) ? list : []).find(isPhysicalNode);
        if (!alive) return;
        setPhysical(node || null);
        if (!node) return;
        const rows = await api.getReadings(node.id, 120);
        if (!alive || !Array.isArray(rows)) return;
        setRecorded(rows
          .filter(r => r.is_synthetic !== true)
          .map(r => ({
            t: new Date(/[zZ]|[+-]\d{2}:?\d{2}$/.test(r.timestamp) ? r.timestamp : `${r.timestamp}Z`)
              .toLocaleTimeString([], { hour: '2-digit', minute: '2-digit', second: '2-digit', hour12: false }),
            ts: r.timestamp,
            pm25: r.pm2_5_corrected ?? r.pm2_5_raw,
            pm10: r.pm10_corrected ?? r.pm10_raw,
          }))
          .sort((a, b) => (a.ts < b.ts ? -1 : 1)));
      } catch {
        if (alive) setRecorded([]);
      }
    };
    load();
    const timer = setInterval(load, 15000);
    return () => { alive = false; clearInterval(timer); };
  }, []);

  const logTransition = (node, to) => {
    if (node.state === to) return;
    setTransitions(prev => [
      { at: new Date().toLocaleTimeString([], { hour12: false }), id: node.id, location: node.location, from: node.state, to },
      ...prev,
    ].slice(0, 12));
  };

  const handleNodeClick = (n) => {
    setSelectedNode(n);
  };

  const triggerFault = () => {
    logTransition(selectedNode, NODE_STATES.FAULT);
    const updated = nodes.map((n) =>
      n.id === selectedNode.id ? { ...n, state: NODE_STATES.FAULT, pm25: 0, pm10: 0, flow: 0 } : n
    );
    setNodes(updated);
    setSelectedNode(updated.find((n) => n.id === selectedNode.id));
  };

  const triggerActive = () => {
    logTransition(selectedNode, NODE_STATES.ACTIVE);
    const updated = nodes.map((n) =>
      n.id === selectedNode.id ? { ...n, state: NODE_STATES.ACTIVE, pm25: 45, pm10: 80, flow: 120 } : n
    );
    setNodes(updated);
    setSelectedNode(updated.find((n) => n.id === selectedNode.id));
  };

  const triggerNormal = () => {
    logTransition(selectedNode, NODE_STATES.NORMAL);
    const updated = nodes.map((n) =>
      n.id === selectedNode.id ? { ...n, state: NODE_STATES.NORMAL, pm25: 15, pm10: 28, flow: 0 } : n
    );
    setNodes(updated);
    setSelectedNode(updated.find((n) => n.id === selectedNode.id));
  };

  const triggerPending = () => {
    logTransition(selectedNode, NODE_STATES.PENDING_ACTION);
    const updated = nodes.map((n) =>
      n.id === selectedNode.id ? { ...n, state: NODE_STATES.PENDING_ACTION, pm25: 65, pm10: 110, flow: 0 } : n
    );
    setNodes(updated);
    setSelectedNode(updated.find((n) => n.id === selectedNode.id));
  };

  const resetAllNodes = () => {
    setNodes(initialNodes);
    setSelectedNode(initialNodes[1]);
    setTransitions([]);
  };

  return (
    <div className="min-h-screen bg-transparent text-slate-900 flex flex-col font-sans selection:bg-violet-100 selection:text-violet-900">
      <AppNavbar
        nodes={nodes.map((n) => ({ id: n.id, name: `${n.id} - ${n.location}` }))}
        selectedNodeId={selectedNode.id}
        onSelectNode={(id) => {
          const match = nodes.find((n) => n.id === id);
          if (match) setSelectedNode(match);
        }}
        activeRelaysCount={activeCount}
      />

      <main className="flex-1 max-w-[1780px] w-full mx-auto px-4 py-4 space-y-4">
        {/* Judge Protocol Banner */}
        <PageHeader
          eyebrow="Simulation"
          title="State machine sandbox"
          description="A scripted, in-browser sandbox (no API data) showing how each node reacts to a dispatched action, a pending delay and an injected sensor fault."
          badges={<span className="tech-badge tech-badge-cyber">Sandbox</span>}
          actions={(
            <button onClick={resetAllNodes} className="tech-btn text-xs">
              <RefreshCcw size={13} /> Reset sandbox
            </button>
          )}
        />

        {/* Fleet Status KPIs (4 Transparent Glass Cards) */}
        <div className="grid grid-cols-2 md:grid-cols-4 gap-3">
          <div className="tech-card p-3.5 flex items-center justify-between bg-white/80 backdrop-blur-xl border border-slate-200/80 rounded-2xl shadow-[0_8px_30px_rgb(0,0,0,0.03)]">
            <div>
              <div className="text-[10px] font-mono font-bold text-slate-500 uppercase">State machine health</div>
              <div className="text-xl font-mono font-extrabold text-emerald-600 mt-0.5">
                {faultCount === 0 ? 'No faults' : `${faultCount} faulted`}
              </div>
            </div>
            <div className="w-9 h-9 rounded-xl bg-emerald-50 border border-emerald-200 flex items-center justify-center text-emerald-600">
              <Server size={18} />
            </div>
          </div>

          <div className="tech-card p-3.5 flex items-center justify-between bg-white/80 backdrop-blur-xl border border-slate-200/80 rounded-2xl shadow-[0_8px_30px_rgb(0,0,0,0.03)]">
            <div>
              <div className="text-[10px] font-mono font-bold text-slate-500 uppercase">Actions dispatched</div>
              <div className="text-xl font-mono font-extrabold text-violet-600 mt-0.5">
                {activeCount} / {nodes.length}
              </div>
            </div>
            <div className="w-9 h-9 rounded-xl bg-violet-50 border border-violet-200 flex items-center justify-center text-violet-600">
              <Activity size={18} />
            </div>
          </div>

          <div className="tech-card p-3.5 flex items-center justify-between bg-white/80 backdrop-blur-xl border border-slate-200/80 rounded-2xl shadow-[0_8px_30px_rgb(0,0,0,0.03)]">
            <div>
              <div className="text-[10px] font-mono font-bold text-slate-500 uppercase">Pending (persistence delay)</div>
              <div className="text-xl font-mono font-extrabold text-amber-600 mt-0.5">
                {pendingCount} / {nodes.length}
              </div>
            </div>
            <div className="w-9 h-9 rounded-xl bg-amber-50 border border-amber-200 flex items-center justify-center text-amber-600">
              <Leaf size={18} />
            </div>
          </div>

          <div className="tech-card p-3.5 flex items-center justify-between bg-white/80 backdrop-blur-xl border border-slate-200/80 rounded-2xl shadow-[0_8px_30px_rgb(0,0,0,0.03)]">
            <div>
              <div className="text-[10px] font-mono font-bold text-slate-500 uppercase">Inspected node</div>
              <div className="text-xl font-mono font-extrabold text-slate-900 mt-0.5">
                {selectedNode.id}
              </div>
            </div>
            <span
              className="w-4 h-4 rounded-full border-2 border-white shadow-sm"
              style={{
                backgroundColor: STATE_COLORS[selectedNode.state],
                boxShadow: `0 0 10px ${STATE_COLORS[selectedNode.state]}`,
              }}
            />
          </div>
        </div>

        {/* Main Split: Topology Grid + Node Inspector Drawer */}
        <div className="grid grid-cols-1 lg:grid-cols-12 gap-4">
          {/* Left: Spatial Node Matrix & Telemetry */}
          <div className="lg:col-span-8 flex flex-col gap-4">
            {/* Spatial Grid */}
            <div className="tech-card p-4 bg-white/80 backdrop-blur-xl border border-slate-200/80 rounded-2xl shadow-[0_8px_30px_rgb(0,0,0,0.04)]">
              <div className="flex items-center justify-between mb-3 flex-wrap gap-2">
                <span className="text-xs font-mono font-bold text-slate-800 uppercase tracking-wide flex items-center gap-1.5">
                  <Radio size={12} className="text-violet-600" />
                  25-node sandbox grid (scripted values)
                </span>
                <div className="flex items-center gap-3 text-[10.5px] font-mono">
                  <span className="flex items-center gap-1.5 text-emerald-700 font-bold">
                    <span className="w-2 h-2 rounded-full bg-emerald-500" /> Normal
                  </span>
                  <span className="flex items-center gap-1.5 text-violet-700 font-bold">
                    <span className="w-2 h-2 rounded-full bg-violet-600" /> Dispatched
                  </span>
                  <span className="flex items-center gap-1.5 text-amber-700 font-bold">
                    <span className="w-2 h-2 rounded-full bg-amber-500" /> Pending
                  </span>
                  <span className="flex items-center gap-1.5 text-rose-700 font-bold">
                    <span className="w-2 h-2 rounded-full bg-rose-600" /> Fault
                  </span>
                </div>
              </div>

              {/* Grid Layout */}
              <div className="grid grid-cols-5 gap-2.5 p-3 bg-slate-50/70 backdrop-blur-md rounded-xl border border-slate-200/80">
                {nodes.map((node) => {
                  const isSelected = selectedNode.id === node.id;
                  const stateColor = STATE_COLORS[node.state];

                  return (
                    <button
                      key={node.id}
                      onClick={() => handleNodeClick(node)}
                      className={`p-2.5 rounded-xl border text-left transition-all duration-200 relative overflow-hidden backdrop-blur-md ${
                        isSelected
                          ? 'bg-violet-50/90 border-violet-400 shadow-md ring-2 ring-violet-500/20'
                          : 'bg-white/80 border-slate-200/80 hover:border-slate-300 hover:bg-white'
                      }`}
                    >
                      <div className="flex items-center justify-between mb-1">
                        <span className="font-mono text-xs font-extrabold text-slate-900">{node.id}</span>
                        <span
                          className="w-2.5 h-2.5 rounded-full border border-white"
                          style={{
                            backgroundColor: stateColor,
                            boxShadow: `0 0 6px ${stateColor}`,
                          }}
                        />
                      </div>
                      <div className="text-[10.5px] text-slate-600 font-medium truncate">{node.location}</div>
                      <div className="mt-1.5 flex items-center justify-between text-[10px] font-mono">
                        <span className="text-slate-400">PM10:</span>
                        <span className="text-slate-900 font-bold">{node.pm10}</span>
                      </div>
                    </button>
                  );
                })}
              </div>
            </div>

            {/* State transitions (sandbox) + real recorded readings (hardware) */}
            <div className="grid grid-cols-1 xl:grid-cols-5 gap-4">
              <div className="xl:col-span-2 tech-card p-4 bg-white/80 border border-slate-200/80 rounded-2xl">
                <div className="text-xs font-mono font-bold text-slate-800 uppercase tracking-wide mb-2">State transitions (sandbox)</div>
                {transitions.length === 0 ? (
                  <div className="text-[11px] text-slate-400 py-6 text-center">Use the scenario controls; each state change is listed here.</div>
                ) : (
                  <ul className="space-y-1.5 text-[11px] m-0 p-0 list-none">
                    {transitions.map((tr, i) => (
                      <li key={i} className="flex items-center gap-2">
                        <span className="font-mono text-slate-400 w-16 shrink-0">{tr.at}</span>
                        <span className="font-mono font-bold text-slate-800 w-10 shrink-0">{tr.id}</span>
                        <span style={{ color: STATE_COLORS[tr.from] }} className="font-semibold">{STATE_LABELS[tr.from]}</span>
                        <span className="text-slate-400">→</span>
                        <span style={{ color: STATE_COLORS[tr.to] }} className="font-semibold">{STATE_LABELS[tr.to]}</span>
                      </li>
                    ))}
                  </ul>
                )}
              </div>

              <div className="xl:col-span-3 tech-card p-4 bg-white/80 border border-slate-200/80 rounded-2xl">
                <div className="flex items-center justify-between mb-2 flex-wrap gap-2">
                  <span className="text-xs font-mono font-bold text-slate-800 uppercase tracking-wide">
                    Recorded by the physical node{physical ? ` — ${physical.name}` : ''}
                  </span>
                  <span className="tech-badge tech-badge-clean">Real data · last {recorded.length} readings</span>
                </div>
                {recorded.length === 0 ? (
                  <div className="h-[200px] flex items-center justify-center text-[11px] text-slate-400 text-center px-6">
                    {physical ? 'No readings from the physical node yet. Power the ESP32 node and they appear here.' : 'No physical node registered yet.'}
                  </div>
                ) : (
                  <div className="h-[200px] w-full">
                    <ResponsiveContainer width="100%" height="100%">
                      <LineChart data={recorded} margin={{ top: 4, right: 8, bottom: 0, left: 0 }}>
                        <CartesianGrid stroke="#eef2f7" vertical={false} />
                        <XAxis dataKey="t" tick={{ fontSize: 10, fill: '#64748b' }} minTickGap={40} />
                        <YAxis tick={{ fontSize: 10, fill: '#64748b' }} width={36} />
                        <RechartsTooltip formatter={(v) => (v == null ? '—' : `${Number(v).toFixed(1)} µg/m³`)}
                          contentStyle={{ borderRadius: 10, fontSize: 11, borderColor: '#e2e8f0' }} />
                        <Legend verticalAlign="top" height={22} iconSize={8} wrapperStyle={{ fontSize: 11, color: '#334155' }} />
                        <Line type="monotone" dataKey="pm25" name="PM2.5" stroke="#257de0" strokeWidth={2} dot={false} isAnimationActive={false} />
                        <Line type="monotone" dataKey="pm10" name="PM10" stroke="#f47230" strokeWidth={2} dot={false} isAnimationActive={false} />
                      </LineChart>
                    </ResponsiveContainer>
                  </div>
                )}
              </div>
            </div>
          </div>

          {/* Right: Node Inspector Drawer & Digital Twin */}
          <div className="lg:col-span-4 flex flex-col gap-4">
            <div className="tech-card p-4 flex flex-col h-full justify-between bg-white/80 backdrop-blur-xl border border-slate-200/80 rounded-2xl shadow-[0_8px_30px_rgb(0,0,0,0.04)]">
              <div>
                <div className="flex items-center justify-between pb-3 border-b border-slate-100 mb-3">
                  <div>
                    <div className="text-[10px] font-mono text-slate-500 uppercase">Inspected node</div>
                    <div className="text-lg font-extrabold text-slate-900 font-sans">
                      {selectedNode.id} — {selectedNode.location}
                    </div>
                  </div>
                  <span
                    className="text-xs font-mono font-bold px-2 py-0.5 rounded-lg border uppercase backdrop-blur-sm"
                    style={{
                      color: STATE_COLORS[selectedNode.state],
                      borderColor: `${STATE_COLORS[selectedNode.state]}55`,
                      background: `${STATE_COLORS[selectedNode.state]}15`,
                    }}
                  >
                    {STATE_LABELS[selectedNode.state]}
                  </span>
                </div>

                {/* 3D WebGL Digital Twin */}
                <div className="h-[250px] bg-gradient-to-b from-slate-100/70 to-slate-200/50 rounded-xl overflow-hidden border border-slate-200/80 relative mb-4">
                  <Canvas camera={{ position: [1.4, 1.6, 3.6], fov: 38 }} gl={{ alpha: true, antialias: true }}>
                    <OrbitControls enableZoom={false} enablePan={false} target={[0, 0, 0]}
                      minAzimuthAngle={-0.8} maxAzimuthAngle={0.8} minPolarAngle={Math.PI / 5} maxPolarAngle={Math.PI / 2.2} />
                    <DigitalTwin nodeState={selectedNode.state} overrideLevel={overrideLevel} />
                  </Canvas>
                  <div className="absolute top-2 left-2 px-2 py-0.5 rounded-md bg-white/90 backdrop-blur-md border border-slate-200/80 font-mono text-[9px] text-violet-700 shadow-sm font-bold">
                    State visual (sandbox)
                  </div>
                  <div className="absolute bottom-2 left-2 right-2 flex flex-wrap gap-x-2.5 gap-y-1 px-2 py-1 rounded-lg bg-white/80 backdrop-blur-md border border-slate-200/80 text-[10px] text-slate-600 pointer-events-none">
                    {Object.values(NODE_STATES).map((st) => (
                      <span key={st} className={`flex items-center gap-1 ${st === selectedNode.state ? 'font-bold text-slate-900' : ''}`}>
                        <span className="w-1.5 h-1.5 rounded-full" style={{ background: STATE_COLORS[st] }} />
                        {STATE_LABELS[st]}
                      </span>
                    ))}
                  </div>
                </div>

                {/* Diagnostic Overrides */}
                <div className="p-3.5 bg-slate-50/70 backdrop-blur-md rounded-xl border border-slate-200/80 space-y-3">
                  <div className="flex items-center justify-between text-xs font-bold text-slate-800">
                    <span className="flex items-center gap-1.5">
                      <Settings2 size={13} className="text-violet-700" />
                      Scenario controls
                    </span>
                    <span className="font-mono text-violet-700 font-bold" title="Size of the response ring in the 3D view while an action is dispatched">Response reach {overrideLevel}%</span>
                  </div>

                  <div>
                    <input
                      type="range"
                      min="0"
                      max="100"
                      value={overrideLevel}
                      onChange={(e) => setOverrideLevel(Number(e.target.value))}
                      className="w-full accent-violet-600"
                    />
                  </div>

                  <div className="grid grid-cols-2 gap-2 pt-1">
                    <button
                      onClick={triggerActive}
                      className="tech-btn tech-btn-primary text-xs justify-center py-2"
                    >
                      <Zap size={12} />
                      <span>Dispatch action</span>
                    </button>

                    <button
                      onClick={triggerPending}
                      className="tech-btn text-xs justify-center py-2 text-amber-800 border-amber-300 bg-amber-50/80 hover:bg-amber-100"
                    >
                      <span>Pending delay</span>
                    </button>

                    <button
                      onClick={triggerFault}
                      className="tech-btn tech-btn-danger text-xs justify-center py-2"
                    >
                      <AlertTriangle size={12} />
                      <span>Inject sensor fault</span>
                    </button>

                    <button
                      onClick={triggerNormal}
                      className="tech-btn text-xs justify-center py-2 text-emerald-800 border-emerald-300 bg-emerald-50/80 hover:bg-emerald-100"
                    >
                      <CheckCircle size={12} />
                      <span>Restore normal</span>
                    </button>
                  </div>
                </div>
              </div>

              <div className="text-[10.5px] text-slate-500 font-mono text-center pt-3 border-t border-slate-100">
                A confirmed sensor fault blocks all dispatches for that node until it recovers.
              </div>
            </div>
          </div>
        </div>
      </main>
    </div>
  );
}
