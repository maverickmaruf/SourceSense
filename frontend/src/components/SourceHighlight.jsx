import { CLEAN_CLASS, isCleanAqi, sourceLabel, SURE_CONFIDENCE } from '../utils/format';

// The source detected right now, highlighted in the Ground response window. Shown only
// when the classifier is at least 80% sure; at AQI 100 or below the class is
// always "Moderate Clean".
export default function SourceHighlight({ reading }) {
  if (!reading) return null;
  const clean = isCleanAqi(reading.aqi);
  const code = reading.classifier_label;
  if (!clean && (!code || code === 'unknown' || (reading.classifier_confidence ?? 0) < SURE_CONFIDENCE)) return null;
  const label = clean ? CLEAN_CLASS : sourceLabel(code);
  return (
    <span key={label} className={`ss-swap px-3 py-1 rounded-full text-[13px] font-bold leading-tight text-white whitespace-nowrap ${
      clean ? 'bg-emerald-600' : 'bg-violet-600'}`}>
      {label}
    </span>
  );
}
