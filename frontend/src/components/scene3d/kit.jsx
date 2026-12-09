import { useRef } from 'react';
import { useFrame } from '@react-three/fiber';
import { Html, RoundedBox } from '@react-three/drei';
import { LABEL_COLORS } from './colors';

// Shared building blocks for the 3D illustrations, so every scene uses the
// same visual language: a ground tile, the SourceSense node that saw the
// problem, and colour-coded labels (source / node / response).

// A small pill that stays the same size on screen and follows a point in the
// scene. `align` says which side of the point the pill sits on, so labels of
// neighbouring objects can point away from each other instead of overlapping.
const ALIGN = { center: 'translate(-50%, -50%)', left: 'translate(-100%, -50%)', right: 'translate(0, -50%)' };

export function Label({ position, kind = 'info', align = 'center', children }) {
  const color = LABEL_COLORS[kind] || LABEL_COLORS.info;
  return (
    <Html position={position} zIndexRange={[5, 0]} style={{ pointerEvents: 'none' }}>
      <div
        style={{ borderColor: `${color}55`, transform: ALIGN[align] || ALIGN.center }}
        className="flex items-center gap-1.5 whitespace-nowrap px-2 py-[3px] rounded-full bg-white/90 backdrop-blur-sm border shadow-sm text-[10.5px] font-semibold text-slate-700 leading-none select-none"
      >
        <span className="inline-block w-1.5 h-1.5 rounded-full shrink-0" style={{ background: color }} />
        {children}
      </div>
    </Html>
  );
}

// Flat rounded slab every scene stands on.
export function Ground({ size = [5.2, 3.4], color = '#e7e5f0', children }) {
  return (
    <group>
      <RoundedBox args={[size[0], 0.12, size[1]]} radius={0.05} smoothness={3} position={[0, -0.06, 0]}>
        <meshStandardMaterial color={color} roughness={0.9} />
      </RoundedBox>
      {children}
    </group>
  );
}

// An expanding ring on the ground: "this device is measuring" (node) or
// "a response is acting here" (action).
export function PulseRing({ position = [0, 0.01, 0], color = '#7c5cff', radius = 0.9, speed = 0.7 }) {
  const ref = useRef();
  const mat = useRef();
  useFrame((state) => {
    const k = (state.clock.elapsedTime * speed) % 1;
    if (ref.current) ref.current.scale.setScalar(0.15 + k * radius);
    if (mat.current) mat.current.opacity = 0.55 * (1 - k);
  });
  return (
    <mesh ref={ref} position={position} rotation={[-Math.PI / 2, 0, 0]}>
      <ringGeometry args={[0.85, 1, 48]} />
      <meshBasicMaterial ref={mat} color={color} transparent depthWrite={false} />
    </mesh>
  );
}

// The SourceSense street node: pole, weatherproof box, air inlet, antenna and a
// status light. `led` sets the light colour; `blink` makes it pulse.
export function SensorNode({ position = [0, 0, 0], led = '#10b981', blink = true, pulse = true, tilt = 0, shake = false }) {
  const light = useRef();
  const body = useRef();
  useFrame((state) => {
    const t = state.clock.elapsedTime;
    if (light.current) light.current.scale.setScalar(blink ? 0.85 + Math.max(0, Math.sin(t * 4)) * 0.45 : 1);
    if (body.current) body.current.rotation.z = tilt + (shake ? Math.sin(t * 22) * 0.03 : 0);
  });
  return (
    <group position={position}>
      {pulse && <PulseRing color={led} radius={0.75} />}
      <group ref={body}>
        {/* Pole */}
        <mesh position={[0, 0.6, 0]}>
          <cylinderGeometry args={[0.035, 0.045, 1.2, 16]} />
          <meshStandardMaterial color="#64748b" metalness={0.6} roughness={0.35} />
        </mesh>
        {/* Enclosure */}
        <RoundedBox args={[0.34, 0.42, 0.22]} radius={0.04} smoothness={3} position={[0, 1.05, 0.13]}>
          <meshStandardMaterial color="#f8fafc" roughness={0.35} />
        </RoundedBox>
        {/* Brand stripe */}
        <mesh position={[0, 1.2, 0.245]}>
          <boxGeometry args={[0.34, 0.05, 0.005]} />
          <meshStandardMaterial color="#7c5cff" />
        </mesh>
        {/* Air inlet grille */}
        {[0, 1, 2].map((i) => (
          <mesh key={i} position={[0, 0.96 - i * 0.05, 0.245]}>
            <boxGeometry args={[0.2, 0.018, 0.005]} />
            <meshStandardMaterial color="#334155" />
          </mesh>
        ))}
        {/* Status light */}
        <mesh ref={light} position={[0.11, 1.12, 0.25]}>
          <sphereGeometry args={[0.03, 16, 16]} />
          <meshBasicMaterial color={led} />
        </mesh>
        {/* Antenna */}
        <mesh position={[0.12, 1.4, 0.1]}>
          <cylinderGeometry args={[0.008, 0.012, 0.28, 8]} />
          <meshStandardMaterial color="#1e293b" />
        </mesh>
      </group>
    </group>
  );
}

// Simple low-poly tree.
export function Tree({ position = [0, 0, 0], scale = 1 }) {
  return (
    <group position={position} scale={scale}>
      <mesh position={[0, 0.25, 0]}>
        <cylinderGeometry args={[0.04, 0.06, 0.5, 8]} />
        <meshStandardMaterial color="#8b6b4a" />
      </mesh>
      <mesh position={[0, 0.65, 0]}>
        <icosahedronGeometry args={[0.32, 0]} />
        <meshStandardMaterial color="#4ade80" flatShading roughness={0.8} />
      </mesh>
    </group>
  );
}

// Plain building block with a row of windows on the front face.
export function Building({ position = [0, 0, 0], size = [0.7, 1.4, 0.7], color = '#cbd5e1', windows = '#a5b4fc' }) {
  const [w, h, d] = size;
  const rows = Math.max(1, Math.floor(h / 0.3));
  return (
    <group position={position}>
      <mesh position={[0, h / 2, 0]}>
        <boxGeometry args={size} />
        <meshStandardMaterial color={color} roughness={0.6} />
      </mesh>
      {Array.from({ length: rows }).map((_, i) => (
        <mesh key={i} position={[0, 0.22 + i * 0.3, d / 2 + 0.005]}>
          <boxGeometry args={[w * 0.7, 0.1, 0.01]} />
          <meshStandardMaterial color={windows} emissive={windows} emissiveIntensity={0.25} />
        </mesh>
      ))}
    </group>
  );
}

// A boxy service vehicle (truck or van) with an optional flashing beacon.
export function ServiceVehicle({ position = [0, 0, 0], rotation = [0, 0, 0], body = '#ef4444', cab = '#f8fafc', beacon = false, length = 1 }) {
  const lamp = useRef();
  useFrame((state) => {
    if (lamp.current) lamp.current.color.set(Math.sin(state.clock.elapsedTime * 10) > 0 ? '#ef4444' : '#3b82f6');
  });
  return (
    <group position={position} rotation={rotation}>
      <mesh position={[-0.12 * length, 0.26, 0]}>
        <boxGeometry args={[0.7 * length, 0.34, 0.36]} />
        <meshStandardMaterial color={body} roughness={0.5} />
      </mesh>
      <mesh position={[0.33 * length, 0.22, 0]}>
        <boxGeometry args={[0.24, 0.26, 0.34]} />
        <meshStandardMaterial color={cab} roughness={0.4} />
      </mesh>
      <mesh position={[0.43 * length, 0.27, 0]}>
        <boxGeometry args={[0.04, 0.12, 0.28]} />
        <meshStandardMaterial color="#1e293b" />
      </mesh>
      {[-0.32, 0.3].map((x) => [-0.17, 0.17].map((z) => (
        <mesh key={`${x}${z}`} position={[x * length, 0.08, z]} rotation={[Math.PI / 2, 0, 0]}>
          <cylinderGeometry args={[0.08, 0.08, 0.06, 16]} />
          <meshStandardMaterial color="#0f172a" />
        </mesh>
      )))}
      {beacon && (
        <mesh position={[0.33 * length, 0.4, 0]}>
          <sphereGeometry args={[0.05, 12, 12]} />
          <meshBasicMaterial ref={lamp} color="#ef4444" />
        </mesh>
      )}
    </group>
  );
}
