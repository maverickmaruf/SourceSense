import { useEffect, useState } from 'react';
import { BadgeCheck, FlaskConical, ShieldQuestion } from 'lucide-react';
import { api } from '../utils/api';

const pct = (v) => (v == null ? '—' : `${(v * 100).toFixed(1)}%`);

function ConfusionMatrix({ labels, matrix }) {
  const rowTotals = matrix.map(r => r.reduce((a, b) => a + b, 0));
  return (
    <div className="overflow-auto">
      <table className="text-[10.5px] font-mono border-collapse">
        <thead>
          <tr>
            <th className="px-2 py-1 text-left text-slate-500 font-normal">true ↓ / predicted →</th>
            {labels.map(l => <th key={l} className="px-2 py-1 text-slate-600 font-semibold whitespace-nowrap">{l}</th>)}
            <th className="px-2 py-1 text-slate-500 font-normal">n</th>
          </tr>
        </thead>
        <tbody>
          {matrix.map((row, i) => (
            <tr key={labels[i]}>
              <td className="px-2 py-1 text-slate-600 font-semibold whitespace-nowrap">{labels[i]}</td>
              {row.map((v, j) => {
                const share = rowTotals[i] ? v / rowTotals[i] : 0;
                const diag = i === j;
                const bg = diag ? `rgba(16,185,129,${0.1 + share * 0.6})` : share > 0 ? `rgba(244,63,94,${0.08 + share * 0.6})` : 'transparent';
                return (
                  <td key={j} className="px-2 py-1 text-center border border-slate-100" style={{ background: bg }}
                    title={`${v} of ${rowTotals[i]} readings`}>
                    {rowTotals[i] ? `${Math.round(share * 100)}%` : '—'}
                    <div className="text-[9px] text-slate-500">{v}</div>
                  </td>
                );
              })}
              <td className="px-2 py-1 text-slate-500 text-center">{rowTotals[i]}</td>
            </tr>
          ))}
        </tbody>
      </table>
    </div>
  );
}

/**
 * Shows what the deployed source classifier was trained on and how it was validated.
 * With nodeId: that node's own model when it has one (its readings use it).
 */
export default function ModelCardPanel({ nodeId }) {
  const [card, setCard] = useState(null);
  const [error, setError] = useState(null);

  useEffect(() => {
    api.getModelCard(nodeId).then(setCard).catch(e => setError(e.message));
  }, [nodeId]);

  if (error) return <div className="glass-card p-4 text-xs text-rose-700">Model card unavailable: {error}</div>;
  if (!card) return <div className="glass-card p-4 text-xs text-slate-500">Loading model card…</div>;

  const ev = card.evaluation;
  const validated = card.status === 'validated' && ev;
  const m = ev?.model;
  const b = ev?.baseline_majority_class;
  // Reference-data model: evaluated on held-out generated rows, not on node recordings.
  const refData = card.training_data === 'public_open_data_and_real_dhaka_pm';
  const unvalidatedText = refData ? 'Unvalidated in the field · public + real Dhaka data' : 'Unvalidated · training data unknown';

  return (
    <div className="glass-card p-4 space-y-3">
      <div className="flex items-center gap-2 flex-wrap">
        {validated ? <BadgeCheck size={16} className="text-emerald-600" /> : <ShieldQuestion size={16} className="text-amber-600" />}
        <h3 className="text-sm font-bold text-slate-800">
          Source classifier · model card{card.node_ids?.length ? ` · node ${card.node_ids.join(', ')}` : ''}
        </h3>
        <span className={`text-[10px] font-mono px-2 py-0.5 rounded-full border ${validated
          ? 'border-emerald-300 bg-emerald-50 text-emerald-800' : 'border-amber-300 bg-amber-50 text-amber-800'}`}>
          {validated ? 'Validated on held-out sessions' : card.status === 'insufficient_data' ? 'Not enough real data yet' : unvalidatedText}
        </span>
        <span className="text-[10px] font-mono text-slate-500">version {card.model_version}</span>
      </div>

      {card.training_data_summary && <p className="text-xs text-slate-700">{card.training_data_summary}</p>}
      <p className="text-xs text-slate-600">{card.message}</p>

      {!validated && refData && ev && (
        <>
          <div className="grid grid-cols-3 gap-2">
            {[
              ['Held-out accuracy', pct(ev.accuracy)],
              ['Macro F1', ev.macro_f1?.toFixed(3)],
              ['Coverage', pct(ev.coverage_at_threshold)],
            ].map(([label, val]) => (
              <div key={label} className="rounded-xl border border-slate-200 bg-white/70 p-2.5">
                <div className="text-[10px] uppercase tracking-wide text-slate-500">{label}</div>
                <div className="text-lg font-bold font-mono text-slate-800">{val}</div>
              </div>
            ))}
          </div>
          <div className="text-[10.5px] text-slate-500">Test set: {ev.test_set}. Not a field accuracy.</div>
          <ConfusionMatrix labels={ev.confusion_matrix.labels} matrix={ev.confusion_matrix.rows_true_cols_pred} />
        </>
      )}

      {!validated && (
        <div className="flex items-start gap-2 text-[11px] text-slate-600 bg-slate-50 border border-slate-200 rounded-lg p-3">
          <FlaskConical size={14} className="mt-0.5 text-slate-500 shrink-0" />
          <span>
            Source labels shown on the dashboard come from this model and should be read as signature matches, not verified detections.
            Labelled sessions recorded from the physical node will replace this with a held-out evaluation.
          </span>
        </div>
      )}

      {validated && (
        <>
          <div className="grid grid-cols-2 md:grid-cols-4 gap-2">
            {[
              ['Macro F1', m.macro_f1?.toFixed(3), m.macro_f1_ci95 ? `95% CI ${m.macro_f1_ci95[0].toFixed(2)}–${m.macro_f1_ci95[1].toFixed(2)}` : null, b?.macro_f1?.toFixed(3)],
              ['Session accuracy', pct(m.session_accuracy), 'majority vote per session', pct(b?.session_accuracy)],
              ['Reading accuracy', pct(m.accuracy), null, pct(b?.accuracy)],
              ['Coverage', pct(m.coverage), `abstains below ${card.abstain_threshold}`, null],
            ].map(([label, val, sub, base]) => (
              <div key={label} className="rounded-xl border border-slate-200 bg-white/70 p-2.5">
                <div className="text-[10px] uppercase tracking-wide text-slate-500">{label}</div>
                <div className="text-lg font-bold font-mono text-slate-800">{val}</div>
                {sub && <div className="text-[10px] text-slate-500">{sub}</div>}
                {base && <div className="text-[10px] text-slate-400">baseline {base}</div>}
              </div>
            ))}
          </div>
          <div className="text-[10.5px] text-slate-500">
            Test set: {card.test.sessions} sessions ({card.test.readings} readings), held out from the {card.train.sessions} training sessions
            {card.train.augmented_rows ? ` (plus ${card.train.augmented_rows} augmented training-only rows)` : ''}.
            {card.served_model ? ` ${card.served_model}` : ''}
            Data {card.date_range?.[0]?.slice(0, 10)} to {card.date_range?.[1]?.slice(0, 10)}.
          </div>
          <ConfusionMatrix labels={ev.confusion_matrix.labels} matrix={ev.confusion_matrix.rows_true_cols_pred} />
        </>
      )}

      {card.class_status && (
        <div className="flex flex-wrap gap-1.5">
          {Object.entries(card.class_status).map(([l, s]) => (
            <span key={l} title={s.reason || ''} className={`text-[10px] font-mono px-2 py-0.5 rounded-full border ${s.evaluated
              ? 'border-emerald-300 bg-emerald-50 text-emerald-800' : 'border-slate-200 bg-slate-50 text-slate-500'}`}>
              {l}: {s.sessions} session{s.sessions === 1 ? '' : 's'}{s.evaluated ? (s.method === 'time_block' ? ' · tested on last block' : '') : ' · not evaluated'}
            </span>
          ))}
        </div>
      )}
    </div>
  );
}
