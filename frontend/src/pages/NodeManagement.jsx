import { useState, useEffect } from 'react';
import { Plus, Edit2, Trash2, MapPin, Settings, Save, X, HeartPulse, SlidersHorizontal } from 'lucide-react';
import AppNavbar from '../components/AppNavbar';
import PageHeader from '../components/ui/PageHeader';
import { api } from '../utils/api';
import { isPhysicalNode } from '../utils/nodeKind';
import DeviceHealthMonitor from '../components/DeviceHealthMonitor';
import NodeStatusPill from '../components/NodeStatusPill';
import { useNodeStatus } from '../utils/useNodeStatus';

function NodeForm({ initial, onSave, onCancel }) {
  const [form, setForm] = useState(
    initial || {
      name: '',
      location_lat: 19.1197,
      location_lon: 72.9081,
      description: '',
      site_manager_name: '',
      site_manager_email: '',
      site_manager_phone: '',
      pm10_threshold: 50,
      relay_delay_min: 5,
      calib_a: 0.33,
      calib_b: 0.17,
      control_mode: 'AUTONOMOUS',
    }
  );

  const set = (k, v) => setForm((f) => ({ ...f, [k]: v }));

  return (
    <div className="tech-card p-5 bg-white/90 backdrop-blur-xl border border-slate-200/90 rounded-2xl shadow-lg mb-4">
      <div className="flex items-center justify-between pb-3 mb-4 border-b border-slate-100">
        <span className="text-sm font-extrabold text-slate-900 uppercase tracking-wide flex items-center gap-2">
          <Settings size={16} className="text-violet-700" />
          {initial ? `Edit Node Configuration: ${initial.name}` : 'Provision New Hardware Sensor Node'}
        </span>
        <button onClick={onCancel} className="text-slate-400 hover:text-slate-700 transition-colors">
          <X size={16} />
        </button>
      </div>

      <div className="grid grid-cols-1 md:grid-cols-2 gap-4">
        <div>
          <label className="text-[11px] font-mono font-medium text-slate-600">Node identifier *</label>
          <input
            className="tech-input w-full mt-1 font-mono"
            value={form.name}
            onChange={(e) => set('name', e.target.value)}
            placeholder="e.g. Saki Naka junction"
          />
        </div>

        <div>
          <label className="text-[11px] font-mono font-medium text-slate-600">Site description</label>
          <input
            className="tech-input w-full mt-1"
            value={form.description || ''}
            onChange={(e) => set('description', e.target.value)}
            placeholder="e.g. Heavy Industrial Emission Zone"
          />
        </div>

        <div>
          <label className="text-[11px] font-mono font-medium text-slate-600">Latitude (WGS84)</label>
          <input
            className="tech-input w-full mt-1 font-mono"
            type="number"
            step="0.0001"
            value={form.location_lat}
            onChange={(e) => set('location_lat', parseFloat(e.target.value))}
          />
        </div>

        <div>
          <label className="text-[11px] font-mono font-medium text-slate-600">Longitude (WGS84)</label>
          <input
            className="tech-input w-full mt-1 font-mono"
            type="number"
            step="0.0001"
            value={form.location_lon}
            onChange={(e) => set('location_lon', parseFloat(e.target.value))}
          />
        </div>

        <div>
          <label className="text-[11px] font-mono font-medium text-slate-600">PM10 Alarm Threshold (µg/m³)</label>
          <input
            className="tech-input w-full mt-1 font-mono"
            type="number"
            value={form.pm10_threshold}
            onChange={(e) => set('pm10_threshold', parseFloat(e.target.value))}
          />
        </div>

        <div>
          <label className="text-[11px] font-mono font-medium text-slate-600">Relay Persistence Delay (minutes)</label>
          <input
            className="tech-input w-full mt-1 font-mono"
            type="number"
            min="0"
            value={form.relay_delay_min}
            onChange={(e) => set('relay_delay_min', parseInt(e.target.value))}
          />
        </div>

        <div>
          <label className="text-[11px] font-mono font-medium text-slate-600">Site manager name</label>
          <input
            className="tech-input w-full mt-1"
            value={form.site_manager_name || ''}
            onChange={(e) => set('site_manager_name', e.target.value)}
          />
        </div>

        <div>
          <label className="text-[11px] font-mono font-medium text-slate-600">Site manager contact email</label>
          <input
            className="tech-input w-full mt-1 font-mono"
            type="email"
            value={form.site_manager_email || ''}
            onChange={(e) => set('site_manager_email', e.target.value)}
          />
        </div>

        <div className="grid grid-cols-2 gap-2">
          <div>
            <label className="text-[11px] font-mono font-medium text-slate-600">Hygroscopicity κ (calib a)</label>
            <input
              className="tech-input w-full mt-1 font-mono"
              type="number"
              step="0.01"
              value={form.calib_a}
              onChange={(e) => set('calib_a', parseFloat(e.target.value))}
            />
          </div>
          <div>
            <label className="text-[11px] font-mono font-medium text-slate-600">calib b (unused)</label>
            <input
              className="tech-input w-full mt-1 font-mono"
              type="number"
              step="0.01"
              value={form.calib_b}
              onChange={(e) => set('calib_b', parseFloat(e.target.value))}
            />
          </div>
        </div>

        <div>
          <label className="text-[11px] font-mono font-medium text-slate-600">Control mode</label>
          <select
            className="tech-select w-full mt-1 font-mono"
            value={form.control_mode || 'AUTONOMOUS'}
            onChange={(e) => set('control_mode', e.target.value)}
          >
            <option value="AUTONOMOUS">Autonomous: cloud playbook decides</option>
            <option value="SIMULATION">Simulation: demo data</option>
            <option value="MANUAL">Manual: operator approves actions</option>
          </select>
        </div>
      </div>

      <div className="flex gap-3 mt-5 pt-3 border-t border-slate-100">
        <button className="tech-btn tech-btn-primary" onClick={() => onSave(form)}>
          <Save size={13} /> Save Node Configuration
        </button>
        <button className="tech-btn" onClick={onCancel}>
          <X size={13} /> Cancel
        </button>
      </div>
    </div>
  );
}

export default function NodeManagement() {
  const [nodes, setNodes] = useState([]);
  const [showForm, setShowForm] = useState(false);
  const [editNode, setEditNode] = useState(null);
  const [loading, setLoading] = useState(true);
  const [error, setError] = useState('');
  const [view, setView] = useState('health');
  const { byId: statusById, ageNow } = useNodeStatus();

  const load = () => {
    setLoading(true);
    api.getNodes(false)
      .then((d) => setNodes(Array.isArray(d) ? d : []))
      .finally(() => setLoading(false));
  };

  useEffect(() => {
    load();
  }, []);

  const physicalCount = nodes.filter((n) => isPhysicalNode(n)).length;
  // Real hardware first, then simulated nodes by name
  const sortedNodes = [...nodes].sort((a, b) => (isPhysicalNode(b) - isPhysicalNode(a)) || (a.name || '').localeCompare(b.name || ''));

  const handleSave = async (form) => {
    try {
      if (editNode) {
        await api.updateNode(editNode.id, form);
      } else {
        await api.createNode(form);
      }
      setShowForm(false);
      setEditNode(null);
      load();
    } catch (e) {
      setError(`Could not save the node: ${e.message}. Changing nodes needs the admin key (set it in the labelled-session panel on the dashboard) unless you are on localhost.`);
    }
  };

  const handleDelete = async (id) => {
    if (!confirm('Deactivate this node from telemetry network?')) return;
    try {
      await api.deleteNode(id);
      setError('');
      load();
    } catch (e) {
      setError(`Could not remove the node: ${e.message}.`);
    }
  };

  return (
    <div className="min-h-screen bg-transparent text-slate-900 flex flex-col font-sans selection:bg-violet-100 selection:text-violet-900">
      <AppNavbar nodes={nodes} />

      <main className="flex-1 max-w-[1780px] w-full mx-auto px-4 py-4 space-y-4">
        {/* Header Ribbon */}
        <PageHeader
          eyebrow="Nodes"
          title="Sensor nodes, health and calibration"
          description="Which nodes are live, how complete their data is, and each node's thresholds and humidity-correction coefficients. Simulated nodes come from the built-in Powai city simulator."
          badges={(
            <>
              <span className="tech-badge tech-badge-clean">{physicalCount} physical</span>
              <span className="tech-badge tech-badge-muted">{nodes.length - physicalCount} simulated</span>
            </>
          )}
          actions={(
            <button className="tech-btn tech-btn-primary" onClick={() => { setView('config'); setShowForm(true); setEditNode(null); }}>
              <Plus size={14} /> Add node
            </button>
          )}
        />

        {error && (
          <div className="p-3 bg-rose-50/90 backdrop-blur-md border border-rose-200 text-rose-700 text-xs rounded-xl shadow-sm">
            {error}
          </div>
        )}

        <div className="flex items-center gap-1 bg-white/70 p-1 rounded-xl border border-slate-200/80 w-fit">
          {[['health', 'Node health', HeartPulse], ['config', 'Configuration', SlidersHorizontal]].map(([id, label, Icon]) => (
            <button key={id} onClick={() => setView(id)}
              className={`flex items-center gap-1.5 px-3.5 py-1.5 rounded-lg text-[12.5px] font-semibold transition-all ${view === id ? 'bg-white text-violet-700 shadow-sm border border-slate-200/80' : 'text-slate-500 hover:text-slate-900'}`}>
              <Icon size={13} /> {label}
            </button>
          ))}
        </div>

        {view === 'health' && (
          <div className="tech-card p-4">
            <div className="flex items-center justify-between gap-2 flex-wrap mb-3">
              <div>
                <div className="text-[14px] font-semibold text-slate-900">Node health</div>
                <div className="text-[12px] text-slate-500">From packets the server received in the last hour. Live means a packet arrived within the node's upload interval.</div>
              </div>
            </div>
            <DeviceHealthMonitor nodes={nodes.filter((n) => n.is_active !== false)} statusById={statusById} ageNow={ageNow} maxHeight={1400} />
          </div>
        )}

        {view === 'config' && showForm && !editNode && (
          <NodeForm onSave={handleSave} onCancel={() => setShowForm(false)} />
        )}

        {/* Nodes Grid */}
        {view !== 'config' ? null : loading ? (
          <div className="p-12 text-center text-slate-400 font-mono text-xs">
            Loading hardware node configurations...
          </div>
        ) : (
          <div className="grid grid-cols-1 md:grid-cols-2 lg:grid-cols-3 gap-4">
            {sortedNodes.map((node) => (
              <div key={node.id}>
                {editNode?.id === node.id ? (
                  <NodeForm
                    initial={editNode}
                    onSave={handleSave}
                    onCancel={() => setEditNode(null)}
                  />
                ) : (
                  <div className="tech-card p-4 flex flex-col justify-between h-full bg-white/80 backdrop-blur-xl border border-slate-200/80 rounded-2xl shadow-[0_8px_30px_rgb(0,0,0,0.03)] hover:border-slate-300 transition-all">
                    <div>
                      <div className="flex items-start justify-between mb-2">
                        <div>
                          <div className="flex items-center gap-2">
                            <span className={`w-2.5 h-2.5 rounded-full shadow-sm ${isPhysicalNode(node) ? 'bg-emerald-500' : 'bg-amber-400'}`} />
                            <span className="font-bold text-sm text-slate-900">{node.name}</span>
                            <span className={`text-[9px] font-bold uppercase px-1.5 py-0.5 rounded border ${isPhysicalNode(node) ? 'bg-emerald-50 text-emerald-700 border-emerald-200' : 'bg-amber-50 text-amber-700 border-amber-200'}`}>
                              {isPhysicalNode(node) ? 'Physical' : 'Simulated'}
                            </span>
                          </div>
                          <div className="font-mono text-[11px] text-slate-500 mt-0.5">
                            ID: #{node.id} | ZONE: {node.zone || 'Metropolitan'}
                          </div>
                        </div>

                        <NodeStatusPill status={statusById[node.id]} age={ageNow(node.id)} compact />
                        <span className="hidden text-[10px] font-mono font-bold px-2 py-0.5 rounded-md bg-slate-100/80 border border-slate-200 text-violet-700">
                          {(node.control_mode || 'AUTONOMOUS').charAt(0) + (node.control_mode || 'AUTONOMOUS').slice(1).toLowerCase()}
                        </span>
                      </div>

                      <div className="flex items-center gap-1.5 text-xs text-slate-500 mb-3">
                        <MapPin size={12} className="text-violet-600 shrink-0" />
                        <span>{node.location_lat?.toFixed(4)}, {node.location_lon?.toFixed(4)}</span>
                        {node.description && <span className="truncate max-w-[180px]">({node.description})</span>}
                      </div>

                      <div className="grid grid-cols-2 gap-2 p-2.5 rounded-xl bg-slate-50/70 backdrop-blur-md border border-slate-200/80 font-mono text-[11px] mb-3">
                        <div>
                          <span className="text-slate-500">PM10 limit:</span>
                          <span className="text-amber-700 font-bold ml-1.5">{node.pm10_threshold} µg</span>
                        </div>
                        <div>
                          <span className="text-slate-500">Delay:</span>
                          <span className="text-slate-700 ml-1.5">{node.relay_delay_min} min</span>
                        </div>
                        <div>
                          <span className="text-slate-500">κ (RH):</span>
                          <span className="text-slate-700 ml-1.5">{node.calib_a}</span>
                        </div>
                        <div>
                          <span className="text-slate-500">Coeff. b:</span>
                          <span className="text-slate-700 ml-1.5">{node.calib_b}</span>
                        </div>
                      </div>

                      {node.site_manager_name && (
                        <div className="text-[11px] text-slate-500 truncate mb-3">
                          <span className="text-slate-400">Manager:</span> {node.site_manager_name} ({node.site_manager_email || 'No email'})
                        </div>
                      )}
                    </div>

                    <div className="flex items-center justify-end gap-2 pt-3 border-t border-slate-100">
                      <button
                        className="tech-btn text-xs"
                        onClick={() => {
                          setEditNode(node);
                          setShowForm(false);
                        }}
                      >
                        <Edit2 size={12} /> Edit
                      </button>
                      <button
                        className="tech-btn tech-btn-danger text-xs"
                        onClick={() => handleDelete(node.id)}
                      >
                        <Trash2 size={12} /> Remove
                      </button>
                    </div>
                  </div>
                )}
              </div>
            ))}
          </div>
        )}
      </main>
    </div>
  );
}
