// "FIRE_DISPATCH" -> "Fire dispatch"
export function humanize(code, fallback = '—') {
  if (!code) return fallback;
  const s = String(code).replace(/_/g, ' ').toLowerCase();
  return s.charAt(0).toUpperCase() + s.slice(1);
}

// Classifier label for display. The API keeps "unknown" when the classifier
// abstains; on screen that reads as the source still being identified.
export const SOURCE_PENDING = 'Identifying source';
export function sourceLabel(code, fallback = '—') {
  if (!code) return fallback;
  if (code === 'unknown') return SOURCE_PENDING;
  return humanize(code);
}
