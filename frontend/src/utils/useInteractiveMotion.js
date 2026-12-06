import { useEffect } from 'react';

// Site-wide motion, set up once:
// 1. A soft light follows the pointer across whichever card it is over.
// 2. Cards below the fold rise into place as they scroll into view.
// 3. Buttons press in slightly (CSS only, see index.css).
// Everything is skipped when the user asks the OS for reduced motion.
export default function useInteractiveMotion() {
  useEffect(() => {
    if (window.matchMedia?.('(prefers-reduced-motion: reduce)').matches) return undefined;

    // 1. Pointer spotlight. One listener for the whole page, at most one update per frame.
    let frame = 0;
    let last = null;
    const onMove = (e) => {
      last = e;
      if (frame) return;
      frame = requestAnimationFrame(() => {
        frame = 0;
        const card = last.target instanceof Element ? last.target.closest('.tech-card') : null;
        if (!card) return;
        const r = card.getBoundingClientRect();
        card.style.setProperty('--mx', `${last.clientX - r.left}px`);
        card.style.setProperty('--my', `${last.clientY - r.top}px`);
      });
    };
    document.addEventListener('pointermove', onMove, { passive: true });

    // 2. Scroll reveal. Only cards that start below the viewport are hidden, so
    // nothing visible ever blinks out.
    const io = new IntersectionObserver((entries) => {
      entries.forEach((en) => {
        if (!en.isIntersecting) return;
        const el = en.target;
        io.unobserve(el);
        el.classList.add('ss-in');
        // Hand the card back to its normal hover styles once it has settled.
        setTimeout(() => el.classList.remove('ss-reveal', 'ss-in'), 800);
      });
    }, { threshold: 0 });

    const seen = new WeakSet();
    const scan = () => {
      document.querySelectorAll('.tech-card').forEach((el) => {
        if (seen.has(el)) return;
        seen.add(el);
        if (el.getBoundingClientRect().top > window.innerHeight * 0.96) {
          el.classList.add('ss-reveal');
          io.observe(el);
        }
      });
    };
    scan();
    let queued = false;
    const mo = new MutationObserver(() => {
      if (queued) return;
      queued = true;
      requestAnimationFrame(() => { queued = false; scan(); });
    });
    mo.observe(document.body, { childList: true, subtree: true });

    return () => {
      document.removeEventListener('pointermove', onMove);
      cancelAnimationFrame(frame);
      io.disconnect();
      mo.disconnect();
    };
  }, []);
}
