// Decide whether a node is the real ESP32 hardware or a simulator node.
// Every page uses this, so a "Physical" or "Simulated" badge always agrees.
export function isPhysicalNode(node) {
  if (!node) return false;
  const name = (node.name || '').toLowerCase();
  const desc = (node.description || '').toLowerCase();
  return (
    node.id === 30 ||
    name.includes('physical') ||
    name.includes('ai edge test node') ||
    desc.includes('esp32') ||
    desc.includes('esp8266') ||
    desc.includes('hardware')
  );
}

export function nodeKindLabel(node) {
  return isPhysicalNode(node) ? 'Physical' : 'Simulated';
}

// Median gap between consecutive readings, as a short label such as "5 s".
export function readingIntervalLabel(readings) {
  if (!Array.isArray(readings) || readings.length < 3) return '—';
  const ts = readings
    .map((r) => new Date(r.timestamp).getTime())
    .filter((t) => !Number.isNaN(t))
    .sort((a, b) => a - b);
  const gaps = [];
  for (let i = 1; i < ts.length; i++) gaps.push(ts[i] - ts[i - 1]);
  if (!gaps.length) return '—';
  gaps.sort((a, b) => a - b);
  const median = gaps[Math.floor(gaps.length / 2)] / 1000;
  if (median < 1) return '<1 s';
  if (median < 90) return `${Math.round(median)} s`;
  return `${Math.round(median / 60)} min`;
}
