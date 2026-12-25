import { Megaphone } from 'lucide-react';
import { actionState } from '../utils/format';

// Public advisory and the steps sent to each responder, while an action is
// dispatched for this node. The card keeps its place when there is none, so the
// page below does not jump.
export default function AdvisoryCard({ reading, offline = false }) {
  const running = !offline && actionState(reading) === 'running';
  const plan = running ? reading.action_plan : null;
  const steps = plan?.steps || [];

  return (
    <div className="tech-card p-4 md:min-h-[132px]">
      <div className="flex items-start gap-3">
        <div className={`w-10 h-10 shrink-0 rounded-2xl flex items-center justify-center border ${
          running ? 'bg-amber-50 text-amber-600 border-amber-200/80' : 'bg-white/80 text-slate-400 border-white'}`}>
          <Megaphone size={18} />
        </div>
        <div className="min-w-0 flex-1">
          <div className="text-[12px] text-slate-500">Advisory</div>
          <div className={`text-[14px] leading-snug ${running ? 'font-semibold text-slate-900' : 'text-slate-500'}`}>
            {plan?.public_advisory || (running ? 'No public advisory for this action' : offline ? '' : 'No advisory now. It appears here when an action runs.')}
          </div>
          {steps.length > 0 && (
            <ol className="m-0 mt-2.5 p-0 list-none grid grid-cols-1 md:grid-cols-2 gap-x-5 gap-y-1.5">
              {steps.map((s, i) => (
                <li key={i} className="flex gap-2 text-[12px] leading-snug">
                  <span className="shrink-0 w-[18px] h-[18px] rounded-full bg-violet-100 text-violet-700 text-[10.5px] font-semibold flex items-center justify-center">{i + 1}</span>
                  <span><span className="font-semibold text-slate-900">{s.responder}</span> <span className="text-slate-600">{s.task}</span></span>
                </li>
              ))}
            </ol>
          )}
        </div>
      </div>
    </div>
  );
}
