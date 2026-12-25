import { useEffect, useState } from 'react';
import { Check, Hourglass, Megaphone, ShieldCheck, Play, Search } from 'lucide-react';
import { actionState, humanize, waitingFor } from '../utils/format';

// Action status: is a cloud action running for this node right now, or held,
// and how far each condition for running it is filled. The conditions and their
// fill come from the backend (reading.action_plan.gate, built in
// backend/app/routers/readings.py::_action_gate), so the card only shows what
// the cloud actually checked. Edge nodes have no actuator: a "running" action is
// dispatched by the cloud to the responsible people and agencies.

const STATUS = {
  running: { label: 'Take action', badge: 'tech-badge-critical', dot: 'bg-rose-500', icon: Play, ring: '#f43f5e' },
  monitoring: { label: 'Monitoring', badge: 'tech-badge-warning', dot: 'bg-amber-500', icon: Hourglass, ring: '#f59e0b' },
  analysing: { label: 'Analysing', badge: 'tech-badge-cyber', dot: 'bg-violet-500', icon: Search, ring: '#8b5cf6' },
  clean: { label: 'Monitoring', badge: 'tech-badge-clean', dot: 'bg-emerald-500', icon: ShieldCheck, ring: '#10b981' },
  waiting: { label: 'Waiting', badge: 'tech-badge-muted', dot: 'bg-slate-400', icon: Hourglass, ring: '#94a3b8' },
};

const PRIORITY_STYLE = {
  CRITICAL: 'tech-badge-critical',
  HIGH: 'tech-badge-critical',
  MEDIUM: 'tech-badge-warning',
  LOW: 'tech-badge-cyber',
};

function parseTs(ts) {
  if (!ts) return null;
  const d = new Date(/[zZ]|[+-]\d{2}:?\d{2}$/.test(ts) ? ts : `${ts}Z`);
  return Number.isNaN(d.getTime()) ? null : d;
}

function duration(sec) {
  const s = Math.max(0, Math.floor(sec));
  if (s < 60) return `${s}s`;
  if (s < 3600) return `${Math.floor(s / 60)}m ${String(s % 60).padStart(2, '0')}s`;
  return `${Math.floor(s / 3600)}h ${String(Math.floor((s % 3600) / 60)).padStart(2, '0')}m`;
}

// Ticks once a second while an action is running, for the "running for" timer.
function useNow(active) {
  const [now, setNow] = useState(() => Date.now());
  useEffect(() => {
    if (!active) return undefined;
    const t = setInterval(() => setNow(Date.now()), 1000);
    return () => clearInterval(t);
  }, [active]);
  return now;
}

function Ring({ met, total, color }) {
  const r = 22;
  const c = 2 * Math.PI * r;
  const frac = total ? met / total : 0;
  return (
    <div className="relative w-[58px] h-[58px] shrink-0" title={`${met} of ${total} conditions met`}>
      <svg viewBox="0 0 58 58" className="w-full h-full -rotate-90">
        <circle cx="29" cy="29" r={r} fill="none" stroke="rgba(148,163,184,0.22)" strokeWidth="5" />
        <circle cx="29" cy="29" r={r} fill="none" stroke={color} strokeWidth="5" strokeLinecap="round"
          strokeDasharray={c} strokeDashoffset={c * (1 - frac)} style={{ transition: 'stroke-dashoffset 0.6s ease' }} />
      </svg>
      <div className="absolute inset-0 flex flex-col items-center justify-center leading-none">
        <span className="text-[15px] font-bold text-slate-900">{met}/{total}</span>
        <span className="text-[9px] text-slate-500 mt-0.5">met</span>
      </div>
    </div>
  );
}

function Condition({ c }) {
  const pct = Math.floor(Math.max(0, Math.min(1, c.progress ?? (c.met ? 1 : 0))) * 100); // floor: 100% only when met
  const bar = c.met ? 'bg-emerald-500' : pct > 0 ? 'bg-amber-500' : 'bg-slate-300';
  return (
    <div className="px-2.5 py-1.5 rounded-2xl bg-white/55 border border-white/90 min-w-0 odd:last:col-span-2">
      <div className="flex items-center gap-1.5 min-w-0">
        <span className={`shrink-0 w-4 h-4 rounded-full flex items-center justify-center ${c.met ? 'bg-emerald-500 text-white' : 'bg-amber-100 text-amber-600'}`}>
          {c.met ? <Check size={10} strokeWidth={3} /> : <Hourglass size={9} />}
        </span>
        <span className="text-[11.5px] font-semibold text-slate-800 truncate" title={c.label}>{c.label}</span>
      </div>
      <div className="mt-1 h-1.5 rounded-full bg-slate-200/70 overflow-hidden">
        <div className={`h-full rounded-full ${bar} ${c.key === 'duration' && !c.met && pct > 0 ? 'ss-fill-pulse' : ''}`}
          style={{ width: `${pct}%`, transition: 'width 0.6s ease' }} />
      </div>
      <div className="mt-0.5 flex items-center justify-between gap-1 text-[10.5px] text-slate-500 min-w-0">
        <span className="truncate" title={c.detail}>{c.detail}</span>
        <span className="shrink-0 font-mono">{pct}%</span>
      </div>
    </div>
  );
}

export default function ActionPropertiesCard({ reading: latest, offline = false }) {
  const reading = offline ? null : latest; // an old reading says nothing about now
  const plan = reading?.action_plan || null;
  const gate = plan?.gate || null;
  const status = actionState(reading);
  const S = STATUS[status] || STATUS.waiting;
  const StatusIcon = S.icon;
  const steps = plan?.steps || [];
  const now = useNow(status === 'running');
  const since = parseTs(gate?.running_since);
  const conditions = gate?.conditions || [];

  const title = status === 'running' ? 'Take action'
    : status === 'clean' || status === 'monitoring' ? 'Monitoring'
      : status === 'analysing' ? 'Analysing' : 'Waiting for a reading';
  const subtitle = status === 'running'
    ? [plan?.title, since ? `running for ${duration((now - since.getTime()) / 1000)}` : 'dispatched by the cloud'].filter(Boolean).join(' · ')
    : status === 'clean' ? 'Class: Moderate Clean. No action needed'
      : status === 'monitoring' ? waitingFor(reading)
        : status === 'analysing' ? 'Identifying the pollution source' : '';

  if (offline) {
    return (
      <div className="tech-card h-full">
        <div className="px-4 pt-3.5"><span className="tech-card-title"><span className="tech-card-title-dot" />Action status</span></div>
      </div>
    );
  }

  return (
    <div className="tech-card h-full flex flex-col">
      <div className="flex items-center justify-between px-4 pt-3.5 pb-2">
        <span className="tech-card-title">
          <span className={`tech-card-title-dot ${status === 'running' ? '!bg-rose-500' : ''}`} />
          Action status
        </span>
        <span className={`tech-badge ${S.badge} inline-flex items-center gap-1.5`}>
          <span className="relative flex h-2 w-2">
            {status === 'running' && <span className="animate-ping absolute inline-flex h-full w-full rounded-full bg-rose-400 opacity-70" />}
            <span className={`relative inline-flex rounded-full h-2 w-2 ${S.dot}`} />
          </span>
          {S.label}
        </span>
      </div>

      <div className="flex-1 min-h-0 flex flex-col gap-2.5 px-3 pb-3">
        {/* What is happening now */}
        <div key={status + title} className="ss-swap flex items-center gap-3 px-3 py-2.5 rounded-2xl bg-white/55 border border-white/90">
          <div className={`w-10 h-10 shrink-0 rounded-2xl flex items-center justify-center border ${
            status === 'running' ? 'bg-rose-50 text-rose-600 border-rose-200/80'
              : status === 'monitoring' ? 'bg-amber-50 text-amber-600 border-amber-200/80'
                : status === 'analysing' ? 'bg-violet-50 text-violet-600 border-violet-200/80'
                : status === 'clean' ? 'bg-emerald-50 text-emerald-600 border-emerald-200/80'
                  : 'bg-white/80 text-slate-400 border-white'}`}>
            <StatusIcon size={18} />
          </div>
          <div className="min-w-0 flex-1">
            <div className="flex items-center gap-2 min-w-0">
              <span className="text-[14px] font-semibold text-slate-900 truncate">{title}</span>
              {status === 'running' && plan?.priority && (
                <span className={`tech-badge shrink-0 ${PRIORITY_STYLE[plan.priority] || 'tech-badge-muted'}`}>{humanize(plan.priority)}</span>
              )}
            </div>
            {subtitle && <div className="text-[11.5px] text-slate-500 mt-0.5 line-clamp-2" title={reading?.action_reason || undefined}>{subtitle}</div>}
          </div>
          {gate && <Ring met={gate.met} total={gate.total} color={S.ring} />}
        </div>

        {/* Conditions to run the action, each with its fill level */}
        {conditions.length ? (
          <div className="grid grid-cols-2 gap-2">
            {conditions.map((c) => <Condition key={c.key} c={c} />)}
          </div>
        ) : (
          <div className="px-3 py-3 rounded-2xl bg-white/45 border border-white/90 text-[12px] text-slate-500">
            {reading ? 'Conditions appear with the next reading.' : 'No reading yet.'}
          </div>
        )}

        {/* Plan steps while running, or the public advisory */}
        {status === 'running' && (steps.length > 0 || plan?.public_advisory) && (
          <div className="flex-1 min-h-0 overflow-y-auto rounded-2xl bg-white/45 border border-white/90 px-3 py-2">
            <ol className="m-0 p-0 list-none flex flex-col gap-1.5">
              {steps.map((s, i) => (
                <li key={i} className="flex gap-2 text-[12px] leading-snug">
                  <span className="shrink-0 w-[18px] h-[18px] rounded-full bg-violet-100 text-violet-700 text-[10.5px] font-semibold flex items-center justify-center">{i + 1}</span>
                  <span><span className="font-semibold text-slate-900">{s.responder}</span> <span className="text-slate-600">{s.task}</span></span>
                </li>
              ))}
            </ol>
            {plan?.public_advisory && (
              <div className="flex gap-2 mt-2 p-2 rounded-xl bg-amber-50/80 border border-amber-200/80 text-[11.5px] text-amber-900">
                <Megaphone size={12} className="shrink-0 mt-0.5" />
                <span>{plan.public_advisory}</span>
              </div>
            )}
          </div>
        )}
      </div>
    </div>
  );
}
