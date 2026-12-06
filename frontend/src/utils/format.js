// "FIRE_DISPATCH" -> "Fire dispatch"
export function humanize(code, fallback = '—') {
  if (!code) return fallback;
  const s = String(code).replace(/_/g, ' ').toLowerCase();
  return s.charAt(0).toUpperCase() + s.slice(1);
}
