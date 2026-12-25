import { useEffect, useRef, useState } from 'react';
import ActionScene3D from './ActionScene3D';
import SourceHighlight from './SourceHighlight';
import { Sparkles } from 'lucide-react';
import { actionState, waitingFor } from '../utils/format';

// What the cloud asks for, per source class. Edge nodes have no actuator; the
// scene is an illustration of the dispatched response, not a live device.
const ACTIONS = {
  construction_dust: { title: 'Dust suppression order', who: 'Site manager and municipal sprinkler crew' },
  vehicle_combustion: { title: 'Traffic emission response', who: 'Traffic police and control centre' },
  waste_burning: { title: 'Open-burning response', who: 'Sanitation team and fire service' },
  industrial_emissions: { title: 'Industry inspection', who: 'Environment department inspector' },
  humid_haze: { title: 'Public health advisory', who: 'Weather-driven haze, no single source to act on' },
  regional_haze: { title: 'Public health advisory', who: 'City-wide haze, no local source at this node' },
};

const STATES = {
  running: { dot: 'bg-rose-500', badge: 'tech-badge-critical', label: 'Taking action' },
  clean: { dot: 'bg-emerald-500', badge: 'tech-badge-clean', label: 'Monitoring', title: 'Monitoring', subtitle: 'No action needed' },
  monitoring: { dot: 'bg-amber-500', badge: 'tech-badge-warning', label: 'Monitoring', title: 'Monitoring' },
  analysing: { dot: 'bg-violet-500', badge: 'tech-badge-cyber', label: 'Analysing', title: 'Analysing', subtitle: 'Identifying the pollution source' },
  waiting: { dot: 'bg-slate-400', badge: 'tech-badge-muted', label: 'Waiting', title: 'Waiting', subtitle: 'No AQI reading yet' },
};

export default function ActionWindow({ reading, offline = false }) {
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

  const classifierLabel = reading?.classifier_label;
  const action = ACTIONS[classifierLabel];
  const live = actionState(reading);
  const isOn = live === 'running' || preview > 0;
  const state = isOn && action ? 'running' : live;
  const S = STATES[state];
  const title = live === 'running' ? 'Taking action' : state === 'running' ? action.title : S.title;
  const subtitle = live === 'running' ? [action?.title, action?.who].filter(Boolean).join(' · ') || 'Dispatched by the cloud'
    : state === 'running' ? action.who
    : state === 'monitoring' ? waitingFor(reading) : S.subtitle;
  // The scene shows a source only once it is certain enough to name.
  const label = isOn || state === 'monitoring' ? classifierLabel : state === 'clean' ? 'clean' : 'unknown';

  // No live data: nothing to show or preview (OfflineGuard marks the card).
  if (offline) {
    return (
      <div className="tech-card h-full">
        <div className="tech-card-header !py-2">
          <span className="tech-card-title"><span className="tech-card-title-dot" />Ground response</span>
        </div>
      </div>
    );
  }

  return (
    <div className="tech-card h-full flex flex-col">
      <div className="tech-card-header !py-2">
        <span className="tech-card-title">
          <span className="tech-card-title-dot" />
          Ground response
        </span>
        <SourceHighlight reading={reading} />
      </div>
      <div className="flex items-start justify-between gap-3 px-4 pt-2.5 pb-2.5">
        <div className="min-w-0">
          <div className="flex items-center gap-2">
            <span className="relative flex h-2.5 w-2.5 shrink-0">
              {state === 'running' && <span className="animate-ping absolute inline-flex h-full w-full rounded-full bg-rose-400 opacity-70" />}
              <span className={`relative inline-flex rounded-full h-2.5 w-2.5 ${S.dot}`} />
            </span>
            <span key={title} className="text-[14px] font-semibold text-slate-900 truncate ss-swap">{title}</span>
          </div>
          <p key={subtitle} className="text-[12px] text-slate-500 m-0 mt-0.5 line-clamp-2 ss-swap" title={subtitle}>{subtitle}</p>
        </div>
        <div className="flex items-center gap-2 shrink-0">
          <span className={`tech-badge ${S.badge}`}>{preview > 0 ? `Preview ${preview}s` : S.label}</span>
          <button
            onClick={startPreview}
            disabled={preview > 0}
            className="tech-btn !px-2.5"
            title="Preview the animation for 15 seconds (nothing is sent)"
            aria-label="Preview the action animation"
          >
            <Sparkles size={13} className={preview > 0 ? 'animate-spin' : ''} />
          </button>
        </div>
      </div>

      <div title="Illustration, not a live camera" className="relative flex-1 min-h-0 mx-3 mb-3 rounded-[18px] overflow-hidden border border-white/80 bg-gradient-to-b from-white/70 via-violet-50/50 to-violet-100/40">
        <ActionScene3D classifierLabel={label} isRelayOn={isOn} />
      </div>
    </div>
  );
}
