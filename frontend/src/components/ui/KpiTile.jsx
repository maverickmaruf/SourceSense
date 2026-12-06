import AnimatedNumber from './AnimatedNumber';

/**
 * Glass KPI tile: icon chip, big number, short label. `tone` tints the icon only,
 * so the numbers stay in the text colour.
 */
const TONES = {
  violet: 'text-violet-600',
  emerald: 'text-emerald-600',
  amber: 'text-amber-600',
  rose: 'text-rose-600',
  slate: 'text-slate-500',
};

export default function KpiTile({ icon: Icon, value, unit, label, sub, tone = 'violet', pulse = false, decimals = 0, className = '' }) {
  return (
    <div className={`tech-card group p-4 flex flex-col gap-3 ${className}`}>
      <div className="flex items-start justify-between">
        <div className={`w-11 h-11 rounded-2xl bg-white/80 border border-white shadow-[0_6px_16px_-8px_rgba(76,59,140,0.35)] flex items-center justify-center transition-transform duration-500 ease-[cubic-bezier(0.34,1.56,0.64,1)] group-hover:-rotate-6 group-hover:scale-110 ${TONES[tone]}`}>
          {Icon && <Icon size={19} className={pulse ? 'animate-pulse' : ''} />}
        </div>
        {sub && <span className="tech-badge tech-badge-muted">{sub}</span>}
      </div>
      <div>
        <div className="text-[26px] leading-none font-extrabold tracking-tight text-slate-900">
          <AnimatedNumber value={value} decimals={decimals} />
          {unit && <span className="text-sm font-semibold text-slate-400 ml-1">{unit}</span>}
        </div>
        <div className="text-[12px] text-slate-500 mt-1.5 font-medium">{label}</div>
      </div>
    </div>
  );
}
