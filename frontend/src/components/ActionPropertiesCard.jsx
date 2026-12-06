import { Clock, ShieldCheck, Hourglass, Megaphone, TrendingUp, TrendingDown, Minus, Gauge, Settings2, Send } from 'lucide-react';
import { humanize } from '../utils/format';

// Renders the cloud action plan computed by the backend playbook
// (backend/app/services/ai/actions.py). Edge nodes have no actuator: every
// action here is dispatched by the cloud to the responsible people/agencies.
//
// Layout is the same in every state (header, situation row, body, footer row)
// and the card fills a fixed-height slot, so it never jumps in size; long
// plans scroll inside the body.

const PRIORITY_STYLE = {
  CRITICAL: 'tech-badge-critical',
  HIGH: 'tech-badge-critical',
  MEDIUM: 'tech-badge-warning',
  LOW: 'tech-badge-cyber',
};

const TREND_ICON = { rising: TrendingUp, falling: TrendingDown, stable: Minus };

function formatTime(ts) {
  if (!ts) return '—';
  const d = new Date(/[zZ]|[+-]\d{2}:?\d{2}$/.test(ts) ? ts : `${ts}Z`);
  return Number.isNaN(d.getTime()) ? '—' : d.toLocaleTimeString([], { hour: '2-digit', minute: '2-digit' });
}

function Tile({ icon: Icon, label, value }) {
  return (
    <div className="px-2.5 py-2 rounded-2xl bg-white/55 border border-white/90 min-w-0">
      <div className="text-[11px] text-slate-500 flex items-center gap-1 truncate">
        {Icon && <Icon size={11} className="shrink-0" />}{label}
      </div>
      <div className="text-[13px] font-semibold text-slate-900 mt-0.5 truncate">{value}</div>
    </div>
  );
}

export default function ActionPropertiesCard({ reading, selectedNode }) {
  const plan = reading?.action_plan || null;
  const isDispatched = !!reading?.relay_state;
  const isGoodAqi = (reading?.aqi || 0) <= 100;
  const situation = plan?.situation || {};
  const steps = plan?.steps || [];
  const TrendIcon = TREND_ICON[situation.trend] || Minus;
  const mode = humanize(selectedNode?.control_mode || 'AUTONOMOUS');

  const status = !reading ? 'waiting' : isDispatched ? 'dispatched' : isGoodAqi ? 'clear' : 'held';
  const badge = {
    waiting: ['tech-badge-muted', 'Waiting'],
    dispatched: ['tech-badge-critical', 'Dispatched'],
    clear: ['tech-badge-clean', 'No action'],
    held: ['tech-badge-warning', 'Held'],
  }[status];

  return (
    <div className="tech-card h-full flex flex-col">
      <div className="flex items-center justify-between px-4 pt-3.5 pb-2">
        <span className="tech-card-title">
          <span className={`tech-card-title-dot ${isDispatched ? '!bg-rose-500' : ''}`} />
          Cloud action plan
        </span>
        <span className={`tech-badge ${badge[0]}`}>{badge[1]}</span>
      </div>

      <div className="flex-1 min-h-0 flex flex-col gap-2.5 px-3 pb-3">
        {/* What the decision is based on: always shown */}
        <div className="grid grid-cols-3 gap-2">
          <Tile label="Source" value={humanize(reading?.classifier_label, 'Unknown')} />
          <Tile label="Severity" value={situation.severity || reading?.aqi_category || '—'} />
          <Tile label="30-min trend" value={situation.trend ? <span className="inline-flex items-center gap-1 capitalize"><TrendIcon size={13} /> {situation.trend}</span> : '—'} />
        </div>

        {/* Body: fixed space, scrolls if a plan is long */}
        <div className="flex-1 min-h-0 rounded-2xl bg-white/45 border border-white/90 overflow-y-auto">
          <div key={status + (plan?.title || '')} className="ss-swap h-full">
            {status === 'dispatched' && plan ? (
              <div className="p-3 flex flex-col gap-2.5">
                <div className="flex items-start justify-between gap-2">
                  <div className="min-w-0">
                    <div className="text-[14px] font-semibold text-slate-900">{plan?.title || 'Mitigation'}</div>
                    <div className="text-[12px] text-slate-500 mt-0.5">{steps.length} step{steps.length === 1 ? '' : 's'} in this plan</div>
                  </div>
                  {plan?.priority && (
                    <span className={`tech-badge shrink-0 ${PRIORITY_STYLE[plan.priority] || 'tech-badge-muted'}`}>
                      {humanize(plan.priority)}
                    </span>
                  )}
                </div>
                <ol className="m-0 p-0 list-none flex flex-col gap-1.5">
                  {steps.length === 0 && <li className="text-[12px] text-slate-500">No steps in this plan.</li>}
                  {steps.map((s, i) => (
                    <li key={i} className="flex gap-2 text-[12.5px] leading-snug">
                      <span className="shrink-0 w-5 h-5 rounded-full bg-violet-100 text-violet-700 text-[11px] font-semibold flex items-center justify-center">{i + 1}</span>
                      <span><span className="font-semibold text-slate-900">{s.responder}</span> <span className="text-slate-600">{s.task}</span></span>
                    </li>
                  ))}
                </ol>
                {plan?.public_advisory && (
                  <div className="flex gap-2 p-2 rounded-xl bg-amber-50/80 border border-amber-200/80 text-[12px] text-amber-900">
                    <Megaphone size={13} className="shrink-0 mt-0.5" />
                    <span>{plan.public_advisory}</span>
                  </div>
                )}
              </div>
            ) : (
              <div className="h-full flex flex-col items-center justify-center text-center px-6 py-4">
                <div className={`w-11 h-11 rounded-2xl flex items-center justify-center mb-2 border ${
                  status === 'held' ? 'bg-amber-50/90 text-amber-600 border-amber-200/80'
                    : status === 'dispatched' ? 'bg-rose-50/90 text-rose-600 border-rose-200/80'
                    : status === 'waiting' ? 'bg-white/80 text-slate-400 border-white'
                      : 'bg-emerald-50/90 text-emerald-600 border-emerald-200/80'
                }`}>
                  {status === 'held' ? <Hourglass size={20} /> : status === 'dispatched' ? <Send size={18} /> : <ShieldCheck size={20} />}
                </div>
                <div className="text-[14px] font-semibold text-slate-900">
                  {status === 'held' ? 'Action on hold' : status === 'dispatched' ? 'Action dispatched' : status === 'waiting' ? 'Waiting for the first reading' : 'No action needed'}
                </div>
                <div className="text-[12px] text-slate-500 mt-1 max-w-[320px] line-clamp-3">
                  {reading?.action_reason || (status === 'waiting' ? 'The plan appears as soon as this node reports.' : status === 'dispatched' ? 'This reading did not include plan details.' : 'Air quality is within limits.')}
                </div>
              </div>
            )}
          </div>
        </div>

        {/* Footer: always the same three tiles */}
        <div className="grid grid-cols-3 gap-2">
          <Tile icon={Clock} label="Review in" value={isDispatched && plan?.duration_min != null ? `${plan.duration_min} min` : '—'} />
          <Tile icon={Gauge} label="Confidence" value={isDispatched && plan?.confidence != null ? `${Math.round(plan.confidence)}%` : '—'} />
          <Tile icon={Settings2} label="Mode" value={isDispatched && situation.time_window ? `${mode} · ${humanize(situation.time_window)}` : `${mode} · ${formatTime(reading?.timestamp)}`} />
        </div>
      </div>
    </div>
  );
}
