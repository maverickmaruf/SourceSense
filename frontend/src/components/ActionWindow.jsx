import { useEffect, useRef, useState } from 'react';
import ActionScene3D from './ActionScene3D';
import { Sparkles, Rotate3d } from 'lucide-react';

// What the cloud asks for, per source class. Edge nodes have no actuator; the
// scene is an illustration of the dispatched response, not a live device.
const ACTIONS = {
  construction_dust: { title: 'Dust suppression order', who: 'Site manager and municipal sprinkler crew' },
  vehicle_combustion: { title: 'Traffic emission response', who: 'Traffic police and control centre' },
  waste_burning: { title: 'Open-burning response', who: 'Sanitation team and fire service' },
  industrial_emissions: { title: 'Industry inspection', who: 'Environment department inspector' },
  humid_haze: { title: 'Public health advisory', who: 'Weather-driven haze, no single source to act on' },
};

const TONES = {
  ok: { dot: 'bg-emerald-500', badge: 'tech-badge-clean', label: 'All clear' },
  held: { dot: 'bg-amber-500', badge: 'tech-badge-warning', label: 'Held' },
  on: { dot: 'bg-rose-500', badge: 'tech-badge-critical', label: 'Dispatched' },
};

export default function ActionWindow({ classifierLabel, isRelayOn, isGoodAqi, reason, intensity = 75 }) {
  const [preview, setPreview] = useState(0); // seconds left in the preview animation
  const timer = useRef(null);
  useEffect(() => () => clearInterval(timer.current), []);

  const startPreview = () => {
    if (preview > 0) return;
    setPreview(15);
    timer.current = setInterval(() => {
      setPreview((s) => {
        if (s <= 1) { clearInterval(timer.current); return 0; }
        return s - 1;
      });
    }, 1000);
  };

  const isOn = !!isRelayOn || preview > 0;
  const label = isGoodAqi && !preview ? 'clean' : classifierLabel;
  const action = ACTIONS[classifierLabel];

  let state = 'ok';
  let title = 'Monitoring';
  let subtitle = 'Air quality is within limits. Nothing to send.';
  if (isOn && action) {
    state = 'on';
    title = action.title;
    subtitle = action.who;
  } else if (!isGoodAqi && action) {
    state = 'held';
    title = `${action.title} on hold`;
    subtitle = reason || 'Waiting for the reading to persist before dispatching.';
  } else if (!isGoodAqi && !isOn) {
    state = 'held';
    title = 'Source unclear';
    subtitle = 'Operator review needed before any action.';
  }
  const tone = TONES[state];

  return (
    <div className="tech-card h-full flex flex-col">
      <div className="flex items-start justify-between gap-3 px-4 pt-3.5 pb-3">
        <div className="min-w-0">
          <div className="flex items-center gap-2">
            <span className="relative flex h-2.5 w-2.5 shrink-0">
              {state === 'on' && <span className="animate-ping absolute inline-flex h-full w-full rounded-full bg-rose-400 opacity-70" />}
              <span className={`relative inline-flex rounded-full h-2.5 w-2.5 ${tone.dot}`} />
            </span>
            <span key={title} className="text-[14px] font-semibold text-slate-900 truncate ss-swap">{title}</span>
          </div>
          <p key={subtitle} className="text-[12px] text-slate-500 m-0 mt-0.5 truncate ss-swap">{subtitle}</p>
        </div>
        <div className="flex items-center gap-2 shrink-0">
          <span className={`tech-badge ${tone.badge}`}>{preview > 0 ? `Preview ${preview}s` : tone.label}</span>
          <button
            onClick={startPreview}
            disabled={preview > 0}
            className="tech-btn !px-2.5"
            title="Play the action animation here for 15 seconds (nothing is sent)"
            aria-label="Preview the action animation"
          >
            <Sparkles size={13} className={preview > 0 ? 'animate-spin' : ''} />
          </button>
        </div>
      </div>

      <div className="relative flex-1 min-h-0 mx-3 mb-3 rounded-[18px] overflow-hidden border border-white/80 bg-gradient-to-b from-white/70 via-violet-50/50 to-violet-100/40">
        <ActionScene3D classifierLabel={label} isRelayOn={isOn} intensity={intensity} />
        <div className="absolute bottom-2.5 left-2.5 pointer-events-none flex items-center gap-1.5 px-2.5 py-1 rounded-full bg-white/75 backdrop-blur-md border border-white text-[11px] text-slate-500">
          <Rotate3d size={12} /> Illustration · drag to turn
        </div>
      </div>
    </div>
  );
}
