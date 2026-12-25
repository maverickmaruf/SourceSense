import { Megaphone } from 'lucide-react';
import { actionState } from '../utils/format';

// Public advisory while an action is dispatched for this node. The card keeps
// its place when there is none, so the page below does not jump.
export default function AdvisoryCard({ reading, offline = false }) {
  const running = !offline && actionState(reading) === 'running';
  return (
    <div className="tech-card p-4 flex items-center gap-3">
      <div className={`w-10 h-10 shrink-0 rounded-2xl flex items-center justify-center border ${
        running ? 'bg-amber-50 text-amber-600 border-amber-200/80' : 'bg-white/80 text-slate-400 border-white'}`}>
        <Megaphone size={18} />
      </div>
      <div className="min-w-0 flex-1">
        <div className="text-[12px] text-slate-500">Advisory</div>
        <div className={`text-[14px] leading-snug ${running ? 'font-semibold text-slate-900' : 'text-slate-500'}`}>
          {offline ? '' : (running && reading.action_plan?.public_advisory) || 'No advisory now'}
        </div>
      </div>
    </div>
  );
}
