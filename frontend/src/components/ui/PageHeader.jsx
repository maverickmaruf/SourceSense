/**
 * Page title row that sits on the background (no card), like a greeting line.
 * `actions` go to the right; they wrap under the title on narrow screens.
 */
export default function PageHeader({ eyebrow, title, description, badges, actions }) {
  return (
    <div className="ss-header flex items-end justify-between flex-wrap gap-4 pt-3 pb-1">
      <div className="min-w-0">
        {eyebrow && <div className="text-[12.5px] font-semibold text-violet-600 mb-1">{eyebrow}</div>}
        <div className="flex items-center gap-2.5 flex-wrap">
          <h1 className="text-[28px] leading-tight font-bold tracking-[-0.02em] text-slate-900 m-0">{title}</h1>
          {badges}
        </div>
        {description && <p className="text-[13.5px] text-slate-500 mt-1.5 mb-0 max-w-3xl leading-relaxed">{description}</p>}
      </div>
      {actions && <div className="flex items-center gap-2 flex-wrap">{actions}</div>}
    </div>
  );
}
