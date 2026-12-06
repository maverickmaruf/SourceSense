import { useMemo } from 'react';
import { ComposedChart, Area, Line, XAxis, YAxis, Tooltip, ResponsiveContainer, ReferenceLine, CartesianGrid } from 'recharts';
import { getAQIInfo } from '../utils/aqiColors';

// AQI in the last 30 minutes and the trend outlook for the next 30. AQI (not
// PM10) because each source raises a different pollutant: combustion mostly
// fine PM2.5, dust mostly PM10. The outlook is the worst of both trends.

const WINDOW_MIN = 30;

function Tip({ active, payload }) {
  if (!active || !payload?.length) return null;
  const p = payload[0].payload;
  const v = p.actual ?? p.outlook;
  const info = getAQIInfo(v);
  return (
    <div className="bg-white/95 backdrop-blur-xl px-3 py-2 rounded-xl border border-slate-200 shadow-lg text-[12px]">
      <div className="text-slate-500">{p.t === 0 ? 'Now' : p.t > 0 ? `In ${p.t} min (trend)` : `${-p.t} min ago`}</div>
      <div className="font-semibold" style={{ color: info.color }}>AQI {v} · {info.label}</div>
    </div>
  );
}

export default function AqiOutlookCard({ reading, readings = [] }) {
  const latestTs = reading?.timestamp ? new Date(reading.timestamp).getTime() : null;

  const data = useMemo(() => {
    if (!latestTs) return [];
    const past = readings
      .filter((r) => r.aqi != null && r.timestamp)
      .map((r) => ({ t: (new Date(r.timestamp).getTime() - latestTs) / 60000, actual: r.aqi }))
      .filter((p) => p.t >= -WINDOW_MIN && p.t <= 0)
      .sort((a, b) => a.t - b.t)
      .map((p) => ({ ...p, t: Math.round(p.t * 10) / 10 }));
    if (reading?.aqi != null && !past.some((p) => p.t === 0)) past.push({ t: 0, actual: reading.aqi });
    const out = [...past];
    const now = out.find((p) => p.t === 0);
    if (now) now.outlook = now.actual; // join the two lines at "now"
    [10, 20, 30].forEach((m) => {
      const v = reading?.[`forecast_aqi_${m}m`];
      if (v != null) out.push({ t: m, outlook: v });
    });
    return out;
  }, [readings, reading, latestTs]);

  const tiles = [10, 20, 30].map((m) => ({ m, v: reading?.[`forecast_aqi_${m}m`] }));
  const hasOutlook = tiles.some((x) => x.v != null);
  const now = reading?.aqi;
  const v30 = reading?.forecast_aqi_30m;
  const trend = now != null && v30 != null ? (v30 > now + 5 ? 'Rising' : v30 < now - 5 ? 'Easing' : 'Steady') : null;
  const maxY = Math.max(120, ...data.map((d) => d.actual ?? d.outlook ?? 0)) * 1.1;

  return (
    <>
      <div className="grid grid-cols-3 gap-2 text-center">
        {tiles.map(({ m, v }) => {
          const info = getAQIInfo(v);
          return (
            <div key={m} className="p-2 rounded-xl bg-slate-50/70 border border-slate-200/80">
              <div className="text-[11px] text-slate-500">+{m} min</div>
              <div className="text-[15px] font-bold tabular-nums mt-0.5" style={{ color: v != null ? info.color : '#94a3b8' }}>
                {v ?? '—'}
              </div>
              <div className="text-[10.5px] text-slate-400 truncate">{v != null ? info.label : 'AQI'}</div>
            </div>
          );
        })}
      </div>

      <div className="flex-1 min-h-[120px] -mx-1">
        {data.length > 1 ? (
          <ResponsiveContainer width="100%" height="100%">
            <ComposedChart data={data} margin={{ top: 6, right: 8, bottom: 0, left: -6 }}>
              <defs>
                <linearGradient id="aqiPast" x1="0" y1="0" x2="0" y2="1">
                  <stop offset="0%" stopColor="#7c3aed" stopOpacity={0.22} />
                  <stop offset="100%" stopColor="#7c3aed" stopOpacity={0} />
                </linearGradient>
              </defs>
              <CartesianGrid stroke="#e2e8f0" strokeDasharray="3 3" vertical={false} />
              <XAxis dataKey="t" type="number" domain={[-WINDOW_MIN, 30]} ticks={[-30, -15, 0, 15, 30]}
                tickFormatter={(t) => (t === 0 ? 'now' : t > 0 ? `+${t}m` : `${t}m`)}
                tick={{ fontSize: 10, fill: '#94a3b8' }} axisLine={false} tickLine={false} />
              <YAxis domain={[0, Math.ceil(maxY / 50) * 50]} tick={{ fontSize: 10, fill: '#94a3b8' }} axisLine={false} tickLine={false} width={34} />
              <ReferenceLine y={100} stroke="#d69e2e" strokeDasharray="4 4" strokeWidth={1}
                label={{ value: 'action at 101', position: 'insideTopLeft', fontSize: 9.5, fill: '#b7791f' }} />
              <ReferenceLine x={0} stroke="#cbd5e1" />
              <Tooltip content={<Tip />} />
              <Area dataKey="actual" type="monotone" stroke="#7c3aed" strokeWidth={2} fill="url(#aqiPast)" dot={false} connectNulls isAnimationActive={false} />
              <Line dataKey="outlook" type="monotone" stroke="#f43f5e" strokeWidth={2} strokeDasharray="5 4" dot={{ r: 3, fill: '#f43f5e', strokeWidth: 0 }} connectNulls isAnimationActive={false} />
            </ComposedChart>
          </ResponsiveContainer>
        ) : (
          <div className="h-full flex items-center justify-center text-[12px] text-slate-400">Collecting readings for the trend</div>
        )}
      </div>

      <div className="flex items-center justify-between text-[11.5px] text-slate-500 border-t border-slate-200/60 pt-2">
        <span className="flex items-center gap-3">
          <span className="flex items-center gap-1.5"><span className="w-3 h-0.5 rounded bg-violet-600" /> Measured</span>
          <span className="flex items-center gap-1.5"><span className="w-3 border-t-2 border-dashed border-rose-500" /> Outlook</span>
        </span>
        <span className={`font-semibold ${trend === 'Rising' ? 'text-rose-600' : trend ? 'text-emerald-600' : 'text-slate-400'}`}>
          {hasOutlook ? trend : 'No outlook yet'}
        </span>
      </div>
    </>
  );
}
