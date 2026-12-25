// Disables every card inside it while `offline` is true: dimmed, marked "Offline"
// (see .ss-offline in index.css), and not clickable or focusable.
export default function OfflineGuard({ offline, className = '', children }) {
  return (
    <div inert={!!offline} className={`${className} ${offline ? 'ss-offline' : ''}`}>
      {children}
    </div>
  );
}
