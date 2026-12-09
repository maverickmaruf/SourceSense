import { useState, useEffect, useLayoutEffect, useRef } from 'react';
import { NavLink, useLocation } from 'react-router-dom';
import {
  Activity,
  Layers,
  FileText,
  Sliders,
  Radio,
  Zap,
  Clock,
  Settings2,
  BookOpen,
  Network,
} from 'lucide-react';

// Last position of the active-tab pill. Each page mounts its own navbar, so remembering
// where the pill was lets it glide from the old tab to the new one after navigation.
let lastPill = null;

function useSlidingPill(navRef, pathname) {
  const [pill, setPill] = useState(lastPill ? { ...lastPill, animate: false } : null);
  useLayoutEffect(() => {
    const measure = (animate) => {
      const nav = navRef.current;
      const el = nav?.querySelector('[aria-current="page"]');
      if (!nav || !el) { setPill(null); return; }
      const next = { left: el.offsetLeft, width: el.offsetWidth, top: el.offsetTop, height: el.offsetHeight };
      lastPill = next;
      setPill({ ...next, animate });
    };
    // First frame shows the pill where it was on the previous page; the next frame glides it.
    const id = requestAnimationFrame(() => measure(true));
    const onResize = () => measure(false);
    window.addEventListener('resize', onResize);
    return () => { cancelAnimationFrame(id); window.removeEventListener('resize', onResize); };
  }, [navRef, pathname]);
  return pill;
}

export default function AppNavbar({
  wsConnected = true,
  activeRelaysCount = 0
}) {
  const location = useLocation();
  const [timeStr, setTimeStr] = useState('');
  const navRef = useRef(null);
  const pill = useSlidingPill(navRef, location.pathname);

  useEffect(() => {
    const updateTime = () => {
      const now = new Date();
      setTimeStr(now.toLocaleTimeString('en-US', { hour12: false, hour: '2-digit', minute: '2-digit', second: '2-digit' }));
    };
    updateTime();
    const timer = setInterval(updateTime, 1000);
    return () => clearInterval(timer);
  }, []);

  const navItems = [
    { path: '/', label: 'Overview', icon: Activity },
    { path: '/nodes', label: 'Nodes', icon: Layers },
    { path: '/events', label: 'Actions log', icon: FileText },
    { path: '/judge', label: 'Simulation', icon: Sliders },
    { path: '/settings', label: 'Settings', icon: Settings2 },
  ];

  return (
    <header className="w-full sticky top-0 z-50 px-3 pt-3">
      <div className="max-w-[1780px] mx-auto px-4 py-2.5 flex items-center justify-between flex-wrap gap-3 rounded-[28px] bg-white/55 backdrop-blur-2xl border border-white/80 shadow-[0_10px_40px_-14px_rgba(76,59,140,0.25)]">
        {/* Brand */}
        <div className="flex items-center gap-3">
          <div className="w-10 h-10 rounded-2xl bg-gradient-to-br from-[#a78bfa] via-[#7c5cff] to-[#6a4ce2] flex items-center justify-center shadow-lg shadow-violet-500/30 transition-transform duration-500 hover:rotate-12">
            <Radio className="text-white" size={18} />
          </div>
          <div>
            <div className="font-extrabold text-[16px] tracking-tight text-slate-900 leading-tight">SourceSense</div>
            <p className="text-[11px] text-slate-500 font-medium m-0 hidden 2xl:block">Source-aware air quality monitoring and response</p>
          </div>
        </div>

        {/* Pill navigation with a sliding active indicator */}
        <nav ref={navRef} className="relative flex items-center gap-0.5 bg-white/40 backdrop-blur-md p-1 rounded-full border border-white/80 shadow-[inset_0_1px_2px_rgba(76,59,140,0.06)] flex-wrap">
          {pill && (
            <span
              aria-hidden="true"
              className="absolute rounded-full bg-white shadow-[0_6px_18px_-6px_rgba(76,59,140,0.35)]"
              style={{
                left: pill.left, top: pill.top, width: pill.width, height: pill.height,
                transition: pill.animate ? 'left 0.55s cubic-bezier(0.16,1,0.3,1), width 0.55s cubic-bezier(0.16,1,0.3,1), top 0.3s ease' : 'none',
              }}
            />
          )}
          {navItems.map((item) => {
            const Icon = item.icon;
            const isActive = location.pathname === item.path;
            return (
              <NavLink
                key={item.path}
                to={item.path}
                className={`relative z-10 flex items-center gap-2 px-4 py-2 rounded-full text-[12.5px] font-semibold transition-colors duration-300 ${isActive
                    ? 'text-slate-900'
                    : 'text-slate-500 hover:text-slate-900'
                  }`}
              >
                <Icon size={14} className={`transition-colors duration-300 ${isActive ? 'text-violet-600' : 'text-slate-400'}`} />
                <span>{item.label}</span>
                {item.badge && (
                  <span className="text-[8.5px] font-extrabold px-1.5 py-0.2 rounded-full bg-violet-600 text-white tracking-wider shadow-sm">
                    {item.badge}
                  </span>
                )}
              </NavLink>
            );
          })}
          <a
            href="/projects.html"
            className="relative z-10 flex items-center gap-2 px-4 py-2 rounded-full text-[12.5px] font-semibold text-slate-500 hover:text-slate-900 transition-colors duration-300"
            title="How SourceSense works, and answers to judge questions"
          >
            <BookOpen size={14} className="text-slate-400" />
            <span>How it works</span>
          </a>
          <a
            href="/system.html"
            className="relative z-10 flex items-center gap-2 px-4 py-2 rounded-full text-[12.5px] font-semibold text-slate-500 hover:text-slate-900 transition-colors duration-300"
            title="Complete description of the whole system: hardware, pipeline, AI, actions, API, security"
          >
            <Network size={14} className="text-slate-400" />
            <span>Full system</span>
          </a>
        </nav>

        {/* Status: connection, dispatched actions, local time */}
        <div className="flex items-center gap-1 pl-1.5 pr-1 py-1 rounded-full bg-white/60 border border-white/80 text-[12px] shadow-sm">
          <span className="flex items-center gap-1.5 px-2" title={wsConnected ? 'This page has a live connection to the server (node status is shown per node)' : 'This page is not connected to the server'}>
            <span className="relative flex h-2 w-2">
              {wsConnected && <span className="animate-ping absolute inline-flex h-full w-full rounded-full bg-emerald-400 opacity-75" />}
              <span className={`relative inline-flex rounded-full h-2 w-2 ${wsConnected ? 'bg-emerald-500' : 'bg-rose-500'}`} />
            </span>
            <span className="font-semibold text-slate-700">{wsConnected ? 'Server live' : 'Server offline'}</span>
          </span>
          <span className="w-px h-4 bg-slate-200" />
          <span className={`flex items-center gap-1.5 px-2 ${activeRelaysCount > 0 ? 'text-rose-600' : 'text-slate-500'}`}
            title="Nodes with a cloud action dispatched now">
            <Zap size={13} />
            <span className="font-semibold tabular-nums">{activeRelaysCount}</span>
            <span className="hidden xl:inline">{activeRelaysCount === 1 ? 'action' : 'actions'}</span>
          </span>
          <span className="w-px h-4 bg-slate-200 hidden lg:block" />
          <span className="hidden lg:flex items-center gap-1.5 px-2 text-slate-500 tabular-nums">
            <Clock size={13} /> {timeStr || '00:00:00'}
          </span>
        </div>
      </div>
    </header>
  );
}
