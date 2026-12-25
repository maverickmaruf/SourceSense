// Robustly build the API base URL.
// Render injects VITE_API_URL as just a hostname (e.g. "sourcesense-backend-xxxx.onrender.com"),
// without the https:// scheme. We detect this and fix it automatically.
function buildApiBase() {
  const raw = import.meta.env.VITE_API_URL;
  if (!raw) {
    // No env var - use relative URL in production (served from same origin) or localhost in dev
    return import.meta.env.MODE === 'development' ? 'http://localhost:8000' : '';
  }
  // If the value is already a full URL, use it as-is
  if (raw.startsWith('http://') || raw.startsWith('https://')) return raw;
  // Otherwise it's just a hostname injected by Render - prepend https://
  return `https://${raw}`;
}
export const API_BASE = buildApiBase();

export const api = {
  // Nodes
  getNodes: () => fetch(`${API_BASE}/api/v1/nodes`).then(r => r.json()),
  // Node changes need admin rights (X-Admin-Key, or localhost when the server has no key)
  createNode: (data) => fetch(`${API_BASE}/api/v1/nodes`, {
    method: 'POST', headers: adminHeaders({ 'Content-Type': 'application/json' }), body: JSON.stringify(data)
  }).then(jsonOrThrow),
  updateNode: (id, data) => fetch(`${API_BASE}/api/v1/nodes/${id}`, {
    method: 'PATCH', headers: adminHeaders({ 'Content-Type': 'application/json' }), body: JSON.stringify(data)
  }).then(jsonOrThrow),
  deleteNode: (id) => fetch(`${API_BASE}/api/v1/nodes/${id}`, { method: 'DELETE', headers: adminHeaders() })
    .then(r => { if (!r.ok) throw new Error(r.status === 401 || r.status === 403 ? 'Admin key needed' : `HTTP ${r.status}`); }),

  // Readings
  getReadings: (nodeId, limit = 100) => {
    const params = new URLSearchParams({ limit });
    if (nodeId) params.set('node_id', nodeId);
    return fetch(`${API_BASE}/api/v1/readings?${params}`).then(r => r.json());
  },

  // Events
  getEvents: (filters = {}) => {
    const params = new URLSearchParams(Object.fromEntries(
      Object.entries(filters).filter(([, v]) => v != null && v !== '')
    ));
    return fetch(`${API_BASE}/api/v1/events?${params}`).then(r => r.json());
  },

  // Export
  // Full stored record as CSV: every reading, every column, no row cap.
  // fromTs / toTs: Date objects (or ISO strings) for an exact date-and-time range.
  exportCSV: (nodeId, { from, to, fromTs, toTs } = {}) => {
    const params = new URLSearchParams();
    if (nodeId) params.set('node_id', nodeId);
    if (from) params.set('date_from', from);
    if (to) params.set('date_to', to);
    if (fromTs) params.set('from_ts', new Date(fromTs).toISOString());
    if (toTs) params.set('to_ts', new Date(toTs).toISOString());
    const a = document.createElement('a');
    a.href = `${API_BASE}/api/v1/export/csv${params.toString() ? `?${params}` : ''}`;
    a.download = '';
    document.body.appendChild(a);
    a.click();
    a.remove();
  },
  getExportSummary: (nodeId, { fromTs, toTs } = {}) => {
    const params = new URLSearchParams();
    if (nodeId) params.set('node_id', nodeId);
    if (fromTs) params.set('from_ts', new Date(fromTs).toISOString());
    if (toTs) params.set('to_ts', new Date(toTs).toISOString());
    return fetch(`${API_BASE}/api/v1/export/summary${params.toString() ? `?${params}` : ''}`).then((r) => r.json());
  },
  // Live / delayed / offline per node, from when the server last received a packet
  // (health: false skips the last-hour statistics, for fast polling).
  getNodeStatus: ({ health = true, timeoutMs = 20000 } = {}) =>
    fetch(`${API_BASE}/api/v1/nodes/status?health=${health}`, { signal: AbortSignal.timeout(timeoutMs) }).then(jsonOrThrow),

  // Message of the last action on this node, and how it was delivered
  getLatestAction: (nodeId) => fetch(`${API_BASE}/api/v1/external/latest/${nodeId}`).then(jsonOrThrow),

  // Forecast
  getForecast: (nodeId) => fetch(`${API_BASE}/api/v1/forecast/${nodeId}`).then(r => r.json()),

  // Source classifier: model card + labelled recording sessions
  getModelCard: (nodeId) => fetch(`${API_BASE}/api/v1/classifier/model-card${nodeId ? `?node_id=${nodeId}` : ''}`).then(jsonOrThrow),
  getLabelOptions: () => fetch(`${API_BASE}/api/v1/label-sessions/labels`).then(jsonOrThrow),
  getLabelSessions: (nodeId) => {
    const params = nodeId ? `?node_id=${nodeId}` : '';
    return fetch(`${API_BASE}/api/v1/label-sessions${params}`).then(jsonOrThrow);
  },
  startLabelSession: (data) => fetch(`${API_BASE}/api/v1/label-sessions`, {
    method: 'POST', headers: adminHeaders({ 'Content-Type': 'application/json' }), body: JSON.stringify(data)
  }).then(jsonOrThrow),
  stopLabelSession: (id) => fetch(`${API_BASE}/api/v1/label-sessions/${id}/stop`, {
    method: 'POST', headers: adminHeaders()
  }).then(jsonOrThrow),
  deleteLabelSession: (id) => fetch(`${API_BASE}/api/v1/label-sessions/${id}`, {
    method: 'DELETE', headers: adminHeaders()
  }).then(r => { if (!r.ok) throw new Error(`HTTP ${r.status}`); }),
  // Evidence: sensor accuracy against a reference station, and box-test runs
  compareReference: (data) => fetch(`${API_BASE}/api/v1/validation/reference-comparison`, {
    method: 'POST', headers: { 'Content-Type': 'application/json' }, body: JSON.stringify(data)
  }).then(jsonOrThrow),
  getImpactRuns: (nodeId) => {
    const params = nodeId ? `?node_id=${nodeId}` : '';
    return fetch(`${API_BASE}/api/v1/impact/runs${params}`).then(jsonOrThrow);
  },
  startImpactRun: (data) => fetch(`${API_BASE}/api/v1/impact/runs`, {
    method: 'POST', headers: adminHeaders({ 'Content-Type': 'application/json' }), body: JSON.stringify(data)
  }).then(jsonOrThrow),
  markImpactAction: (id) => fetch(`${API_BASE}/api/v1/impact/runs/${id}/action`, {
    method: 'POST', headers: adminHeaders()
  }).then(jsonOrThrow),
  stopImpactRun: (id) => fetch(`${API_BASE}/api/v1/impact/runs/${id}/stop`, {
    method: 'POST', headers: adminHeaders()
  }).then(jsonOrThrow),
  deleteImpactRun: (id) => fetch(`${API_BASE}/api/v1/impact/runs/${id}`, {
    method: 'DELETE', headers: adminHeaders()
  }).then(r => { if (!r.ok) throw new Error(r.status === 401 || r.status === 403 ? 'Admin key needed' : `HTTP ${r.status}`); }),
  // Settings page
  getDeviceAuth: () => fetch(`${API_BASE}/api/v1/settings/device-auth`).then(jsonOrThrow),
  setDeviceAuth: (enabled) => fetch(`${API_BASE}/api/v1/settings/device-auth`, {
    method: 'PUT', headers: adminHeaders({ 'Content-Type': 'application/json' }), body: JSON.stringify({ enabled }),
  }).then(jsonOrThrow),
  addDeviceKey: (nodeId, key) => fetch(`${API_BASE}/api/v1/settings/device-auth/keys`, {
    method: 'POST', headers: adminHeaders({ 'Content-Type': 'application/json' }),
    body: JSON.stringify(key ? { node_id: String(nodeId), key } : { node_id: String(nodeId) }),
  }).then(jsonOrThrow),
  deleteDeviceKey: (nodeId) => fetch(`${API_BASE}/api/v1/settings/device-auth/keys/${encodeURIComponent(nodeId)}`, {
    method: 'DELETE', headers: adminHeaders(),
  }).then(jsonOrThrow),
  getWebhooks: () => fetch(`${API_BASE}/api/v1/settings/webhooks`).then(jsonOrThrow),
  setWebhook: (label, body) => fetch(`${API_BASE}/api/v1/settings/webhooks/${encodeURIComponent(label)}`, {
    method: 'PUT', headers: adminHeaders({ 'Content-Type': 'application/json' }), body: JSON.stringify(body),
  }).then(jsonOrThrow),
  testWebhook: (label) => fetch(`${API_BASE}/api/v1/settings/webhooks/${encodeURIComponent(label)}/test`, {
    method: 'POST', headers: adminHeaders(),
  }).then(jsonOrThrow),
  getPlaybook: () => fetch(`${API_BASE}/api/v1/settings/playbook`).then(jsonOrThrow),
  previewPlaybook: (q) => fetch(`${API_BASE}/api/v1/settings/playbook/preview?${new URLSearchParams(q)}`).then(jsonOrThrow),
  datasetCsvUrl: (nodeId) => `${API_BASE}/api/v1/classifier/dataset.csv${nodeId ? `?node_id=${nodeId}` : ''}`,
};

// Admin key for write actions (node changes, label sessions). Not needed on localhost when
// the server has no ADMIN_API_KEY set. Stored only in this browser.
const ADMIN_KEY_STORAGE = 'sourcesense_admin_key';
export const getAdminKey = () => localStorage.getItem(ADMIN_KEY_STORAGE) || '';
export const setAdminKey = (k) => (k ? localStorage.setItem(ADMIN_KEY_STORAGE, k) : localStorage.removeItem(ADMIN_KEY_STORAGE));

function adminHeaders(extra = {}) {
  const key = getAdminKey();
  return key ? { ...extra, 'X-Admin-Key': key } : extra;
}

async function jsonOrThrow(r) {
  const body = await r.json().catch(() => null);
  if (!r.ok) {
    const detail = body?.detail;
    const msg = typeof detail === 'string' ? detail
      : Array.isArray(detail) ? detail.map(d => d.msg).join('; ')
      : detail?.message || `HTTP ${r.status}`;
    const err = new Error(msg);
    err.status = r.status;
    throw err;
  }
  return body;
}

export const WS_BASE = (() => {
  const raw = import.meta.env.VITE_WS_URL;
  if (!raw) {
    if (import.meta.env.MODE === 'development') return 'ws://localhost:8000';
    return (window.location.protocol === 'https:' ? 'wss://' : 'ws://') + window.location.host;
  }
  // If it's already a ws/wss URL, use as-is
  if (raw.startsWith('ws://') || raw.startsWith('wss://')) return raw;
  // Render injects a bare hostname - convert to wss://
  return `wss://${raw}`;
})();
