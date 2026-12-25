import { useEffect, useState } from 'react';
import { Braces, Clock, Gauge, MapPin, Search, Send } from 'lucide-react';
import { api } from '../utils/api';
import { sourceLabel } from '../utils/format';

// The message built the last time an action ran for this node: where,
// when, which source, how intense, how strongly to act and who it is for. It is the stored message itself
// (GET /api/v1/external/latest/{node}), never an example made up here.

const num = (v, d = 0) => (v == null ? '—' : Number(v).toFixed(d));

const LEVEL_BADGE = { Low: 'tech-badge-cyber', Medium: 'tech-badge-warning', High: 'tech-badge-critical', Critical: 'tech-badge-critical' };

function deliveryText(delivery) {
  if (!delivery || delivery === 'logged_only') return { text: 'Not sent: no API address saved, logged only', badge: 'tech-badge-muted' };
  if (delivery === 'webhook_queued') return { text: 'Sending to the connected API', badge: 'tech-badge-cyber' };
  const code = delivery.replace('webhook ', '');
  return /^2\d\d$/.test(code)
    ? { text: `Delivered to the connected API (${code})`, badge: 'tech-badge-clean' }
    : { text: `Delivery failed (${code})`, badge: 'tech-badge-critical' };
}

function Field({ icon: Icon, label, value, detail }) {
  return (
    <div className="p-2.5 rounded-2xl bg-white/55 border border-white/90 min-w-0">
      <div className="flex items-center gap-1.5 text-[11px] text-slate-500"><Icon size={12} />{label}</div>
      <div className="text-[13.5px] font-semibold text-slate-900 mt-0.5 break-words">{value}</div>
      <div className="text-[11.5px] text-slate-500 leading-snug">{detail}</div>
    </div>
  );
}

export default function ActionDataCard({ nodeId, offline = false }) {
  const [latest, setLatest] = useState({ nodeId: null, data: null });
  const [showJson, setShowJson] = useState(false);

  useEffect(() => {
    if (!nodeId || offline) return undefined;
    let alive = true;
    const load = () => api.getLatestAction(nodeId)
      .then((data) => alive && setLatest({ nodeId, data })).catch(() => {});
    load();
    const t = setInterval(load, 3000);
    return () => { alive = false; clearInterval(t); };
  }, [nodeId, offline]);

  const data = latest.nodeId === nodeId ? latest.data : null;
  const p = data?.payload;
  const delivery = deliveryText(data?.delivery);

  return (
    <div className="tech-card p-4 md:min-h-[186px]">
      <div className="flex items-center justify-between gap-3 flex-wrap">
        <div className="flex items-center gap-2 min-w-0">
          <Send size={15} className="text-violet-600 shrink-0" />
          <span className="text-[14px] font-semibold text-slate-900">Action data for the APIs</span>
          {p && <span className="text-[12px] text-slate-500">{data.ended_at ? 'last action, ended' : 'action running'}{p.node.simulated ? ' · simulated node' : ''}</span>}
        </div>
        {p && (
          <div className="flex items-center gap-2 flex-wrap">
            <span className={`tech-badge ${delivery.badge}`}>{delivery.text}</span>
            <button type="button" className="tech-btn" aria-expanded={showJson} onClick={() => setShowJson((v) => !v)}>
              <Braces size={13} />{showJson ? 'Hide JSON' : 'Show JSON'}
            </button>
          </div>
        )}
      </div>

      {!p ? (
        <p className="text-[13px] text-slate-500 m-0 mt-3">
          {offline ? '' : 'No action has run on this node since the server started. The data appears here when one does.'}
        </p>
      ) : (
        <>
          <div className="mt-3 grid grid-cols-1 sm:grid-cols-2 lg:grid-cols-4 gap-2">
            <Field icon={MapPin} label="Where" value={`${num(p.where.lat, 4)}, ${num(p.where.lon, 4)}`}
              detail={`Fixed ${p.where.radius_m} m radius around ${p.node.name}`} />
            <Field icon={Clock} label="When" value={p.when.local || p.when.utc} detail={p.when.timezone} />
            <Field icon={Search} label="Source" value={sourceLabel(p.pollution_class)}
              detail={p.classifier_confidence != null ? `${num(p.classifier_confidence * 100)}% confidence` : ''} />
            <Field icon={Gauge} label="How intense" value={`AQI ${num(p.intensity.aqi)} · ${p.intensity.level || '—'}`}
              detail={`PM2.5 ${num(p.intensity.pm2_5_ug_m3)} · PM10 ${num(p.intensity.pm10_ug_m3)} µg/m³ · ${
                !p.intensity.trend || p.intensity.trend === 'unknown' ? 'trend not known yet' : p.intensity.trend}`} />
          </div>
          <div className="mt-2 grid grid-cols-1 lg:grid-cols-4 gap-2">
            <div className="p-2.5 rounded-2xl bg-white/55 border border-white/90 min-w-0">
              <div className="text-[11px] text-slate-500">Suggested intensity of action</div>
              <div className="mt-1"><span className={`tech-badge ${LEVEL_BADGE[p.suggested_intensity?.level] || 'tech-badge-muted'}`}>{p.suggested_intensity?.level || '—'}</span></div>
              <div className="text-[11.5px] text-slate-500 leading-snug mt-1">{p.suggested_intensity?.reason}</div>
            </div>
            <div className="lg:col-span-3 p-2.5 rounded-2xl bg-white/55 border border-white/90 min-w-0">
              <div className="text-[11px] text-slate-500">Where to send ({p.send_to.length})</div>
              <ul className="m-0 mt-1 p-0 list-none grid grid-cols-1 md:grid-cols-2 gap-x-5 gap-y-1.5">
                {p.send_to.map((t) => (
                  <li key={t.target} className="text-[12px] leading-snug">
                    <span className="font-semibold text-slate-900">{t.target}</span> <span className="text-slate-600">{t.message}</span>
                  </li>
                ))}
              </ul>
            </div>
          </div>
          {showJson && (
            <pre className="mt-3 mb-0 p-3 rounded-2xl bg-slate-900 text-slate-100 text-[11.5px] leading-relaxed overflow-auto max-h-[360px]">
              {JSON.stringify(p, null, 2)}
            </pre>
          )}
        </>
      )}
    </div>
  );
}
