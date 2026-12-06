import { STATUS_STYLE, agoLabel, modeLabel } from '../utils/useNodeStatus';

// "Live · 3 s ago" / "Offline · last seen 12 min ago" for one node.
export default function NodeStatusPill({ status, age, showMode = false, compact = false }) {
  const key = status?.status || 'never';
  const st = STATUS_STYLE[key] || STATUS_STYLE.never;
  const when = key === 'never' ? '' : key === 'live' ? agoLabel(age) : `last seen ${agoLabel(age)}`;
  const mode = showMode ? modeLabel(status?.mode) : '';
  return (
    <span
      className={`inline-flex items-center gap-1.5 rounded-full border px-2 py-0.5 text-[11px] font-semibold whitespace-nowrap ${st.chip}`}
      title={status?.last_seen ? `Last packet received ${new Date(status.last_seen).toLocaleString()}` : 'No packet received yet'}
    >
      <span className="relative flex h-1.5 w-1.5">
        {key === 'live' && <span className={`animate-ping absolute inline-flex h-full w-full rounded-full ${st.dot} opacity-60`} />}
        <span className={`relative inline-flex rounded-full h-1.5 w-1.5 ${st.dot}`} />
      </span>
      {st.label}
      {!compact && when && <span className="font-normal opacity-80">· {when}</span>}
      {mode && <span className="font-normal opacity-80">· {mode}</span>}
    </span>
  );
}
