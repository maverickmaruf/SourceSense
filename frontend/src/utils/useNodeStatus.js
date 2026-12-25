import { useEffect, useMemo, useState } from 'react';
import { api } from './api';

const STATUS_POLL_MS = 2000;     // live/offline: a continuous node is offline after 10 s
const HEALTH_POLL_MS = 10000;    // last-hour statistics
const SERVER_DOWN_MS = 10000;    // no answer for this long: the server is offline too

const toMap = (d) => Object.fromEntries((d?.nodes || []).map((n) => [n.node_id, n]));

// Live / offline for every node, decided on the server from when it last RECEIVED
// a packet (not from the device's own clock). `ageNow` counts the seconds up
// between polls so "last seen" stays current. If the server itself stops
// answering, every node is reported offline: an old "live" must not stay on screen.
export function useNodeStatus() {
  const [status, setStatus] = useState({});
  const [health, setHealth] = useState({});
  const [fetchedAt, setFetchedAt] = useState(null);
  const [serverDown, setServerDown] = useState(false);
  const [, setTick] = useState(0);

  useEffect(() => {
    let alive = true;
    let timer;
    let lastOk = Date.now();
    // Next poll only after this one ends, so slow answers never pile up or cross.
    const poll = async () => {
      try {
        const d = await api.getNodeStatus({ health: false, timeoutMs: SERVER_DOWN_MS });
        if (!alive) return;
        lastOk = Date.now();
        setStatus(toMap(d));
        setFetchedAt(lastOk);
        setServerDown(false);
      } catch {
        if (alive && Date.now() - lastOk >= SERVER_DOWN_MS) setServerDown(true);
      }
      if (alive) timer = setTimeout(poll, STATUS_POLL_MS);
    };
    const loadHealth = () => api.getNodeStatus().then((d) => { if (alive) setHealth(toMap(d)); }).catch(() => {});
    poll();
    loadHealth();
    const h = setInterval(loadHealth, HEALTH_POLL_MS);
    const tick = setInterval(() => setTick((x) => x + 1), 1000);
    return () => { alive = false; clearTimeout(timer); clearInterval(h); clearInterval(tick); };
  }, []);

  const byId = useMemo(() => Object.fromEntries(Object.entries(status).map(([id, s]) => {
    const merged = { ...health[id], ...s };
    return [id, serverDown && s.status !== 'never' ? { ...merged, status: 'offline' } : merged];
  })), [status, health, serverDown]);

  const ageNow = (id) => {
    const s = status[id];
    if (!s || s.age_s == null || fetchedAt == null) return null;
    return s.age_s + (Date.now() - fetchedAt) / 1000;
  };
  return { byId, ageNow, loaded: fetchedAt != null, serverDown };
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
