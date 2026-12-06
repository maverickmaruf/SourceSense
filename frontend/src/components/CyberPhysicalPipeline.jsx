import React from 'react';
import { ArrowRight, Cpu, Eye, ShieldCheck, Zap, TrendingUp, Radio } from 'lucide-react';

export default function CyberPhysicalPipeline({
  reading,
  selectedNode,
  intervalLabel = '—',
}) {
  if (!reading) return null;

  const trustScore = reading.sensor_trust_score != null ? Number(reading.sensor_trust_score).toFixed(1) : null;
  const label = reading.classifier_label ? reading.classifier_label.replace(/_/g, ' ') : 'monitoring';
  const confidence = reading.classifier_confidence != null ? (reading.classifier_confidence * 100).toFixed(0) : '—';
  const isRelayOn = !!reading.relay_state;
  const forecastTrend = (reading.forecast_30m != null && reading.pm10_corrected != null)
    ? (reading.forecast_30m - reading.pm10_corrected).toFixed(1)
    : null;
  const actionName = reading.action_type ? reading.action_type.replace(/_/g, ' ') : null;

  const steps = [
    {
      id: 'step-1',
      num: '01',
      title: 'Sense & calibrate',
      icon: Eye,
      status: 'Verified',
      statusColor: 'text-emerald-700 bg-emerald-50/90 border-emerald-200/90',
      metric: trustScore != null ? `Trust ${trustScore}%` : 'Trust —',
      detail: reading.humidity_percent != null ? `RH ${reading.humidity_percent}% corrected` : 'RH not reported',
      accent: 'border-emerald-500/20',
      isActive: true,
    },
    {
      id: 'step-2',
      num: '02',
      title: 'Source classifier',
      icon: Cpu,
      status: label.charAt(0).toUpperCase() + label.slice(1),
      statusColor: isRelayOn ? 'text-amber-700 bg-amber-50/90 border-amber-200/90' : 'text-violet-700 bg-violet-50/90 border-violet-200/90',
      metric: `Conf ${confidence}%`,
      detail: 'PM ratio + 3 MQ channels',
      accent: 'border-violet-500/20',
      isActive: true,
    },
    {
      id: 'step-3',
      num: '03',
      title: '30-min forecast',
      icon: TrendingUp,
      status: forecastTrend == null ? 'No forecast' : Number(forecastTrend) > 0 ? `+${forecastTrend} µg` : `${forecastTrend} µg`,
      statusColor: forecastTrend != null && Number(forecastTrend) > 0 ? 'text-rose-700 bg-rose-50/90 border-rose-200/90' : 'text-emerald-700 bg-emerald-50/90 border-emerald-200/90',
      metric: `Target ${reading.forecast_30m ? Math.round(reading.forecast_30m) : '—'} µg`,
      detail: 'Short-term trend extrapolation',
      accent: 'border-indigo-500/20',
      isActive: true,
    },
    {
      id: 'step-4',
      num: '04',
      title: 'Action playbook',
      icon: ShieldCheck,
      status: (selectedNode?.control_mode || 'AUTONOMOUS').charAt(0) + (selectedNode?.control_mode || 'AUTONOMOUS').slice(1).toLowerCase(),
      statusColor: 'text-indigo-700 bg-indigo-50/90 border-indigo-200/90',
      metric: isRelayOn ? (actionName || 'Action dispatched') : 'No action needed',
      detail: reading.action_reason ? (reading.action_reason.length > 26 ? reading.action_reason.slice(0, 26) + '…' : reading.action_reason) : 'Below action thresholds',
      accent: 'border-purple-500/20',
      isActive: true,
    },
    {
      id: 'step-5',
      num: '05',
      title: 'Cloud dispatch',
      icon: Zap,
      status: isRelayOn ? 'Dispatched' : 'Standby',
      statusColor: isRelayOn ? 'text-rose-700 bg-rose-100/90 border-rose-300 font-bold' : 'text-slate-600 bg-slate-100/80 border-slate-200',
      metric: isRelayOn ? 'Logged for response' : 'Nothing to send',
      detail: isRelayOn ? 'Advisory sent to log' : 'Air below thresholds',
      accent: isRelayOn ? 'border-rose-500/40' : 'border-slate-300/30',
      isActive: isRelayOn,
    },
  ];

  return (
    <div className="w-full bg-white/75 backdrop-blur-xl border border-slate-200/80 rounded-2xl p-3.5 shadow-[0_8px_30px_rgb(0,0,0,0.04)] mb-4 transition-all">
      {/* Pipeline Header Ribbon */}
      <div className="flex items-center justify-between mb-3 px-1">
        <div className="flex items-center gap-2">
          <div className="relative flex h-2.5 w-2.5">
            <span className="animate-ping absolute inline-flex h-full w-full rounded-full bg-violet-400 opacity-75"></span>
            <span className="relative inline-flex rounded-full h-2.5 w-2.5 bg-violet-600 shadow-sm shadow-violet-500/50"></span>
          </div>
          <span className="text-[11px] font-extrabold tracking-wider uppercase text-slate-800">
            Sense → classify → act
          </span>
        </div>
        <div className="flex items-center gap-2.5 text-[10.5px] text-slate-500 font-mono">
          <span className="flex items-center gap-1">
            <Radio size={11} className="text-violet-600" />
            <span>Every {intervalLabel}</span>
          </span>
          <span className="text-slate-300">|</span>
          <span className="text-emerald-600 font-bold flex items-center gap-1">
            <span className="w-1.5 h-1.5 rounded-full bg-emerald-500" />
            Cloud decides, node senses
          </span>
        </div>
      </div>

      {/* 5-Stage Interactive Glass Chambers */}
      <div className="grid grid-cols-1 md:grid-cols-5 gap-2.5 relative">
        {steps.map((step, idx) => {
          const Icon = step.icon;
          const isActuating = step.id === 'step-5' && isRelayOn;
          return (
            <div
              key={step.id}
              className={`relative p-3 rounded-xl border backdrop-blur-md transition-all duration-300 ${
                isActuating
                  ? 'bg-gradient-to-b from-rose-50/80 to-white/90 border-rose-300/90 shadow-md shadow-rose-500/10 ring-1 ring-rose-500/20'
                  : 'bg-slate-50/60 hover:bg-white/80 border-slate-200/80 hover:border-slate-300 shadow-sm'
              }`}
            >
              {/* Top Row: Number, Title, Icon */}
              <div className="flex items-center justify-between mb-2">
                <div className="flex items-center gap-1.5">
                  <span className="font-mono text-[10px] font-extrabold text-slate-400/90">{step.num}</span>
                  <span className="text-[9.5px] font-bold tracking-wide text-slate-700 uppercase">{step.title}</span>
                </div>
                <div className={`w-6 h-6 rounded-lg flex items-center justify-center ${
                  isActuating ? 'bg-rose-100 text-rose-600' : 'bg-violet-50 text-violet-600'
                }`}>
                  <Icon size={13} className={isActuating ? 'animate-pulse' : ''} />
                </div>
              </div>

              {/* Middle Row: Status Pill & Key Metric */}
              <div className="flex items-center justify-between mb-1.5 gap-1">
                <span className={`text-[9.5px] font-bold px-1.5 py-0.5 rounded-md border uppercase tracking-wider backdrop-blur-sm truncate max-w-[110px] ${step.statusColor}`}>
                  {step.status}
                </span>
                <span className="font-mono text-[11px] font-extrabold text-slate-900 shrink-0">{step.metric}</span>
              </div>

              {/* Bottom Row: Detail Microtext */}
              <div className="text-[10px] text-slate-500 font-medium truncate">
                {step.detail}
              </div>

              {/* Connecting Flow Arrow */}
              {idx < steps.length - 1 && (
                <div className="hidden md:flex absolute -right-2 top-1/2 -translate-y-1/2 z-10 w-4 h-4 rounded-full bg-white/90 border border-slate-200/90 items-center justify-center text-slate-400 shadow-sm pointer-events-none">
                  <ArrowRight size={10} />
                </div>
              )}
            </div>
          );
        })}
      </div>
    </div>
  );
}
