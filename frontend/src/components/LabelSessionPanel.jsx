import { useCallback, useEffect, useMemo, useState } from 'react';
import { CircleDot, Download, KeyRound, Square, Tag, Trash2 } from 'lucide-react';
import OfflineGuard from './OfflineGuard';
import { api, getAdminKey, setAdminKey } from '../utils/api';

const LABEL_TEXT = {
  clean: 'Clean air',
  construction_dust: 'Construction dust',
  vehicle_combustion: 'Vehicle exhaust',
  waste_burning: 'Waste burning (leaves/paper, no plastic)',
  cooking_smoke: 'Cooking smoke',
  humid_haze: 'Humid haze (natural fog only)',
  regional_haze: 'Regional haze (city smog, no local source)',
  industrial_emissions: 'Industrial emissions',
};

const fmtDuration = (s) => {
  const m = Math.floor(s / 60);
  const sec = Math.round(s % 60);
  return `${m}m ${String(sec).padStart(2, '0')}s`;
};

/**
 * Record ground-truth sessions for the source classifier.
 * Every reading the node sends while a session is open is linked to its label
 * on the server; the readings themselves are never edited.
 */
export default function LabelSessionPanel({ nodeId, offline = false }) {
  const [labels, setLabels] = useState([]);
  const [sessions, setSessions] = useState([]);
  const [form, setForm] = useState({ label: 'clean', location: '', distance_m: '', operator: '', notes: '' });
  const [error, setError] = useState(null);
  const [busy, setBusy] = useState(false);
  const [keyInput, setKeyInput] = useState(getAdminKey());
  const [showKey, setShowKey] = useState(false);

  const refresh = useCallback(async () => {
    try {
      setSessions(await api.getLabelSessions(nodeId));
    } catch (e) {
      setError(e.message);
    }
  }, [nodeId]);

  useEffect(() => {
    api.getLabelOptions().then(r => setLabels(r.labels)).catch(e => setError(e.message));
  }, []);

  useEffect(() => {
    refresh();
    const t = setInterval(refresh, 5000);
    return () => clearInterval(t);
  }, [refresh]);

  const active = useMemo(() => sessions.find(s => s.is_active), [sessions]);
  const finished = useMemo(() => sessions.filter(s => !s.is_active), [sessions]);
  const perClass = useMemo(() => {
    const out = {};
    finished.forEach(s => { out[s.label] = (out[s.label] || 0) + 1; });
    return out;
  }, [finished]);

  const run = async (fn) => {
    setBusy(true);
    setError(null);
    try {
      await fn();
      await refresh();
    } catch (e) {
      setError(e.status === 401 || e.status === 403 ? `${e.message} Set the admin key below.` : e.message);
      if (e.status === 401 || e.status === 403) setShowKey(true);
    } finally {
      setBusy(false);
    }
  };

  const start = () => run(() => api.startLabelSession({
    node_id: nodeId,
    label: form.label,
    location: form.location || null,
    distance_m: form.distance_m === '' ? null : Number(form.distance_m),
    operator: form.operator || null,
    notes: form.notes || null,
  }));

  const input = 'w-full rounded-lg border border-slate-200 bg-white/80 px-2.5 py-1.5 text-xs text-slate-800';

  return (
    // An open recording can still be stopped while the node is offline
    <OfflineGuard offline={offline && !active}>
    <div className="glass-card p-4 space-y-3">
      <div className="flex items-center justify-between flex-wrap gap-2">
        <div className="flex items-center gap-2">
          <Tag size={16} className="text-indigo-600" />
          <h3 className="text-sm font-bold text-slate-800">Record labelled session</h3>
          <span className="text-[10px] font-mono text-slate-500">ground truth for the source classifier</span>
        </div>
        <a href={api.datasetCsvUrl(nodeId)} className="tech-btn text-xs" target="_blank" rel="noreferrer">
          <Download size={12} /> <span>Dataset CSV</span>
        </a>
      </div>

      {active ? (
        <div className="flex items-center justify-between gap-3 rounded-xl border border-rose-200 bg-rose-50/70 p-3">
          <div className="flex items-center gap-2 text-xs text-rose-800">
            <CircleDot size={14} className="animate-pulse" />
            <span className="font-bold">Recording “{LABEL_TEXT[active.label] || active.label}”</span>
            <span className="font-mono">{fmtDuration(active.duration_s)} · {active.reading_count} readings</span>
          </div>
          <button disabled={busy} onClick={() => run(() => api.stopLabelSession(active.id))}
            className="tech-btn tech-btn-danger text-xs">
            <Square size={12} /> <span>Stop</span>
          </button>
        </div>
      ) : (
        <div className="grid grid-cols-2 md:grid-cols-5 gap-2 items-end">
          <label className="text-[10px] text-slate-500 md:col-span-1">Source
            <select className={input} value={form.label} onChange={e => setForm({ ...form, label: e.target.value })}>
              {labels.map(l => <option key={l} value={l}>{LABEL_TEXT[l] || l}</option>)}
            </select>
          </label>
          <label className="text-[10px] text-slate-500">Location
            <input className={input} value={form.location} placeholder="e.g. Mohakhali signal kerb"
              onChange={e => setForm({ ...form, location: e.target.value })} />
          </label>
          <label className="text-[10px] text-slate-500">Distance to source (m)
            <input className={input} type="number" min="0" step="0.5" value={form.distance_m}
              onChange={e => setForm({ ...form, distance_m: e.target.value })} />
          </label>
          <label className="text-[10px] text-slate-500">Operator
            <input className={input} value={form.operator} onChange={e => setForm({ ...form, operator: e.target.value })} />
          </label>
          <button disabled={busy || !labels.length} onClick={start} className="tech-btn text-xs justify-center py-2">
            <CircleDot size={12} /> <span>Start recording</span>
          </button>
          <label className="text-[10px] text-slate-500 col-span-2 md:col-span-5">Notes
            <input className={input} value={form.notes} placeholder="wind, setup, anything unusual"
              onChange={e => setForm({ ...form, notes: e.target.value })} />
          </label>
        </div>
      )}

      <p className="text-[10.5px] text-slate-500">
        Let the node settle for 3 minutes before starting, record 10–15 minutes per session, and spread sessions for a class
        over several days and places. The first and last minute of each session are ignored in training.
      </p>

      {error && <div className="text-xs text-rose-700 bg-rose-50 border border-rose-200 rounded-lg px-3 py-2">{error}</div>}

      <div className="flex flex-wrap gap-1.5">
        {labels.map(l => (
          <span key={l} className={`text-[10px] font-mono px-2 py-0.5 rounded-full border ${
            (perClass[l] || 0) >= 8 ? 'border-emerald-300 bg-emerald-50 text-emerald-800' : 'border-slate-200 bg-slate-50 text-slate-600'}`}>
            {l}: {perClass[l] || 0}/8 sessions
          </span>
        ))}
      </div>

      {finished.length > 0 && (
        <div className="max-h-48 overflow-auto rounded-lg border border-slate-200">
          <table className="w-full text-[11px]">
            <thead className="bg-slate-50 text-slate-500 sticky top-0">
              <tr><th className="text-left px-2 py-1">Started (UTC)</th><th className="text-left px-2">Label</th>
                <th className="text-left px-2">Location</th><th className="text-right px-2">Duration</th>
                <th className="text-right px-2">Readings</th><th /></tr>
            </thead>
            <tbody>
              {finished.map(s => (
                <tr key={s.id} className="border-t border-slate-100">
                  <td className="px-2 py-1 font-mono">{s.started_at.replace('T', ' ').slice(0, 16)}</td>
                  <td className="px-2">{s.label}</td>
                  <td className="px-2 text-slate-500">{s.location || '—'}</td>
                  <td className="px-2 text-right font-mono">{fmtDuration(s.duration_s)}</td>
                  <td className="px-2 text-right font-mono">{s.reading_count}</td>
                  <td className="px-2 text-right">
                    <button title="Discard session (readings are kept, label removed)" disabled={busy}
                      onClick={() => run(() => api.deleteLabelSession(s.id))} className="text-slate-400 hover:text-rose-600">
                      <Trash2 size={12} />
                    </button>
                  </td>
                </tr>
              ))}
            </tbody>
          </table>
        </div>
      )}

      <div className="text-[10.5px]">
        <button className="text-slate-500 hover:text-slate-800 inline-flex items-center gap-1" onClick={() => setShowKey(v => !v)}>
          <KeyRound size={11} /> Admin key {getAdminKey() ? '(set)' : '(not set — fine on localhost)'}
        </button>
        {showKey && (
          <div className="flex gap-2 mt-1">
            <input type="password" className={input} value={keyInput} onChange={e => setKeyInput(e.target.value)}
              placeholder="ADMIN_API_KEY from the server" />
            <button className="tech-btn text-xs" onClick={() => { setAdminKey(keyInput); setShowKey(false); setError(null); }}>Save</button>
          </div>
        )}
      </div>
    </div>
    </OfflineGuard>
  );
}
