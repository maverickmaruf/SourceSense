import React, { useState } from 'react';
import {
  Wind,
  Thermometer,
  Droplets,
  AlertTriangle,
  Battery,
  Sun,
  Cpu,
  Radio,
  List,
  Activity,
  Pause,
  Play
} from 'lucide-react';
import QualityFlagBadge from './QualityFlagBadge';

function PMBar({ label, value, maxVal, color, spikeThreshold }) {
  const pct = value != null ? Math.min((value / maxVal) * 100, 100) : 0;
  const isSpiking = value != null && spikeThreshold != null && value > spikeThreshold;
  return (
    <div className="mb-2">
      <div className="flex justify-between items-center mb-1">
        <span className="text-[10.5px] text-slate-500 font-medium">{label}</span>
        <span className={`text-[11px] font-mono font-bold ${isSpiking ? 'text-rose-600' : 'text-slate-800'}`}>
          {value != null ? `${Number(value).toFixed(1)} µg/m³` : '—'}
          {isSpiking && <span className="ml-1 text-[9px] text-rose-600 bg-rose-50 px-1 py-0.2 rounded border border-rose-200">Spike</span>}
        </span>
      </div>
      <div className="h-1.5 rounded-full bg-slate-200/70 overflow-hidden">
        <div
          style={{
            width: `${pct}%`,
            background: isSpiking
              ? 'linear-gradient(90deg, #f97316, #ef4444)'
              : `linear-gradient(90deg, ${color}99, ${color})`,
          }}
          className="h-full rounded-full transition-all duration-500"
        />
      </div>
    </div>
  );
}

function MQRow({ label, value, warningAbove, color }) {
  const isHigh = value != null && warningAbove != null && value > warningAbove;
  return (
    <div className="flex justify-between items-center py-1 border-b border-slate-100/80">
      <span className="text-[10px] text-slate-500 font-mono font-medium">{label}</span>
      <span className={`text-[10.5px] font-mono font-bold flex items-center gap-1 ${isHigh ? color : 'text-slate-800'}`}>
        {isHigh && <AlertTriangle size={10} className="text-amber-500" />}
        {value != null ? Number(value).toFixed(0) : '—'}
      </span>
    </div>
  );
}

export default function LiveReadingsCard({
  reading,
  readings = [],
  isPhysicalNode = false,
  selectedNode = null
}) {
  // Extra view mode state is only exposed when viewing the physical ESP32 node
  const [viewMode, setViewMode] = useState('array'); // 'array' | 'stream' | 'esp32'
  const [streamPaused, setStreamPaused] = useState(false);
  const [frozenStream, setFrozenStream] = useState([]);

  const activeView = isPhysicalNode ? viewMode : 'array';

  if (!reading) {
    return (
      <div className="tech-card p-6 flex flex-col items-center justify-center gap-2 min-h-[180px] bg-white/75 backdrop-blur-xl border border-slate-200/80 rounded-2xl">
        <span className="text-slate-400 font-mono text-xs">Waiting for telemetry packets...</span>
        {isPhysicalNode && (
          <span className="text-[10px] font-mono text-emerald-700 bg-emerald-50 px-2 py-0.5 rounded border border-emerald-200">
            Physical Node Continuous 5s Stream Ready
          </span>
        )}
      </div>
    );
  }

  const flags = reading.quality_flags || {};
  const pm10Failed = flags.pm10 === 'failed_read';
  const humidityGlitch = flags.humidity === 'sensor_glitch';
  const pm1Warming = flags.pm_dual === 'possible_warmup';
  const pm1Below = flags.pm_dual === 'below_detection';

  // Determine spike reason for AQI
  const pm25SI = reading.aqi_pm25_subindex;
  const pm10SI = reading.aqi_pm10_subindex;
  const pm25Driving = pm25SI != null && pm10SI != null && pm25SI >= pm10SI;
  const pm10Driving = pm25SI != null && pm10SI != null && pm10SI > pm25SI;

  let spikeReason = null;
  if (reading.aqi >= 200) {
    if (pm25Driving) spikeReason = `PM2.5 sub-index (${pm25SI}) is driving AQI to ${reading.aqi_category} level`;
    else if (pm10Driving) spikeReason = `PM10 sub-index (${pm10SI}) is driving AQI to ${reading.aqi_category} level`;
  }

  const hasMQData = reading.mq2 != null || reading.mq7 != null || reading.mq135 != null;
  const hasLegacyMQ = reading.mq4 != null || reading.mq6 != null || reading.mq8 != null || reading.mq131 != null;

  const streamReadings = (readings && readings.length > 0 ? readings : [reading]).slice(0, 25);

  const esp32Channels = [
    { pin: 'GPIO 34 (ADC1)', sensor: 'MQ-2', target: 'Smoke / LPG / Combustibles', val: reading.mq2, warn: 400 },
    { pin: 'GPIO 35 (ADC1)', sensor: 'MQ-7', target: 'Carbon Monoxide (CO)', val: reading.mq7, warn: 300 },
    { pin: 'GPIO 32 (ADC1)', sensor: 'MQ-135', target: 'VOCs / NH3 / Air Quality', val: reading.mq135, warn: 400 },
  ];

  return (
    <div className="tech-card bg-white/80 backdrop-blur-xl border border-slate-200/80 rounded-2xl p-4 shadow-[0_8px_30px_rgb(0,0,0,0.04)]">
      {/* Header */}
      <div className="flex items-center justify-between flex-wrap gap-2 mb-3 pb-2 border-b border-slate-100">
        <div className="flex items-center gap-2">
          <div className="w-6 h-6 rounded-lg bg-violet-50 text-violet-600 flex items-center justify-center">
            <Wind size={13} />
          </div>
          <span className="text-xs font-extrabold text-slate-800 tracking-wide uppercase">
            Live sensor readings
          </span>
          {isPhysicalNode && (
            <span className="inline-flex items-center gap-1 text-[9.5px] font-mono font-bold px-2 py-0.5 rounded-md bg-emerald-50 text-emerald-700 border border-emerald-200">
              <span className="w-1.5 h-1.5 rounded-full bg-emerald-500 animate-pulse" />
              Physical node · live
            </span>
          )}
        </div>

        <div className="flex items-center gap-2 flex-wrap">
          {/* Extra Live Reading View Options — Physical Node Only */}
          {isPhysicalNode && (
            <div className="flex items-center gap-1 bg-slate-100/80 p-0.5 rounded-lg border border-slate-200/80">
              <button
                type="button"
                onClick={() => setViewMode('array')}
                className={`flex items-center gap-1 px-2.5 py-1 rounded-md text-[10.5px] font-semibold transition-all ${
                  activeView === 'array'
                    ? 'bg-white text-violet-700 shadow-sm border border-slate-200/80'
                    : 'text-slate-600 hover:text-slate-900'
                }`}
              >
                <Activity size={11} />
                <span>Readings</span>
              </button>
              <button
                type="button"
                onClick={() => setViewMode('stream')}
                className={`flex items-center gap-1 px-2.5 py-1 rounded-md text-[10.5px] font-semibold transition-all ${
                  activeView === 'stream'
                    ? 'bg-white text-violet-700 shadow-sm border border-slate-200/80'
                    : 'text-slate-600 hover:text-slate-900'
                }`}
              >
                <List size={11} />
                <span>Packet stream</span>
              </button>
              <button
                type="button"
                onClick={() => setViewMode('esp32')}
                className={`flex items-center gap-1 px-2.5 py-1 rounded-md text-[10.5px] font-semibold transition-all ${
                  activeView === 'esp32'
                    ? 'bg-white text-violet-700 shadow-sm border border-slate-200/80'
                    : 'text-slate-600 hover:text-slate-900'
                }`}
              >
                <Cpu size={11} />
                <span>ESP32 pins</span>
              </button>
            </div>
          )}

          <span className="text-[10px] font-mono text-slate-500 bg-slate-100/80 px-2 py-0.5 rounded-md border border-slate-200/80">
            {reading.timestamp ? new Date(reading.timestamp).toLocaleTimeString() : '—'}
          </span>
        </div>
      </div>

      {/* Spike Alert Banner */}
      {spikeReason && (
        <div className="mb-3 p-2 rounded-xl bg-rose-50/80 backdrop-blur-md border border-rose-200 text-rose-700 flex items-center gap-2 text-xs">
          <AlertTriangle size={13} className="text-rose-600 shrink-0" />
          <span className="font-semibold text-[10.5px]">{spikeReason}</span>
        </div>
      )}

      {/* VIEW 1: Standard Array View */}
      {activeView === 'array' && (
        <div className="grid grid-cols-1 md:grid-cols-2 gap-4">
          {/* Left Column: Particulate Matter Metering */}
          <div className="bg-slate-50/60 backdrop-blur-md p-3 rounded-xl border border-slate-200/80">
            <div className="text-[10px] font-bold text-slate-500 uppercase tracking-wider mb-2 font-mono flex items-center justify-between">
              <span>Particulate channels</span>
              <span className="text-violet-700 font-extrabold">µg/m³</span>
            </div>

            <PMBar
              label="PM1.0 (Sub-micron)"
              value={reading.pm1_0_raw}
              maxVal={200}
              color="#a78bfa"
              spikeThreshold={null}
            />
            <PMBar
              label="PM2.5 (Fine particulate)"
              value={reading.pm2_5_raw}
              maxVal={250}
              color={pm25Driving ? '#f43f5e' : '#10b981'}
              spikeThreshold={60}
            />
            <PMBar
              label="PM2.5 Corrected"
              value={reading.pm2_5_corrected}
              maxVal={250}
              color="#10b981"
              spikeThreshold={null}
            />
            <PMBar
              label={`PM10 Raw${pm10Failed ? ' (Sensor fault)' : ''}`}
              value={pm10Failed ? null : reading.pm10_raw}
              maxVal={430}
              color={pm10Driving ? '#f43f5e' : '#7c5cff'}
              spikeThreshold={100}
            />
            <PMBar
              label="PM10 Corrected"
              value={reading.pm10_corrected}
              maxVal={430}
              color="#7c5cff"
              spikeThreshold={null}
            />

            {(pm1Warming || pm1Below) && (
              <div className="text-[9.5px] text-violet-700 bg-violet-50 p-1.5 rounded-lg border border-violet-200 mt-2">
                ⓘ PM1.0 optical sensor in stabilization cycle
              </div>
            )}
          </div>

          {/* Right Column: Gas Matrix & Environmental Vitals */}
          <div className="bg-slate-50/60 backdrop-blur-md p-3 rounded-xl border border-slate-200/80 flex flex-col justify-between">
            <div>
              <div className="text-[10px] font-bold text-slate-500 uppercase tracking-wider mb-2 font-mono flex items-center justify-between">
                <span>{hasLegacyMQ ? '7-channel gas matrix' : '3-channel ESP32 gas matrix'}</span>
                <Cpu size={12} className="text-slate-400" />
              </div>

              {/* Environmental Micro-Pills */}
              <div className="flex items-center gap-2 mb-2 p-1.5 rounded-lg bg-white/70 border border-slate-200/60 text-xs">
                <div className="flex items-center gap-1">
                  <Thermometer size={12} className="text-amber-500" />
                  <span className="font-mono font-bold text-slate-800 text-[11px]">
                    {reading.temperature_c?.toFixed(1) ?? '—'}°C
                  </span>
                </div>
                <div className="w-px h-3 bg-slate-200" />
                <div className="flex items-center gap-1">
                  <Droplets size={12} className={humidityGlitch ? 'text-purple-500' : 'text-violet-500'} />
                  <span className={`font-mono font-bold text-[11px] ${humidityGlitch ? 'text-purple-700' : 'text-slate-800'}`}>
                    {reading.humidity_percent?.toFixed(1) ?? '—'}%
                  </span>
                </div>
                {reading.battery_level != null && (
                  <>
                    <div className="w-px h-3 bg-slate-200" />
                    <div className="flex items-center gap-1">
                      <Battery size={12} className="text-emerald-500" />
                      <span className="font-mono font-bold text-slate-800 text-[11px]">
                        {reading.battery_level?.toFixed(0)}%
                      </span>
                    </div>
                  </>
                )}
                {reading.is_solar_charging && (
                  <div className="ml-auto flex items-center gap-1 text-[9px] text-amber-700 font-bold bg-amber-50 px-1 py-0.5 rounded border border-amber-200">
                    <Sun size={10} className="text-amber-500 animate-spin" /> SOLAR
                  </div>
                )}
              </div>

              {/* MQ Sensor Readouts */}
              {hasMQData ? (
                <div className="space-y-0.5">
                  <MQRow label="MQ-2 (Combustion/Smoke)" value={reading.mq2} warningAbove={400} color="text-amber-600" />
                  <MQRow label="MQ-7 (Carbon monoxide)" value={reading.mq7} warningAbove={300} color="text-rose-600" />
                  <MQRow label="MQ-135 (VOCs / air quality)" value={reading.mq135} warningAbove={400} color="text-violet-600" />
                  {reading.mq4 != null && <MQRow label="MQ-4 (Methane gas)" value={reading.mq4} warningAbove={350} color="text-orange-600" />}
                  {reading.mq6 != null && <MQRow label="MQ-6 (LPG/Butane)" value={reading.mq6} warningAbove={350} color="text-orange-600" />}
                  {reading.mq8 != null && <MQRow label="MQ-8 (Hydrogen)" value={reading.mq8} warningAbove={400} color="text-purple-600" />}
                  {reading.mq131 != null && <MQRow label="MQ-131 (Oxidizing/Ozone)" value={reading.mq131} warningAbove={300} color="text-emerald-600" />}
                </div>
              ) : (
                <div className="text-[11px] text-slate-400 py-4 text-center font-mono">
                  Analog gas matrix calibrating...
                </div>
              )}
            </div>

            {/* Sensor Trust Progress */}
            <div className="mt-2 pt-2 border-t border-slate-200/60">
              <div className="flex justify-between items-center text-[10px] font-mono mb-1">
                <span className="text-slate-500 font-medium">Sensor network trust</span>
                <span className="font-extrabold text-emerald-700">{reading.sensor_trust_score != null ? `${Number(reading.sensor_trust_score).toFixed(0)}%` : '—'}</span>
              </div>
              <div className="h-1.5 w-full bg-slate-200/70 rounded-full overflow-hidden">
                <div
                  className="h-full bg-gradient-to-r from-emerald-500 to-teal-500 rounded-full transition-all duration-700"
                  style={{ width: `${reading.sensor_trust_score ?? 0}%` }}
                />
              </div>
            </div>
          </div>
        </div>
      )}

      {/* VIEW 2: Physical Node Live Packet Stream */}
      {activeView === 'stream' && isPhysicalNode && (
        <div className="bg-slate-50/70 rounded-xl border border-slate-200/80 p-3 space-y-2.5">
          <div className="flex items-center justify-between flex-wrap gap-2">
            <div className="flex items-center gap-2 text-[10.5px] font-mono text-slate-600">
              <Radio size={13} className="text-emerald-600" />
              <span className="font-bold text-slate-800">
                {selectedNode?.name || 'Physical Node'} — Continuous Packet Feed ({streamReadings.length} packets)
              </span>
            </div>
            <button
              type="button"
              onClick={() => {
                if (!streamPaused) {
                  setFrozenStream(streamReadings);
                  setStreamPaused(true);
                } else {
                  setStreamPaused(false);
                }
              }}
              className="flex items-center gap-1 px-2.5 py-1 rounded-lg text-[10.5px] font-mono font-bold bg-white border border-slate-200 text-slate-700 hover:bg-slate-50"
            >
              {streamPaused ? <Play size={11} className="text-emerald-600" /> : <Pause size={11} className="text-amber-600" />}
              <span>{streamPaused ? 'Resume Feed' : 'Pause View'}</span>
            </button>
          </div>

          <div className="overflow-x-auto max-h-[270px] overflow-y-auto rounded-lg border border-slate-200/80 bg-white">
            <table className="w-full text-left font-mono text-[10.5px]">
              <thead className="bg-slate-50 text-slate-500 uppercase text-[9.5px] sticky top-0 border-b border-slate-200">
                <tr>
                  <th className="p-2">Time</th>
                  <th className="p-2">PM1.0</th>
                  <th className="p-2">PM2.5</th>
                  <th className="p-2">PM10</th>
                  <th className="p-2">MQ-2</th>
                  <th className="p-2">MQ-7</th>
                  <th className="p-2">MQ-135</th>
                  <th className="p-2">Temp / RH</th>
                  <th className="p-2">AQI</th>
                  <th className="p-2">Class</th>
                  <th className="p-2">Cloud action</th>
                </tr>
              </thead>
              <tbody className="divide-y divide-slate-100">
                {(streamPaused ? frozenStream : streamReadings).map((pkt, idx) => (
                  <tr key={pkt.id || idx} className={idx === 0 ? 'bg-emerald-50/40 font-semibold' : 'hover:bg-slate-50/70'}>
                    <td className="p-2 text-slate-600 whitespace-nowrap">
                      {pkt.timestamp ? new Date(pkt.timestamp).toLocaleTimeString() : '—'}
                    </td>
                    <td className="p-2 text-slate-700">{pkt.pm1_0_raw != null ? Number(pkt.pm1_0_raw).toFixed(1) : '—'}</td>
                    <td className="p-2 text-slate-800">{pkt.pm2_5_raw != null ? Number(pkt.pm2_5_raw).toFixed(1) : '—'}</td>
                    <td className="p-2 text-violet-700 font-bold">{pkt.pm10_raw != null ? Number(pkt.pm10_raw).toFixed(1) : '—'}</td>
                    <td className="p-2 text-amber-700">{pkt.mq2 != null ? Number(pkt.mq2).toFixed(0) : '—'}</td>
                    <td className="p-2 text-rose-700">{pkt.mq7 != null ? Number(pkt.mq7).toFixed(0) : '—'}</td>
                    <td className="p-2 text-violet-700">{pkt.mq135 != null ? Number(pkt.mq135).toFixed(0) : '—'}</td>
                    <td className="p-2 text-slate-600 whitespace-nowrap">
                      {pkt.temperature_c != null ? `${Number(pkt.temperature_c).toFixed(1)}°C` : '—'} / {pkt.humidity_percent != null ? `${Number(pkt.humidity_percent).toFixed(0)}%` : '—'}
                    </td>
                    <td className="p-2 font-bold text-slate-900">{pkt.aqi ?? '—'}</td>
                    <td className="p-2 text-violet-700">{pkt.classifier_label?.replace(/_/g, ' ') || '—'}</td>
                    <td className="p-2">
                      <span className={`px-1.5 py-0.5 rounded text-[9px] font-bold ${pkt.relay_state ? 'bg-rose-100 text-rose-700' : 'bg-slate-100 text-slate-600'}`}>
                        {pkt.relay_state ? (pkt.action_type || 'ON').replace(/_/g, ' ') : 'NONE'}
                      </span>
                    </td>
                  </tr>
                ))}
              </tbody>
            </table>
          </div>
        </div>
      )}

      {/* VIEW 3: ESP32 Pinout & 12-bit/10-bit ADC Diagnostic Matrix */}
      {activeView === 'esp32' && isPhysicalNode && (
        <div className="grid grid-cols-1 md:grid-cols-2 gap-4">
          <div className="bg-slate-50/70 p-3 rounded-xl border border-slate-200/80 space-y-2">
            <div className="flex items-center justify-between text-[10px] font-mono font-bold text-slate-500 uppercase">
              <span>ESP32 analog gas channels (12-bit → 10-bit)</span>
              <span className="text-emerald-700">ADC_11db</span>
            </div>
            <div className="space-y-2">
              {esp32Channels.map((ch) => {
                const norm10 = ch.val != null ? Number(ch.val) : null;
                const est12 = norm10 != null ? Math.round(norm10 * 4) : null;
                const isHigh = norm10 != null && norm10 > ch.warn;
                return (
                  <div key={ch.sensor} className="p-2 rounded-lg bg-white border border-slate-200/80 flex items-center justify-between">
                    <div>
                      <div className="flex items-center gap-2">
                        <span className="font-mono font-extrabold text-xs text-slate-900">{ch.sensor}</span>
                        <span className="text-[9.5px] font-mono px-1.5 py-0.2 rounded bg-slate-100 text-slate-600 border border-slate-200">
                          {ch.pin}
                        </span>
                      </div>
                      <div className="text-[10px] text-slate-500 mt-0.5">{ch.target}</div>
                    </div>
                    <div className="text-right font-mono">
                      <div className={`text-xs font-extrabold ${isHigh ? 'text-rose-600' : 'text-slate-900'}`}>
                        {norm10 != null ? `${norm10.toFixed(1)} / 1023` : '—'}
                      </div>
                      <div className="text-[9.5px] text-slate-400">
                        {est12 != null ? `~${est12} raw (12-bit)` : '—'}
                      </div>
                    </div>
                  </div>
                );
              })}
            </div>
          </div>

          <div className="bg-slate-50/70 p-3 rounded-xl border border-slate-200/80 space-y-2 font-mono text-[10.5px]">
            <div className="flex items-center justify-between text-[10px] font-bold text-slate-500 uppercase">
              <span>ESP32 digital bus & stream policy</span>
              <span className="text-violet-700">NODE #{selectedNode?.id ?? 30}</span>
            </div>
            <div className="p-2.5 rounded-lg bg-white border border-slate-200/80 space-y-1.5">
              <div className="flex justify-between">
                <span className="text-slate-500">PMS7003 UART2 (GPIO 16/17):</span>
                <span className="font-bold text-slate-800">
                  {reading.pm2_5_raw != null ? `${Number(reading.pm1_0_raw || 0).toFixed(0)} / ${Number(reading.pm2_5_raw).toFixed(0)} / ${Number(reading.pm10_raw || 0).toFixed(0)} µg/m³` : '—'}
                </span>
              </div>
              <div className="flex justify-between">
                <span className="text-slate-500">DHT22 Bus (GPIO 4):</span>
                <span className="font-bold text-slate-800">
                  {reading.temperature_c != null ? `${Number(reading.temperature_c).toFixed(1)}°C` : '—'} | {reading.humidity_percent != null ? `${Number(reading.humidity_percent).toFixed(1)}%` : '—'}
                </span>
              </div>
              <div className="flex justify-between">
                <span className="text-slate-500">On-device actuator:</span>
                <span className="font-bold text-slate-800">None (sensing only, actions dispatched by cloud)</span>
              </div>
              <div className="flex justify-between border-t border-slate-100 pt-1.5 mt-1.5">
                <span className="text-slate-500">Upload policy:</span>
                <span className="font-extrabold text-emerald-700">Continuous 5s (EdgeNode firmware)</span>
              </div>
              <div className="flex justify-between">
                <span className="text-slate-500">TinyML model input:</span>
                <span className="font-bold text-violet-700">7-Feature (MQ2, MQ7, MQ135)</span>
              </div>
            </div>
          </div>
        </div>
      )}

      {/* Quality Flags Ribbon */}
      <div className="mt-3 pt-2.5 border-t border-slate-100">
        <QualityFlagBadge flags={flags} />
      </div>
    </div>
  );
}
