// Parse a reference-station CSV (CPCB/MPCB, DoE Bangladesh, OpenAQ exports or a hand-made file)
// into rows for /api/v1/validation/reference-comparison. Runs in the browser; nothing is uploaded
// until the comparison is requested.

const MONTHS = { jan: 1, feb: 2, mar: 3, apr: 4, may: 5, jun: 6, jul: 7, aug: 8, sep: 9, oct: 10, nov: 11, dec: 12 };
const pad = (n) => String(n).padStart(2, '0');

function splitLine(line, delim) {
  const out = [];
  let cur = '';
  let quoted = false;
  for (let i = 0; i < line.length; i++) {
    const ch = line[i];
    if (ch === '"') {
      if (quoted && line[i + 1] === '"') { cur += '"'; i++; } else quoted = !quoted;
    } else if (ch === delim && !quoted) { out.push(cur.trim()); cur = ''; }
    else cur += ch;
  }
  out.push(cur.trim());
  return out;
}

/** Normalise a timestamp to "YYYY-MM-DDTHH:MM:SS" (keeps an explicit offset or Z). Day-first for dd-mm-yyyy. */
export function normaliseTimestamp(raw) {
  const s = String(raw || '').trim().replace(/\s+-\s+/, ' ');
  if (!s) return null;
  let m = s.match(/^(\d{4})-(\d{1,2})-(\d{1,2})[ T](\d{1,2}):(\d{2})(?::(\d{2}))?(?:\.\d+)?\s*(Z|[+-]\d{2}:?\d{2})?$/i);
  if (m) {
    const [, y, mo, d, h, mi, sec, off] = m;
    return `${y}-${pad(mo)}-${pad(d)}T${pad(h)}:${mi}:${sec || '00'}${off ? off.toUpperCase() : ''}`;
  }
  m = s.match(/^(\d{1,2})[-/.](\d{1,2}|[A-Za-z]{3})[-/.](\d{4})[ T](\d{1,2}):(\d{2})(?::(\d{2}))?$/);
  if (m) {
    const [, d, moRaw, y, h, mi, sec] = m;
    const mo = /^\d+$/.test(moRaw) ? Number(moRaw) : MONTHS[moRaw.toLowerCase()];
    if (!mo || mo > 12 || Number(d) > 31) return null;
    return `${y}-${pad(mo)}-${pad(d)}T${pad(h)}:${mi}:${sec || '00'}`;
  }
  return null;
}

function toNumber(v) {
  if (v == null) return null;
  const s = String(v).trim();
  if (!s || /^(na|n\/a|none|null|-|nan)$/i.test(s)) return null;
  const n = Number(s);
  return Number.isFinite(n) && n >= 0 ? n : null;
}

/**
 * Returns { rows: [{timestamp, pm25, pm10}], mark: 'start'|'end', columns, skipped, error }.
 * Timestamp column: timestamp / datetime / date / time / from date (window start) / to date (window end).
 */
export function parseReferenceCsv(text) {
  const lines = String(text || '').split(/\r?\n/).filter(l => l.trim());
  if (lines.length < 2) return { rows: [], error: 'Need a header row and at least one data row.' };
  const delim = [',', ';', '\t'].map(d => [d, lines[0].split(d).length]).sort((a, b) => b[1] - a[1])[0][0];
  const header = splitLine(lines[0], delim).map(h => h.toLowerCase().replace(/[^a-z0-9.]+/g, ' ').trim());

  const find = (re) => header.findIndex(h => re.test(h));
  let mark = 'start';
  let tsCol = find(/^(timestamp|date ?time|datetime|from date|from|start|period start|time)\b/);
  if (tsCol < 0) {
    tsCol = find(/^(to date|to|end|period end)\b/);
    if (tsCol >= 0) mark = 'end';
  }
  if (tsCol < 0) tsCol = find(/date|time/);
  const pm25Col = find(/^pm ?2[ .]?5\b|pm25/);
  const pm10Col = find(/^pm ?10\b|pm10/);

  if (tsCol < 0) return { rows: [], error: 'No timestamp column found (expected timestamp, datetime, date or "From Date").' };
  if (pm25Col < 0 && pm10Col < 0) return { rows: [], error: 'No PM2.5 or PM10 column found.' };

  const rows = [];
  let skipped = 0;
  for (const line of lines.slice(1)) {
    const cells = splitLine(line, delim);
    const ts = normaliseTimestamp(cells[tsCol]);
    const pm25 = pm25Col >= 0 ? toNumber(cells[pm25Col]) : null;
    const pm10 = pm10Col >= 0 ? toNumber(cells[pm10Col]) : null;
    if (!ts || (pm25 == null && pm10 == null)) { skipped++; continue; }
    rows.push({ timestamp: ts, pm25, pm10 });
  }
  return {
    rows, mark, skipped,
    columns: { timestamp: header[tsCol], pm25: pm25Col >= 0 ? header[pm25Col] : null, pm10: pm10Col >= 0 ? header[pm10Col] : null },
    error: rows.length < 3 ? 'Fewer than 3 usable rows after parsing.' : null,
  };
}
