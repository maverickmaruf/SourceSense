import { useEffect, useRef, useState } from 'react';
import ActionScene3D from './ActionScene3D';
import { LABEL_COLORS } from './scene3d/colors';
import { Sparkles, Rotate3d } from 'lucide-react';

// What the cloud asks for, per source class. Edge nodes have no actuator; the
// scene is an illustration of the dispatched response, not a live device.
const ACTIONS = {
  construction_dust: { title: 'Dust suppression order', who: 'Site manager and municipal sprinkler crew',
    scene: 'Water mist sweeps the site and pulls coarse dust (PM10) out of the air' },
  vehicle_combustion: { title: 'Traffic emission response', who: 'Traffic police and control centre',
    scene: 'Idling exhaust at the junction: anti-idling and signal timing cut PM2.5 and CO' },
  waste_burning: { title: 'Open-burning response', who: 'Sanitation team and fire service',
    scene: 'Open waste fire: the crew is alerted to put out the smoke source' },
  industrial_emissions: { title: 'Industry inspection', who: 'Environment department inspector',
    scene: 'Suspected stack emissions: the regulator inspects with this data as evidence' },
  humid_haze: { title: 'Public health advisory', who: 'Weather-driven haze, no single source to act on',
    scene: 'Humid haze has no single source, so the public is advised instead' },
  regional_haze: { title: 'Public health advisory', who: 'City-wide haze, no local source at this node',
    scene: 'Regional haze covers the city, so the public is advised instead of sending a crew' },
};
// Colour key for the labels inside the 3D scene (see scene3d/kit.jsx).
const LEGEND = [
  [LABEL_COLORS.source, 'Source'],
  [LABEL_COLORS.node, 'Our sensor'],
  [LABEL_COLORS.action, 'Response'],
  [LABEL_COLORS.waiting, 'Waiting'],
];
const IDLE_SCENE = 'The node keeps measuring; nothing on the ground needs to change';

const TONES = {
  ok: { dot: 'bg-emerald-500', badge: 'tech-badge-clean', label: 'All clear' },
  held: { dot: 'bg-amber-500', badge: 'tech-badge-warning', label: 'Held' },
  on: { dot: 'bg-rose-500', badge: 'tech-badge-critical', label: 'Running' },
};

export default function ActionWindow({ classifierLabel, isRelayOn, isGoodAqi, reason }) {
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
    title = 'Identifying source';
    subtitle = 'The pattern does not match a known source yet. An operator reviews before any action.';
  }
  const tone = TONES[state];
  const sceneText = state === 'ok' ? IDLE_SCENE : action?.scene || 'Identifying source: an operator reviews before anyone is sent';

  return (
    <div className="tech-card h-full flex flex-col">
      <div className="tech-card-header !py-2">
        <span className="tech-card-title">
          <span className="tech-card-title-dot" />
          Ground response
        </span>
        <span className="text-[11px] text-slate-400">What the cloud action means on the street</span>
      </div>
      <div className="flex items-start justify-between gap-3 px-4 pt-2.5 pb-2.5">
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
        <ActionScene3D classifierLabel={label} isRelayOn={isOn} />
        <div key={sceneText} className="absolute z-10 top-2.5 left-2.5 right-2.5 pointer-events-none ss-swap">
          <span className="inline-block max-w-full px-2.5 py-1 rounded-xl bg-white/80 backdrop-blur-md border border-white text-[11.5px] text-slate-600 leading-snug shadow-sm">
            {sceneText}
          </span>
        </div>
        <div className="absolute z-10 bottom-2.5 left-2.5 right-2.5 pointer-events-none flex items-end justify-between gap-2">
          <div className="hidden sm:flex items-center gap-2.5 px-2.5 py-1 rounded-full bg-white/75 backdrop-blur-md border border-white text-[10.5px] text-slate-500">
            {LEGEND.map(([color, text]) => (
              <span key={text} className="flex items-center gap-1">
                <span className="w-1.5 h-1.5 rounded-full" style={{ background: color }} />{text}
              </span>
            ))}
          </div>
          <div className="flex items-center gap-1.5 px-2.5 py-1 rounded-full bg-white/75 backdrop-blur-md border border-white text-[11px] text-slate-500 shrink-0">
            <Rotate3d size={12} /> Illustration · drag to turn
          </div>
        </div>
      </div>
    </div>
  );
}
