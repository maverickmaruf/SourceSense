import { useCallback, useEffect, useState } from 'react';
import { Copy, KeyRound, Plus, Send, ShieldCheck, ShieldOff, Trash2, Webhook } from 'lucide-react';
import AppNavbar from '../components/AppNavbar';
import PageHeader from '../components/ui/PageHeader';
import AdminKeyControl from '../components/AdminKeyControl';
import { api } from '../utils/api';

// ── Small controls ────────────────────────────────────────────────────────────
function Switch({ checked, onChange, disabled }) {
  return (
    <button
      type="button"
      role="switch"
      aria-checked={checked}
      disabled={disabled}
      onClick={() => onChange(!checked)}
      className={`relative inline-flex h-7 w-12 shrink-0 items-center rounded-full border transition-colors duration-300 disabled:opacity-50 ${
        checked ? 'bg-violet-600 border-violet-600' : 'bg-slate-200 border-slate-300'
      }`}
    >
      <span className={`inline-block h-5 w-5 rounded-full bg-white shadow transition-transform duration-300 ${checked ? 'translate-x-6' : 'translate-x-1'}`} />
    </button>
  );
}


// ── Device upload protection ──────────────────────────────────────────────────
function DeviceProtectionCard() {
  const [state, setState] = useState(null);
  const [busy, setBusy] = useState(false);
  const [error, setError] = useState('');
  const [nodeId, setNodeId] = useState('30');
  const [newKey, setNewKey] = useState(null);
  const [copied, setCopied] = useState(false);

  const load = useCallback(() => api.getDeviceAuth().then(setState).catch((e) => setError(e.message)), []);
  useEffect(() => { load(); }, [load]);

  const run = async (fn) => {
    setBusy(true); setError('');
    try { await fn(); } catch (e) { setError(e.status === 401 || e.status === 403 ? 'Admin key needed. Set it above, then try again.' : e.message); }
    finally { setBusy(false); }
  };

  const toggle = (on) => run(async () => setState(await api.setDeviceAuth(on)));
  const addKey = () => run(async () => {
    const r = await api.addDeviceKey(nodeId.trim());
    setNewKey(r); setCopied(false); setState(r.device_auth);
  });
  const removeKey = (id) => run(async () => setState(await api.deleteDeviceKey(id)));

  const on = !!state?.enabled;
  return (
    <section className="tech-card p-5 flex flex-col gap-4">
      <div className="flex items-start justify-between gap-4">
        <div className="flex items-start gap-3">
          <span className={`w-10 h-10 rounded-2xl flex items-center justify-center border shrink-0 ${on ? 'bg-violet-50 text-violet-600 border-violet-100' : 'bg-amber-50 text-amber-600 border-amber-100'}`}>
            {on ? <ShieldCheck size={19} /> : <ShieldOff size={19} />}
          </span>
          <div>
            <h2 className="text-[16px] font-semibold text-slate-900 m-0">Device key protection</h2>
            <p className="text-[13px] text-slate-500 m-0 mt-1 max-w-xl leading-relaxed">
              {state == null ? 'Loading…' : on
                ? 'On. A device must send its key (X-Device-Key) or its readings are refused. The built-in simulator is always allowed.'
                : 'Off. Any device can send readings without a key. Use this for older firmware that has no key.'}
            </p>
          </div>
        </div>
        <Switch checked={on} disabled={busy || state == null} onChange={toggle} />
      </div>

      {error && <div className="text-[12.5px] text-rose-700 bg-rose-50/80 border border-rose-200 rounded-xl px-3 py-2">{error}</div>}

      <div className="rounded-2xl bg-white/55 border border-white/90 p-4 flex flex-col gap-3">
        <div className="flex items-center justify-between flex-wrap gap-2">
          <div className="text-[13px] font-semibold text-slate-800 flex items-center gap-2"><KeyRound size={14} /> Device keys</div>
          <div className="flex items-center gap-2">
            <input value={nodeId} onChange={(e) => setNodeId(e.target.value)} className="tech-input text-xs w-[90px]" placeholder="Node id" aria-label="Node id" />
            <button className="tech-btn" disabled={busy || !nodeId.trim()} onClick={addKey}><Plus size={13} /> New key</button>
          </div>
        </div>

        {newKey && (
          <div className="rounded-xl bg-violet-50/80 border border-violet-200 p-3 text-[12.5px] text-violet-900 flex flex-col gap-2">
            <div>Key for node {newKey.node_id}. It is shown only once: put it in <code>DEVICE_KEY</code> in the device's <code>secrets.h</code>, then flash.</div>
            <div className="flex items-center gap-2">
              <code className="flex-1 min-w-0 truncate bg-white/80 rounded-lg px-2 py-1.5 border border-violet-100">{newKey.key}</code>
              <button className="tech-btn" onClick={() => { navigator.clipboard?.writeText(newKey.key); setCopied(true); }}>
                <Copy size={13} /> {copied ? 'Copied' : 'Copy'}
              </button>
            </div>
          </div>
        )}

        {state && state.stored_keys.length === 0 && state.env_key_nodes.length === 0 && (
          <div className="text-[12.5px] text-slate-500">No keys yet. Add one before switching protection on.</div>
        )}
        <ul className="m-0 p-0 list-none flex flex-col gap-1.5">
          {state?.stored_keys.map((k) => (
            <li key={k.node_id} className="flex items-center justify-between rounded-xl bg-white/70 border border-white px-3 py-2 text-[13px]">
              <span className="text-slate-800">{k.node_id === '*' ? 'Every node' : `Node ${k.node_id}`}</span>
              <span className="flex items-center gap-3">
                <code className="text-slate-500">{k.hint}</code>
                <button className="text-slate-400 hover:text-rose-600" title="Delete key" disabled={busy} onClick={() => removeKey(k.node_id)}><Trash2 size={14} /></button>
              </span>
            </li>
          ))}
          {state?.env_key_nodes.map((n) => (
            <li key={`env-${n}`} className="flex items-center justify-between rounded-xl bg-white/40 border border-white px-3 py-2 text-[13px]">
              <span className="text-slate-800">{n === '*' ? 'Every node' : `Node ${n}`}</span>
              <span className="text-[12px] text-slate-500">Set on the server (DEVICE_KEYS)</span>
            </li>
          ))}
        </ul>
      </div>
    </section>
  );
}


// ── Where each class's warning is sent ───────────────────────────────────────
function WebhookRow({ row, onSaved }) {
  const [url, setUrl] = useState('');
  const [busy, setBusy] = useState(false);
  const [msg, setMsg] = useState(null); // {ok, text}

  const run = async (fn) => {
    setBusy(true); setMsg(null);
    try { await fn(); } catch (e) {
      setMsg({ ok: false, text: e.status === 401 || e.status === 403 ? 'Admin key needed. Set it above, then try again.' : e.message });
    } finally { setBusy(false); }
  };
  const save = (enabled, newUrl) => run(async () => {
    const body = { enabled };
    if (newUrl !== undefined) body.url = newUrl;
    onSaved(await api.setWebhook(row.label, body));
    if (newUrl !== undefined) setUrl('');
    setMsg({ ok: true, text: newUrl === '' ? 'Removed.' : 'Saved.' });
  });
  const test = () => run(async () => {
    const r = await api.testWebhook(row.label);
    setMsg(r.ok ? { ok: true, text: `Test sent: the endpoint answered ${r.status_code}.` }
      : { ok: false, text: `Test failed: ${r.status_code ? `the endpoint answered ${r.status_code}` : r.error || 'no answer'}.` });
  });

  const last = row.last_delivery;
  return (
    <div className="rounded-2xl bg-white/60 border border-white/90 p-3.5 flex flex-col gap-2.5">
      <div className="flex items-center justify-between gap-3 flex-wrap">
        <div className="min-w-0">
          <div className="text-[13.5px] font-semibold text-slate-900">{row.name}</div>
          <div className="text-[12px] text-slate-500">{row.title} · sent when this action is dispatched or stood down</div>
        </div>
        <div className="flex items-center gap-2">
          <span className={`text-[11.5px] font-semibold ${row.enabled ? 'text-violet-700' : 'text-slate-400'}`}>{row.enabled ? 'On' : 'Off'}</span>
          <Switch checked={row.enabled} disabled={busy || !row.has_url} onChange={(v) => save(v)} />
        </div>
      </div>
      <div className="flex items-center gap-2 flex-wrap">
        <input
          className="tech-input text-[12.5px] flex-1 min-w-[240px]"
          placeholder={row.has_url ? `Saved: ${row.url_masked} (type a new URL to replace)` : 'https://your-agency.example/api/air-alerts'}
          value={url}
          onChange={(e) => setUrl(e.target.value)}
          aria-label={`Webhook URL for ${row.name}`}
        />
        <button className="tech-btn" disabled={busy || !url.trim()} onClick={() => save(true, url.trim())}>Save and turn on</button>
        <button className="tech-btn" disabled={busy || !row.has_url} onClick={test} title="Send one sample warning marked as a test">
          <Send size={13} /> Test
        </button>
        {row.has_url && (
          <button className="tech-btn !px-2.5" disabled={busy} onClick={() => save(false, '')} title="Remove the URL">
            <Trash2 size={13} />
          </button>
        )}
      </div>
      {(msg || last) && (
        <div className={`text-[12px] ${msg ? (msg.ok ? 'text-emerald-700' : 'text-rose-700') : last?.ok ? 'text-slate-500' : 'text-amber-700'}`}>
          {msg ? msg.text : `Last delivery ${new Date(last.at).toLocaleString([], { dateStyle: 'medium', timeStyle: 'short' })}: ${last.event?.replace(/_/g, ' ')}, ${last.status_code ? `answer ${last.status_code}` : last.error || 'no answer'}.`}
        </div>
      )}
    </div>
  );
}

function WebhooksCard() {
  const [state, setState] = useState(null);
  const [error, setError] = useState('');
  useEffect(() => { api.getWebhooks().then(setState).catch((e) => setError(e.message)); }, []);

  return (
    <section className="tech-card p-5 flex flex-col gap-4">
      <div className="flex items-start gap-3">
        <span className="w-10 h-10 rounded-2xl flex items-center justify-center border shrink-0 bg-violet-50 text-violet-600 border-violet-100">
          <Webhook size={19} />
        </span>
        <div>
          <h2 className="text-[16px] font-semibold text-slate-900 m-0">Warnings to other systems</h2>
          <p className="text-[13px] text-slate-500 m-0 mt-1 max-w-3xl leading-relaxed">
            For each pollution source, the API that should get the warning when the cloud acts: a city agency's endpoint, a Slack or Teams
            incoming webhook, or an automation flow. It receives JSON with the node and its location, the source and confidence, AQI,
            the sensor readings, the 30-minute outlook and the action steps. Sent in the background, {state?.timeout_s ?? 6} s timeout.
          </p>
        </div>
      </div>
      {error && <div className="text-[12.5px] text-rose-700 bg-rose-50/80 border border-rose-200 rounded-xl px-3 py-2">{error}</div>}
      <div className="grid grid-cols-1 xl:grid-cols-2 gap-3">
        {(state?.classes || []).map((row) => (
          <WebhookRow key={row.label} row={row} onSaved={setState} />
        ))}
      </div>
    </section>
  );
}

export default function Settings() {
  const [nodes, setNodes] = useState([]);
  const [, setTick] = useState(0);
  useEffect(() => { api.getNodes().then((n) => setNodes(Array.isArray(n) ? n : [])).catch(() => {}); }, []);

  return (
    <div className="min-h-screen bg-transparent text-slate-900 flex flex-col font-sans">
      <AppNavbar nodes={nodes} />
      <main className="flex-1 max-w-[1780px] w-full mx-auto px-4 py-4 space-y-4">
        <PageHeader
          eyebrow="Settings"
          title="Uploads and warnings"
          description="Who may send readings, and where each warning is sent. Changes need the admin key (not needed on localhost)."
          actions={<AdminKeyControl onSaved={() => setTick((t) => t + 1)} />}
        />
        <DeviceProtectionCard />
        <WebhooksCard />
      </main>
    </div>
  );
}
