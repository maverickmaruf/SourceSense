import React, { useState, useMemo, useRef, useEffect, useCallback } from 'react';
import Map, { Marker, Popup } from 'react-map-gl/maplibre';
import * as maplibregl from 'maplibre-gl';
import 'maplibre-gl/dist/maplibre-gl.css';
import { getAQIInfo } from '../utils/aqiColors';
import { Layers, MapPin } from 'lucide-react';
import { isPhysicalNode } from '../utils/nodeKind';
import { humanize } from '../utils/format';

export default function NodeMap({ nodes = [], latestReadings = {}, selectedNodeId, onSelectNode, height = 490, statusById = {} }) {
  const [viewState, setViewState] = useState({
    longitude: 90.4125,
    latitude: 23.8103,
    zoom: 9,
    pitch: 0,
    bearing: 0
  });

  const [popupInfo, setPopupInfo] = useState(null);

  // Frame every node once, when the map and the node list are both ready, so
  // nodes outside the default view (towns around Dhaka) are never off-screen.
  const mapRef = useRef(null);
  const [mapReady, setMapReady] = useState(false);
  const fittedRef = useRef(false);
  const fitToNodes = useCallback(() => {
    const map = mapRef.current;
    const pts = nodes.filter((n) => Number.isFinite(n.location_lat) && Number.isFinite(n.location_lon));
    if (!map || pts.length === 0) return false;
    const lons = pts.map((n) => n.location_lon);
    const lats = pts.map((n) => n.location_lat);
    map.fitBounds(
      [[Math.min(...lons), Math.min(...lats)], [Math.max(...lons), Math.max(...lats)]],
      { padding: 48, maxZoom: 13, duration: 0 }
    );
    return true;
  }, [nodes]);
  useEffect(() => {
    if (mapReady && !fittedRef.current && fitToNodes()) fittedRef.current = true;
  }, [mapReady, fitToNodes]);
  const [mapType, setMapType] = useState('street');

  // Raster style without API keys. CARTO Voyager for streets (OpenStreetMap
  // data with labels in English; the standard OSM tiles show local script,
  // e.g. Bangla around Dhaka), Esri World Imagery for satellite. A plain background layer sits underneath, so with
  // no internet the map still shows the node markers on a neutral canvas.
  const mapStyle = useMemo(() => {
    const satellite = mapType === 'satellite';
    return {
      version: 8,
      sources: {
        base: {
          type: 'raster',
          tiles: satellite
            ? ['https://server.arcgisonline.com/ArcGIS/rest/services/World_Imagery/MapServer/tile/{z}/{y}/{x}']
            : ['a', 'b', 'c', 'd'].map((d) => `https://${d}.basemaps.cartocdn.com/rastertiles/voyager/{z}/{x}/{y}.png`),
          tileSize: 256,
          maxzoom: 19,
          attribution: satellite
            ? 'Imagery &copy; Esri, Maxar, Earthstar Geographics'
            : '&copy; <a href="https://www.openstreetmap.org/copyright">OpenStreetMap</a> contributors &copy; <a href="https://carto.com/attributions">CARTO</a>',
        }
      },
      layers: [
        { id: 'background', type: 'background', paint: { 'background-color': '#eef2f6' } },
        { id: 'base', type: 'raster', source: 'base', minzoom: 0, maxzoom: 22 }
      ]
    };
  }, [mapType]);

  return (
    <div className="relative overflow-hidden rounded-xl border border-slate-200/80 shadow-inner" style={{ height }}>
      {/* Frosted Map Layer Toggle */}
      <div className="absolute top-3 right-3 z-10 flex items-center gap-1 bg-white/85 backdrop-blur-md p-1 rounded-xl border border-slate-200/80 shadow-md">
        <button
          onClick={() => setMapType('street')}
          className={`px-3 py-1 text-xs font-semibold rounded-lg transition-all ${
            mapType === 'street'
              ? 'bg-violet-600 text-white shadow-sm'
              : 'text-slate-600 hover:text-slate-900 hover:bg-slate-100'
          }`}
        >
          Street
        </button>
        <button
          onClick={() => setMapType('satellite')}
          className={`px-3 py-1 text-xs font-semibold rounded-lg transition-all ${
            mapType === 'satellite'
              ? 'bg-violet-600 text-white shadow-sm'
              : 'text-slate-600 hover:text-slate-900 hover:bg-slate-100'
          }`}
        >
          Satellite
        </button>
        <button
          onClick={() => fitToNodes()}
          title="Zoom out to show every node"
          className="px-3 py-1 text-xs font-semibold rounded-lg transition-all text-slate-600 hover:text-slate-900 hover:bg-slate-100"
        >
          All nodes
        </button>
      </div>

      <Map
        ref={mapRef}
        onLoad={() => setMapReady(true)}
        {...viewState}
        onMove={evt => setViewState(evt.viewState)}
        mapLib={maplibregl}
        mapStyle={mapStyle}
        style={{ width: '100%', height: '100%', background: '#f1f5f9' }}
      >
        {nodes.map(node => {
          const reading = latestReadings[node.id];
          const aqi = reading?.aqi;
          const info = getAQIInfo(aqi);
          const isSelected = node.id === selectedNodeId;
          const isSpike = aqi >= 250;
          const st = statusById[node.id]?.status;
          const notLive = st === 'offline' || st === 'never';
          const isRelayOn = !notLive && reading?.relay_state;

          return (
            <Marker
              key={node.id}
              longitude={node.location_lon}
              latitude={node.location_lat}
              anchor="center"
              onClick={e => {
                e.originalEvent.stopPropagation();
                onSelectNode?.(node.id);
                setPopupInfo(node);
              }}
            >
              <div className="relative cursor-pointer group">
                {/* Node Beacon Circle */}
                <div
                  style={{
                    width: isSelected ? 36 : 24,
                    height: isSelected ? 36 : 24,
                    backgroundColor: notLive ? '#cbd5e1' : info.color,
                    opacity: notLive ? 0.85 : 1,
                    borderRadius: '50%',
                    border: `2px solid ${isSelected ? '#ffffff' : 'rgba(255,255,255,0.8)'}`,
                    boxShadow: isSelected
                      ? `0 0 0 4px rgba(14, 165, 233, 0.4), 0 4px 10px rgba(0,0,0,0.2)`
                      : `0 2px 6px rgba(0,0,0,0.15)`,
                    transform: 'translate(-50%, -50%)',
                    transition: 'all 0.25s ease',
                  }}
                  className={!notLive && (isSpike || isRelayOn) ? 'animate-pulse' : ''}
                />

                {/* Micro Label on Hover or Selected */}
                {isSelected && (
                  <div className="absolute left-1/2 -top-8 -translate-x-1/2 bg-slate-900/90 backdrop-blur-md text-white text-[10px] font-mono px-2 py-0.5 rounded-md shadow-md whitespace-nowrap pointer-events-none">
                    {node.name} • {notLive ? (st === 'never' ? 'no data yet' : 'offline') : `${aqi ?? '—'} AQI`}
                  </div>
                )}
              </div>
            </Marker>
          );
        })}

        {popupInfo && (
          <Popup
            longitude={popupInfo.location_lon}
            latitude={popupInfo.location_lat}
            anchor="bottom"
            onClose={() => setPopupInfo(null)}
            closeButton={false}
            offset={20}
          >
            {(() => {
              const reading = latestReadings[popupInfo.id];
              const aqi = reading?.aqi;
              const info = getAQIInfo(aqi);
              const pm25SI = reading?.aqi_pm25_subindex;
              const pm10SI = reading?.aqi_pm10_subindex;
              const pm25Driving = pm25SI != null && pm10SI != null && pm25SI >= pm10SI;
              const pm10Driving = pm25SI != null && pm10SI != null && pm10SI > pm25SI;
              const spikeDriver = pm25Driving ? 'PM2.5' : pm10Driving ? 'PM10' : null;
              return (
                <div className="bg-white/95 backdrop-blur-xl border border-slate-200/90 rounded-xl p-3 shadow-xl min-w-[210px] text-slate-800 font-sans">
                  <div className="flex items-center justify-between gap-2 mb-1.5 pb-1 border-b border-slate-100">
                    <span className="font-extrabold text-xs text-slate-900 truncate">{popupInfo.name}</span>
                    <span className={`text-[9px] font-bold uppercase px-1.5 py-0.5 rounded border ${isPhysicalNode(popupInfo) ? 'bg-emerald-50 text-emerald-700 border-emerald-200' : 'bg-amber-50 text-amber-700 border-amber-200'}`}>
                      {isPhysicalNode(popupInfo) ? 'Physical' : 'Simulated'}
                    </span>
                    <button
                      onClick={() => setPopupInfo(null)}
                      className="text-slate-400 hover:text-slate-600 text-xs font-bold leading-none"
                    >
                      ×
                    </button>
                  </div>
                  <div className="flex items-center gap-2 mb-2 font-mono text-xs">
                    <span
                      className="px-2 py-0.5 rounded text-white font-bold text-[11px]"
                      style={{ backgroundColor: info.color }}
                    >
                      {aqi ?? '—'} AQI
                    </span>
                    <span className="text-[11px] font-medium text-slate-600">{info.label}</span>
                  </div>
                  {aqi >= 200 && spikeDriver && (
                    <div className="text-[10px] bg-rose-50 border border-rose-200 rounded p-1 mb-2 text-rose-700 font-bold">
                      ⚡ {spikeDriver} sub-index driving spike
                    </div>
                  )}
                  {reading && (
                    <div className="space-y-1 text-[11px] font-mono">
                      <div className="flex justify-between text-slate-600">
                        <span>PM1.0:</span><strong className="text-slate-900">{reading.pm1_0_raw?.toFixed(1) ?? '—'} µg</strong>
                      </div>
                      <div className="flex justify-between text-slate-600">
                        <span>PM2.5:</span><strong className="text-slate-900">{reading.pm2_5_corrected?.toFixed(1) ?? '—'} µg</strong>
                      </div>
                      <div className="flex justify-between text-slate-600">
                        <span>PM10:</span><strong className="text-slate-900">{reading.pm10_corrected?.toFixed(1) ?? '—'} µg</strong>
                      </div>
                      <div className="flex justify-between text-slate-500 pt-1 border-t border-slate-100 text-[10px]">
                        <span>Cloud action:</span>
                        <span className={`font-bold ${reading.relay_state ? 'text-rose-600' : 'text-slate-400'}`}>
                          {reading.relay_state ? humanize(reading.action_type, 'Dispatched') : 'None'}
                        </span>
                      </div>
                    </div>
                  )}
                </div>
              );
            })()}
          </Popup>
        )}
      </Map>
    </div>
  );
}
