import { useEffect, useMemo, useState } from 'react';
import { api } from './api';

// Live / delayed / offline for every node, decided on the server from when it
// last RECEIVED a packet (not from the device's own clock). Polled every 10 s;
// `ageNow` counts the seconds up between polls so "last seen" stays current.
// If the server itself stops answering, every node is reported offline: the last
// known "live" must not stay on screen.
const MAX_FAILED_POLLS = 2;

export function useNodeStatus(pollMs = 10000) {
  const [byId, setById] = useState({});
  const [fetchedAt, setFetchedAt] = useState(null);
  const [failedPolls, setFailedPolls] = useState(0);
  const [, setTick] = useState(0);

  useEffect(() => {
    let alive = true;
    const load = () => api.getNodeStatus()
      .then((d) => {
        if (!alive) return;
        const map = {};
        (d?.nodes || []).forEach((n) => { map[n.node_id] = n; });
        setById(map);
        setFetchedAt(Date.now());
        setFailedPolls(0);
      })
      .catch(() => { if (alive) setFailedPolls((n) => n + 1); });
    load();
    const t = setInterval(load, pollMs);
    const tick = setInterval(() => setTick((x) => x + 1), 1000);
    return () => { alive = false; clearInterval(t); clearInterval(tick); };
  }, [pollMs]);

  const serverDown = failedPolls >= MAX_FAILED_POLLS;
  const shown = useMemo(() => (serverDown
    ? Object.fromEntries(Object.entries(byId).map(([id, s]) => [id, s.status === 'never' ? s : { ...s, status: 'offline' }]))
    : byId), [byId, serverDown]);

  const ageNow = (id) => {
    const s = byId[id];
    if (!s || s.age_s == null || fetchedAt == null) return null;
    return s.age_s + (Date.now() - fetchedAt) / 1000;
  };
  return { byId: shown, ageNow, loaded: fetchedAt != null, serverDown };
}

export function agoLabel(seconds) {
  if (seconds == null) return 'never';
  const s = Math.max(0, Math.round(seconds));
  if (s < 60) return `${s} s ago`;
  const m = Math.round(s / 60);
  if (m < 60) return `${m} min ago`;
  const h = Math.round(m / 60);
  return h < 48 ? `${h} h ago` : `${Math.round(h / 24)} d ago`;
}

export const STATUS_STYLE = {
  live: { dot: 'bg-emerald-500', text: 'text-emerald-700', chip: 'bg-emerald-50 border-emerald-200 text-emerald-700', label: 'Live' },
  delayed: { dot: 'bg-amber-500', text: 'text-amber-700', chip: 'bg-amber-50 border-amber-200 text-amber-700', label: 'Delayed' },
  offline: { dot: 'bg-rose-500', text: 'text-rose-700', chip: 'bg-rose-50 border-rose-200 text-rose-700', label: 'Offline' },
  never: { dot: 'bg-slate-400', text: 'text-slate-500', chip: 'bg-slate-50 border-slate-200 text-slate-500', label: 'No data yet' },
};

export function modeLabel(mode) {
  if (mode === 'bandwidth_saver') return 'Bandwidth saver';
  if (mode === 'continuous') return 'Continuous';
  return '';
}
