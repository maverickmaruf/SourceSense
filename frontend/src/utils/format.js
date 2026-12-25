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

// At AQI 100 or below the class shown is always this one, whatever the model
// votes. Display only: the stored label and the exports keep the model's answer.
export const CLEAN_AQI_MAX = 100;
export const CLEAN_CLASS = 'Moderate / clean';
export const isCleanAqi = (aqi) => aqi != null && aqi <= CLEAN_AQI_MAX;
export const readingSource = (r, fallback = '—') =>
  (isCleanAqi(r?.aqi) ? CLEAN_CLASS : sourceLabel(r?.classifier_label, fallback));

// What the action cards say for a reading:
//   running     an action is dispatched
//   clean       AQI 100 or below ("Monitoring")
//   analysing   AQI above 100, source under 80% confidence or not identified
//   monitoring  AQI above 100, source at 80% or more, other conditions missing
// 80% is only for this wording. An action needs the backend's own conditions
// (MIN_CONFIDENCE in services/ai/safety.py).
export const SURE_CONFIDENCE = 0.8;
export function actionState(r) {
  if (!r) return 'waiting';
  if (r.relay_state) return 'running';
  if (r.aqi == null) return 'waiting';
  if (isCleanAqi(r.aqi)) return 'clean';
  const known = r.classifier_label && r.classifier_label !== 'unknown';
  return known && (r.classifier_confidence ?? 0) >= SURE_CONFIDENCE ? 'monitoring' : 'analysing';
}

// "Waiting for: same source for 5 min, sensor trust 80% or more"
export function waitingFor(r) {
  const unmet = (r?.action_plan?.gate?.conditions || []).filter((c) => !c.met)
    .map((c) => (/^[A-Z][a-z]/.test(c.label) ? c.label.charAt(0).toLowerCase() + c.label.slice(1) : c.label));
  return unmet.length ? `Waiting for: ${unmet.join(', ')}` : 'Waiting for the other conditions';
}
