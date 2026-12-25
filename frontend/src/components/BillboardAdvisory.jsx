import { Megaphone } from 'lucide-react';
import { actionState } from '../utils/format';

// The short public message a digital billboard near this node would show while
// an action is running. The card keeps its place when there is none, so the
// page below does not jump.
export default function BillboardAdvisory({ reading, offline = false }) {
  const board = !offline && actionState(reading) === 'running' ? reading.action_plan?.billboard : null;
  return (
    <div className="tech-card p-4">
      <div className="flex items-center gap-2 mb-3">
        <Megaphone size={15} className="text-violet-600 shrink-0" />
        <span className="text-[14px] font-semibold text-slate-900">Billboard advisory</span>
      </div>
      <div className="rounded-2xl bg-slate-900 border-4 border-slate-700 px-5 py-4 min-h-[104px] flex flex-col items-center justify-center text-center">
        {board ? (
          <>
            <div className="text-[13px] font-semibold text-amber-300">{board.headline}</div>
            <div className="text-[20px] md:text-[24px] font-bold leading-tight text-white mt-1">{board.message}</div>
          </>
        ) : (
          <div className="text-[13px] text-slate-400">{offline ? '' : 'No advisory now'}</div>
        )}
      </div>
    </div>
  );
}
