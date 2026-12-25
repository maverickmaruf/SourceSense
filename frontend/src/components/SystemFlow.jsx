import { Radio, ShieldCheck, Cpu, TrendingUp, Zap } from 'lucide-react';
import { getAQIInfo } from '../utils/aqiColors';
import { actionState, CLEAN_CLASS, waitingFor } from '../utils/format';

// "How SourceSense works", told with the selected node's latest packet, so a
// judge can follow one reading from the sensor to the cloud action in a few
// seconds. A dot runs along the line each time a new packet arrives.

const fmt = (v, d = 0) => (v == null || Number.isNaN(Number(v)) ? '—' : Number(v).toFixed(d));
const nice = (s) => (s ? s.replace(/_/g, ' ').replace(/^./, (c) => c.toUpperCase()) : '');

const FLAG_TEXT = {
  pm: 'no PM data', humidity: 'humidity issue', temperature: 'no temperature',
  pm10: 'PM10 read failed', pm_dual: 'PM near zero', timestamp: 'logging gap',
  mq2: 'MQ-2 zero', mq135: 'MQ-135 zero',
};

export default function SystemFlow({ reading, isPhysical, status }) {
  const r = reading;
  const offline = status && (status.status === 'offline' || status.status === 'never');
  const flags = Object.keys(r?.quality_flags || {}).filter((k) => k !== 'gap_minutes' && k !== 'mq7'); // MQ-7 does not count as missing data
  const unknown = !r?.classifier_label || r.classifier_label === 'unknown';
  const state = actionState(r);
  const clean = state === 'clean';
  const dispatched = !!r?.relay_state;
  const plan = r?.action_plan || {};
  const firstResponder = plan.steps?.[0]?.responder;
  const aqiNow = r?.aqi;
  const aqi30 = r?.forecast_aqi_30m;
  const trend = aqiNow != null && aqi30 != null ? (aqi30 > aqiNow + 5 ? 'up' : aqi30 < aqiNow - 5 ? 'down' : 'flat') : null;

  const steps = [
    {
      icon: Radio, title: 'Sense',
      value: r ? `PM2.5 ${fmt(r.pm2_5_raw)} · PM10 ${fmt(r.pm10_raw)}` : '—',
      unit: r ? 'µg/m³' : '',
      caption: isPhysical ? 'ESP32: dust sensor, humidity, 3 gas sensors' : 'Simulated node, same data format',
      tone: 'violet',
    },
    {
      icon: ShieldCheck, title: 'Check',
      value: r?.sensor_trust_score != null ? `Trust ${fmt(r.sensor_trust_score)}%` : '—',
      caption: flags.length ? `Flagged: ${flags.map((f) => FLAG_TEXT[f] || f).slice(0, 2).join(', ')}` : 'Humidity-corrected, no faults',
      tone: flags.length ? 'amber' : 'emerald',
    },
    {
      icon: Cpu, title: 'Classify',
      value: clean ? CLEAN_CLASS : unknown ? 'Identifying…' : nice(r.classifier_label),
      unit: !clean && !unknown && r?.classifier_confidence != null ? `${fmt(r.classifier_confidence * 100)}%` : '',
      caption: clean ? 'AQI is 100 or below' : unknown ? 'Still matching the pattern; no action sent yet' : 'Which source: PM ratio + gas pattern',
      tone: clean ? 'emerald' : unknown ? 'slate' : 'violet',
    },
    {
      icon: TrendingUp, title: 'Forecast',
      value: aqiNow != null ? `AQI ${aqiNow}${aqi30 != null ? ` → ${aqi30}` : ''}` : '—',
      caption: trend === 'up' ? 'Getting worse in the next 30 min' : trend === 'down' ? 'Easing over the next 30 min' : trend === 'flat' ? 'Steady over the next 30 min' : 'Needs a few packets to see a trend',
      tone: trend === 'up' ? 'rose' : 'emerald',
      aqi: aqiNow,
    },
    {
      icon: Zap, title: 'Act',
      value: dispatched ? (plan.title || nice(r?.action_type) || 'Action sent') : state === 'analysing' ? 'Analysing' : 'Monitoring',
      caption: dispatched ? (firstResponder ? `Sent to ${firstResponder}` : 'Sent to the responsible team')
        : clean ? 'Air within limits' : state === 'monitoring' ? waitingFor(r) : 'Identifying the source first',
      tone: dispatched ? 'rose' : 'slate',
      active: dispatched,
    },
  ];

  // No packet yet: show the pipeline, but never invent a state for it
  const empty = !r;
  if (empty) {
    const waiting = ['Waiting for the first packet', 'Checks run on every packet', 'Runs once data arrives', 'Needs a few packets', 'Nothing to act on yet'];
    steps.forEach((s, i) => { s.value = '—'; s.unit = ''; s.caption = waiting[i]; s.tone = 'slate'; s.active = false; s.aqi = null; });
  }

  const TONE = {
    violet: 'bg-violet-50 text-violet-600 border-violet-100',
    emerald: 'bg-emerald-50 text-emerald-600 border-emerald-100',
    amber: 'bg-amber-50 text-amber-600 border-amber-100',
    rose: 'bg-rose-50 text-rose-600 border-rose-100',
    slate: 'bg-slate-50 text-slate-500 border-slate-200',
  };

  return (
    <div className="tech-card p-4 overflow-hidden">
      <div className="flex items-center justify-between gap-3 flex-wrap mb-3">
        <div>
          <div className="text-[14px] font-semibold text-slate-900">How SourceSense works, live</div>
          <div className="text-[12px] text-slate-500">One reading from this node, from the sensor to the cloud action</div>
        </div>
        <span className={`tech-badge ${offline ? 'tech-badge-warning' : 'tech-badge-cyber'}`}>
          {empty ? 'No data yet' : offline ? 'Last reading (node not live)' : 'Node senses · cloud decides'}
        </span>
      </div>

      <div className="relative">
        {/* Flow line behind the steps, with a dot that runs once per packet */}
        <div className="hidden md:block absolute left-[10%] right-[10%] top-[22px] h-[2px] bg-gradient-to-r from-violet-200 via-violet-300 to-rose-200 rounded-full" />
        {!offline && r?.id != null && (
          <span key={r.id} className="hidden md:block absolute top-[18px] left-[10%] w-2.5 h-2.5 rounded-full bg-violet-600 shadow-[0_0_0_4px_rgba(124,58,237,0.15)] ss-flow-dot" />
        )}

        <div className="grid grid-cols-1 md:grid-cols-5 gap-3 relative">
          {steps.map((s, i) => {
            const Icon = s.icon;
            const aqiColor = s.aqi != null ? getAQIInfo(s.aqi).color : null;
            return (
              <div key={s.title} className="flex md:flex-col items-start md:items-center gap-3 md:gap-2 md:text-center">
                <div className={`relative z-10 w-11 h-11 rounded-2xl border flex items-center justify-center shrink-0 bg-white shadow-[0_6px_16px_-8px_rgba(76,59,140,0.35)] ${TONE[s.tone]} ${s.active ? 'ring-4 ring-rose-100' : ''}`}>
                  <Icon size={18} className={s.active ? 'animate-pulse' : ''} />
                  <span className="absolute -top-1.5 -left-1.5 w-5 h-5 rounded-full bg-white border border-slate-200 text-[10px] font-bold text-slate-500 flex items-center justify-center">{i + 1}</span>
                </div>
                <div className="min-w-0">
                  <div className="text-[11px] font-semibold uppercase tracking-wide text-slate-400">{s.title}</div>
                  <div key={s.value} className="text-[14px] font-semibold text-slate-900 leading-snug ss-swap" style={aqiColor ? { color: aqiColor } : undefined}>
                    {s.value}{s.unit && <span className="text-[11px] font-medium text-slate-400 ml-1">{s.unit}</span>}
                  </div>
                  <div className="text-[12px] text-slate-500 leading-snug mt-0.5">{s.caption}</div>
                </div>
              </div>
            );
          })}
        </div>
      </div>
    </div>
  );
}
