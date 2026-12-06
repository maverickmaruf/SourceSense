import { useEffect, useRef, useState } from 'react';

const reduceMotion = () =>
  typeof window !== 'undefined' && window.matchMedia?.('(prefers-reduced-motion: reduce)').matches;

/**
 * Counts smoothly from the previous value to the new one. Non-numeric values
 * (such as "—" or "5 s") are shown as they are.
 */
export default function AnimatedNumber({ value, decimals = 0, duration = 700, className = '' }) {
  const numeric = typeof value === 'number' && Number.isFinite(value);
  const [shown, setShown] = useState(numeric ? value : 0);
  const fromRef = useRef(numeric ? value : 0);

  useEffect(() => {
    if (!numeric) return undefined;
    const from = fromRef.current;
    if (from === value || reduceMotion()) {
      fromRef.current = value;
      setShown(value);
      return undefined;
    }
    let frame;
    const start = performance.now();
    const tick = (now) => {
      const t = Math.min(1, (now - start) / duration);
      const eased = 1 - Math.pow(1 - t, 3);
      const v = from + (value - from) * eased;
      setShown(v);
      fromRef.current = v;
      if (t < 1) frame = requestAnimationFrame(tick);
    };
    frame = requestAnimationFrame(tick);
    return () => cancelAnimationFrame(frame);
  }, [value, numeric, duration]);

  if (!numeric) return <span className={className}>{value ?? '—'}</span>;
  return (
    <span className={`tabular-nums ${className}`}>
      {shown.toLocaleString(undefined, { minimumFractionDigits: decimals, maximumFractionDigits: decimals })}
    </span>
  );
}
