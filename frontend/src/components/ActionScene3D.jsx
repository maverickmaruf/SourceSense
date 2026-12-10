import { useRef } from 'react';
import { Canvas, useFrame } from '@react-three/fiber';
import { OrbitControls, ContactShadows, Html } from '@react-three/drei';
import * as THREE from 'three';
import SoftParticles from './SoftParticles';
import { Label, Ground, SensorNode, Tree, Building, ServiceVehicle, PulseRing } from './scene3d/kit';

// Every scene tells the same three-part story, left to right:
//   1. the pollution source (red label),
//   2. the SourceSense node that measured it (violet label),
//   3. the response the cloud asks for (green when running, amber when held).
// When the response runs, the source visibly calms down, so the "before /
// after" is readable without any text. These are illustrations of the
// dispatched action; edge nodes have no actuator.

const rand = (a = 1) => (Math.random() - 0.5) * a;

// ── Construction dust → water-mist cannon ────────────────────────────────────
const CANNON = new THREE.Vector3(1.35, 0, 0.55);
const PILE = new THREE.Vector3(-0.55, 0, 0.35);

function MistCannon({ on, yaw }) {
  return (
    <group position={CANNON}>
      <mesh position={[0, 0.05, 0]}>
        <boxGeometry args={[0.6, 0.1, 0.6]} />
        <meshStandardMaterial color="#475569" metalness={0.6} roughness={0.3} />
      </mesh>
      <mesh position={[0, 0.35, 0]}>
        <cylinderGeometry args={[0.06, 0.08, 0.55, 12]} />
        <meshStandardMaterial color="#64748b" metalness={0.7} roughness={0.25} />
      </mesh>
      <group ref={yaw} position={[0, 0.66, 0]} rotation={[0, -Math.PI / 2, 0]}>
        <group rotation={[-0.3, 0, 0]}>
          <mesh rotation={[Math.PI / 2, 0, 0]}>
            <cylinderGeometry args={[0.24, 0.19, 0.55, 24]} />
            <meshStandardMaterial color="#e2e8f0" metalness={0.5} roughness={0.25} />
          </mesh>
          <mesh rotation={[Math.PI / 2, 0, 0]}>
            <cylinderGeometry args={[0.2, 0.16, 0.56, 24]} />
            <meshStandardMaterial color="#1e293b" />
          </mesh>
          <mesh position={[0, 0.27, 0]}>
            <sphereGeometry args={[0.04, 12, 12]} />
            <meshBasicMaterial color={on ? '#10b981' : '#94a3b8'} />
          </mesh>
        </group>
      </group>
    </group>
  );
}

function ConstructionSite({ on }) {
  const yaw = useRef();
  useFrame((state) => {
    if (!yaw.current) return;
    const target = -Math.PI / 2 + (on ? Math.sin(state.clock.elapsedTime * 0.6) * 0.3 : 0);
    yaw.current.rotation.y += (target - yaw.current.rotation.y) * 0.05;
  });

  // Mist leaves the cannon nozzle towards the dust pile.
  const emitMist = (o, v) => {
    const a = yaw.current ? yaw.current.rotation.y : -Math.PI / 2;
    const tilt = 0.3;
    const dir = new THREE.Vector3(Math.sin(a) * Math.cos(tilt), Math.sin(tilt), Math.cos(a) * Math.cos(tilt));
    o.copy(CANNON).add({ x: 0, y: 0.66, z: 0 }).addScaledVector(dir, 0.3);
    v.copy(dir).multiplyScalar(2.1 + Math.random() * 0.8);
    v.x += rand(0.4); v.y += rand(0.3); v.z += rand(0.4);
  };
  // Coarse dust kicked up from the pile and the site.
  const emitDust = (o, v) => {
    o.set(PILE.x + rand(0.9), 0.15 + Math.random() * 0.2, PILE.z + rand(0.7));
    v.set(0.15 + Math.random() * 0.25, 0.25 + Math.random() * 0.3, rand(0.2));
  };

  return (
    <group>
      <Ground color="#ece6dc" />
      {/* Half-built frame */}
      <group position={[-1.35, 0, -0.75]}>
        {[[-0.4, -0.3], [0.4, -0.3], [-0.4, 0.3], [0.4, 0.3]].map(([x, z]) => (
          <mesh key={`${x}${z}`} position={[x, 0.7, z]}>
            <boxGeometry args={[0.06, 1.4, 0.06]} />
            <meshStandardMaterial color="#94a3b8" />
          </mesh>
        ))}
        {[0.45, 0.95, 1.4].map((y) => (
          <mesh key={y} position={[0, y, 0]}>
            <boxGeometry args={[0.95, 0.05, 0.75]} />
            <meshStandardMaterial color="#cbd5e1" />
          </mesh>
        ))}
      </group>
      {/* Dirt pile */}
      <mesh position={[PILE.x, 0.22, PILE.z]}>
        <coneGeometry args={[0.5, 0.45, 9]} />
        <meshStandardMaterial color="#b08a5a" flatShading roughness={1} />
      </mesh>
      <SoftParticles count={420} rate={on ? 14 : 70} emit={emitDust} color="#b59a72" opacity={0.2}
        life={[2.2, 3.4]} size={[0.12, 0.8]} gravity={0.06} drag={0.8} turbulence={0.35} />

      <MistCannon on={on} yaw={yaw} />
      <SoftParticles count={700} active={on} rate={260} emit={emitMist}
        color="#9dc4e6" opacity={0.14} life={[0.9, 1.5]} size={[0.04, 0.38]} gravity={-0.6} drag={1.2} turbulence={0.5} />

      <SensorNode position={[0.45, 0, -1.05]} led={on ? '#7c5cff' : '#f43f5e'} />

      <Label position={[PILE.x - 0.45, 0.55, PILE.z]} kind="source" align="left">{on ? 'Dust settling' : 'Site dust (PM10)'}</Label>
      <Label position={[0.67, 1.05, -1.05]} kind="node" align="right">SourceSense sensor</Label>
      <Label position={[CANNON.x + 0.3, 0.75, CANNON.z]} kind={on ? 'action' : 'waiting'} align="right">
        {on ? 'Mist cannon spraying' : 'Mist cannon on standby'}
      </Label>
    </group>
  );
}

// ── Vehicle exhaust → signal retiming / anti-idling ──────────────────────────
const LANE_Z = 0.3;
const QUEUE = [0.55, -0.45, -1.35]; // where vehicles wait at the red light

function Car({ color, carRef, x }) {
  return (
    <group ref={carRef} position={[x, 0, LANE_Z]}>
      <mesh position={[0, 0.14, 0]}>
        <boxGeometry args={[0.6, 0.16, 0.3]} />
        <meshStandardMaterial color={color} />
      </mesh>
      <mesh position={[-0.04, 0.27, 0]}>
        <boxGeometry args={[0.34, 0.12, 0.26]} />
        <meshStandardMaterial color="#1e293b" />
      </mesh>
      {[-0.18, 0.18].map((dx) => (
        <mesh key={dx} position={[dx, 0.06, 0]} rotation={[Math.PI / 2, 0, 0]}>
          <cylinderGeometry args={[0.06, 0.06, 0.32, 12]} />
          <meshStandardMaterial color="#0f172a" />
        </mesh>
      ))}
    </group>
  );
}

function Junction({ on }) {
  const cars = useRef([]);
  useFrame((_, rawDt) => {
    const dt = Math.min(rawDt, 0.05);
    cars.current.forEach((c, i) => {
      if (!c) return;
      const x = c.position.x;
      if (on || x > QUEUE[i] + 0.02) {
        // Green (or already past its spot): keep driving forward and loop round.
        c.position.x = x + 0.9 * dt > 2.4 ? -2.4 : x + 0.9 * dt;
      } else {
        // Red: roll up to its place in the queue and idle there.
        c.position.x = Math.min(QUEUE[i], x + 0.9 * dt);
      }
    });
  });

  // Exhaust from each tailpipe: heavy while idling, light once traffic flows.
  const exhaust = (i) => (o, v) => {
    const c = cars.current[i];
    if (!c) return;
    o.set(c.position.x - 0.32, 0.1, LANE_Z + 0.08);
    v.set(-0.25 - Math.random() * 0.2, 0.3 + Math.random() * 0.25, rand(0.15));
  };

  return (
    <group>
      <Ground />
      {/* Road and lane marking */}
      <mesh position={[0, 0.005, 0.15]}>
        <boxGeometry args={[5.2, 0.01, 1.3]} />
        <meshStandardMaterial color="#64748b" roughness={0.8} />
      </mesh>
      {[-2, -1.2, -0.4, 0.4, 1.2, 2].map((x) => (
        <mesh key={x} position={[x, 0.012, 0.15]}>
          <boxGeometry args={[0.45, 0.005, 0.04]} />
          <meshStandardMaterial color="#f8fafc" />
        </mesh>
      ))}
      {/* Stop line */}
      <mesh position={[1.05, 0.013, LANE_Z]}>
        <boxGeometry args={[0.06, 0.005, 0.55]} />
        <meshStandardMaterial color="#f8fafc" />
      </mesh>

      <Building position={[-1.7, 0, -1.15]} size={[0.8, 1.2, 0.6]} />
      <Building position={[-0.7, 0, -1.15]} size={[0.7, 1.6, 0.6]} color="#e2e8f0" />
      <Tree position={[2.1, 0, -1.1]} scale={0.9} />

      {['#eab308', '#f97316', '#38bdf8'].map((color, i) => (
        <Car key={color} carRef={(el) => { cars.current[i] = el; }} x={QUEUE[i]} color={color} />
      ))}
      {QUEUE.map((_, i) => (
        <SoftParticles key={i} count={200} rate={on ? 10 : 45} emit={exhaust(i)} color="#6b7280" opacity={0.16}
          life={[1.8, 2.8]} size={[0.06, 0.55]} gravity={0.22} drag={0.9} turbulence={0.3} />
      ))}

      {/* Traffic signal */}
      <group position={[1.3, 0, 1.05]}>
        <mesh position={[0, 0.65, 0]}>
          <cylinderGeometry args={[0.03, 0.04, 1.3, 12]} />
          <meshStandardMaterial color="#475569" />
        </mesh>
        <mesh position={[0, 1.3, 0]}>
          <boxGeometry args={[0.16, 0.42, 0.14]} />
          <meshStandardMaterial color="#1e293b" />
        </mesh>
        <mesh position={[0, 1.42, 0.075]}>
          <sphereGeometry args={[0.045, 12, 12]} />
          <meshBasicMaterial color={on ? '#450a0a' : '#ef4444'} />
        </mesh>
        <mesh position={[0, 1.18, 0.075]}>
          <sphereGeometry args={[0.045, 12, 12]} />
          <meshBasicMaterial color={on ? '#22c55e' : '#052e16'} />
        </mesh>
      </group>

      <SensorNode position={[-0.45, 0, 1.15]} led={on ? '#7c5cff' : '#f43f5e'} />

      <Label position={[-0.95, 0.8, LANE_Z]} kind="source" align="left">{on ? 'Less exhaust' : 'Idling exhaust (PM2.5, CO)'}</Label>
      <Label position={[-0.23, 1.05, 1.15]} kind="node" align="right">SourceSense sensor</Label>
      <Label position={[1.42, 1.3, 1.05]} kind={on ? 'action' : 'waiting'} align="right">
        {on ? 'Signal retimed, queue moves' : 'Queue idling at red'}
      </Label>
    </group>
  );
}

// ── Open waste burning → sanitation and fire crew ────────────────────────────
const FIRE = new THREE.Vector3(-0.7, 0, 0.2);
const TRUCK_PARK = 1.15;

function WasteFire({ on }) {
  const flames = useRef();
  const truck = useRef();
  const glow = useRef();
  useFrame((state, rawDt) => {
    const t = state.clock.elapsedTime;
    const dt = Math.min(rawDt, 0.05);
    if (flames.current) {
      const target = on ? 0.35 : 1;
      const s = flames.current.userData.s ?? 1;
      const next = s + (target - s) * dt * 0.8;
      flames.current.userData.s = next;
      flames.current.scale.set(next, next * (0.9 + Math.sin(t * 11) * 0.1), next);
    }
    if (glow.current) glow.current.intensity = (on ? 0.5 : 1.4) + Math.sin(t * 13) * 0.3;
    if (truck.current) {
      const target = on ? TRUCK_PARK : 3.4;
      truck.current.position.x += (target - truck.current.position.x) * dt * 1.5;
      truck.current.visible = truck.current.position.x < 2.5;
    }
  });

  const emitSmoke = (o, v) => {
    o.set(FIRE.x + rand(0.4), 0.3, FIRE.z + rand(0.4));
    v.set(0.12 + Math.random() * 0.12, 0.45 + Math.random() * 0.35, rand(0.15));
  };
  const emitWater = (o, v) => {
    const x = truck.current ? truck.current.position.x : TRUCK_PARK;
    o.set(x - 0.45, 0.45, FIRE.z);
    v.set(-1.7 - Math.random() * 0.4, 0.9 + rand(0.3), rand(0.25));
  };

  return (
    <group>
      <Ground color="#ebe7e4" />
      <Building position={[-1.6, 0, -1.15]} size={[0.8, 1.0, 0.6]} color="#d6d3d1" />
      <Tree position={[0.9, 0, -1.2]} />
      {/* Waste pile */}
      <group position={FIRE}>
        {[[0, 0, 0.3, 0.2], [0.2, 0.1, 0.25, -0.4], [-0.2, -0.1, 0.28, 0.8]].map(([x, z, s, r], i) => (
          <mesh key={i} position={[x, s / 2 - 0.02, z]} rotation={[0.1, r, 0.15]}>
            <boxGeometry args={[s * 1.4, s, s]} />
            <meshStandardMaterial color={i % 2 ? '#57534e' : '#3f3f46'} roughness={1} />
          </mesh>
        ))}
        <group ref={flames} position={[0, 0.2, 0]}>
          <mesh position={[0, 0.2, 0]}>
            <coneGeometry args={[0.18, 0.5, 8]} />
            <meshBasicMaterial color="#fb923c" transparent opacity={0.9} />
          </mesh>
          <mesh position={[0.1, 0.12, 0.05]}>
            <coneGeometry args={[0.1, 0.3, 8]} />
            <meshBasicMaterial color="#facc15" />
          </mesh>
        </group>
        <pointLight ref={glow} position={[0, 0.5, 0]} color="#f97316" intensity={1.4} distance={2.5} />
      </group>
      <SoftParticles count={400} rate={on ? 18 : 65} emit={emitSmoke} color="#52525b" opacity={0.17}
        life={[2.4, 3.6]} size={[0.12, 0.95]} gravity={0.2} drag={0.7} turbulence={0.4} />

      {/* The crew arrives only once the action is dispatched */}
      <group ref={truck} position={[3.4, 0, FIRE.z]} visible={false}>
        <ServiceVehicle rotation={[0, Math.PI, 0]} body="#dc2626" beacon={on} />
      </group>
      <SoftParticles count={500} active={on} rate={160} emit={emitWater} color="#93c5fd" opacity={0.18}
        life={[0.6, 0.9]} size={[0.03, 0.2]} gravity={-2.2} drag={0.4} turbulence={0.2} />

      <SensorNode position={[0.15, 0, -1.0]} led={on ? '#7c5cff' : '#f43f5e'} />

      <Label position={[FIRE.x - 0.3, 0.8, FIRE.z]} kind="source" align="left">{on ? 'Fire being put out' : 'Open waste fire (smoke)'}</Label>
      <Label position={[0.37, 1.05, -1.0]} kind="node" align="right">SourceSense sensor</Label>
      {on
        ? <Label position={[TRUCK_PARK + 0.4, 0.55, FIRE.z]} kind="action" align="right">Fire crew on site</Label>
        : <Label position={[1.4, 0.3, 0.9]} kind="waiting">Crew not sent yet</Label>}
    </group>
  );
}

// ── Industrial stack → regulator inspection ──────────────────────────────────
const STACK = new THREE.Vector3(-0.35, 0, -0.75);
const STACK_H = 1.45;

function Factory({ on }) {
  const emitPlume = (o, v) => {
    o.set(STACK.x + rand(0.08), STACK_H, STACK.z + rand(0.08));
    v.set(0.35 + Math.random() * 0.2, 0.25 + Math.random() * 0.2, rand(0.12));
  };
  return (
    <group>
      <Ground />
      {/* Factory hall with saw-tooth roof */}
      <group position={[-1.25, 0, -0.55]}>
        <mesh position={[0, 0.4, 0]}>
          <boxGeometry args={[1.3, 0.8, 0.9]} />
          <meshStandardMaterial color="#cbd5e1" roughness={0.6} />
        </mesh>
        {[-0.43, 0, 0.43].map((x) => (
          <mesh key={x} position={[x, 0.92, 0]} rotation={[0, 0, Math.PI / 4]}>
            <boxGeometry args={[0.3, 0.3, 0.88]} />
            <meshStandardMaterial color="#94a3b8" />
          </mesh>
        ))}
      </group>
      {/* Stack */}
      <mesh position={[STACK.x, STACK_H / 2, STACK.z]}>
        <cylinderGeometry args={[0.1, 0.15, STACK_H, 16]} />
        <meshStandardMaterial color="#a8a29e" />
      </mesh>
      {[1.1, 1.3].map((y) => (
        <mesh key={y} position={[STACK.x, y, STACK.z]}>
          <cylinderGeometry args={[0.115, 0.115, 0.06, 16]} />
          <meshStandardMaterial color="#ef4444" />
        </mesh>
      ))}
      <SoftParticles count={420} rate={60} emit={emitPlume} color="#71717a" opacity={0.16}
        life={[2.6, 3.8]} size={[0.1, 0.9]} gravity={0.12} drag={0.6} turbulence={0.35} />

      {/* Gate and the inspector's van */}
      <mesh position={[0.35, 0.3, 0.25]}>
        <boxGeometry args={[0.05, 0.6, 0.05]} />
        <meshStandardMaterial color="#475569" />
      </mesh>
      {on && (
        <>
          <ServiceVehicle position={[1.15, 0, 0.45]} rotation={[0, Math.PI * 0.85, 0]} body="#f8fafc" cab="#e2e8f0" beacon />
          <PulseRing position={[STACK.x, 0.02, STACK.z]} color="#059669" radius={1.1} speed={0.5} />
        </>
      )}

      <SensorNode position={[0.9, 0, -0.85]} led={on ? '#7c5cff' : '#f43f5e'} />

      <Label position={[STACK.x - 0.15, 1.45, STACK.z]} kind="source" align="left">Stack emissions</Label>
      <Label position={[1.12, 1.05, -0.85]} kind="node" align="right">SourceSense sensor</Label>
      <Label position={[1.5, 0.55, 0.45]} kind={on ? 'action' : 'waiting'} align="right">
        {on ? 'Inspector at the gate' : 'Inspection not requested yet'}
      </Label>
    </group>
  );
}

// ── Humid haze / regional haze → public health advisory ──────────────────────
function HazyCity({ on, regional = false }) {
  // Haze has no point source: it forms everywhere at once, low over the city.
  // Regional haze is brown smog that fills the whole view and rises higher;
  // humid haze is pale mist close to the ground.
  const emitHaze = (o, v) => {
    o.set(rand(5), 0.2 + Math.random() * (regional ? 2.0 : 1.2), rand(3.2));
    v.set(0.05 + rand(0.05), rand(0.03), rand(0.05));
  };
  return (
    <group>
      <Ground />
      <Building position={[-1.7, 0, -1.0]} size={[0.6, 1.5, 0.6]} />
      <Building position={[-0.9, 0, -1.1]} size={[0.6, 1.0, 0.6]} color="#e2e8f0" />
      <Building position={[-0.15, 0, -1.2]} size={[0.6, 1.9, 0.5]} color="#d4d4d8" />
      <Tree position={[1.9, 0, -0.9]} />
      <Tree position={[-2.1, 0, -0.2]} scale={0.85} />
      <SoftParticles count={regional ? 700 : 500} rate={regional ? 120 : 90} emit={emitHaze}
        color={regional ? '#a8a29e' : '#cbd5e1'} opacity={regional ? 0.22 : 0.18}
        life={[4, 6]} size={[0.6, 1.6]} gravity={0} drag={0.3} turbulence={0.08} />

      {/* Public display board */}
      <group position={[1.2, 0, 0.55]} rotation={[0, -0.35, 0]}>
        {[-0.55, 0.55].map((x) => (
          <mesh key={x} position={[x, 0.45, 0]}>
            <cylinderGeometry args={[0.025, 0.025, 0.9, 8]} />
            <meshStandardMaterial color="#475569" />
          </mesh>
        ))}
        <mesh position={[0, 1.05, 0]}>
          <boxGeometry args={[1.5, 0.52, 0.05]} />
          <meshStandardMaterial color="#1e293b" />
        </mesh>
        <Html position={[0, 1.05, 0.03]} center zIndexRange={[5, 0]} style={{ pointerEvents: 'none' }}>
          <div className={`text-center text-[8.5px] font-bold leading-tight whitespace-nowrap ${on ? 'text-amber-300' : 'text-slate-400'}`}>
            {on ? <>HEALTH ADVISORY<br />{regional ? 'N95 outdoors, windows shut' : 'Limit time outdoors'}</> : 'No advisory'}
          </div>
        </Html>
      </group>

      <SensorNode position={[-1.0, 0, 0.9]} led={on ? '#7c5cff' : '#f43f5e'} />

      <Label position={[-0.4, 1.5, -1.0]} kind="source">
        {regional ? 'Regional haze over the whole city, no local source' : 'Humid haze, no single source'}
      </Label>
      <Label position={[-1.22, 1.05, 0.9]} kind="node" align="left">SourceSense sensor</Label>
      <Label position={[2.05, 1.05, 0.55]} kind={on ? 'action' : 'waiting'} align="right">
        {on ? 'Advisory on public boards' : 'Advisory on hold'}
      </Label>
    </group>
  );
}

// ── Clean air / source still being identified → the node keeps watching ─────────────────────
function Monitoring({ unclear }) {
  return (
    <group>
      <Ground color="#e3efe6" />
      <Building position={[-1.6, 0, -1.05]} size={[0.7, 1.3, 0.6]} />
      <Building position={[-0.75, 0, -1.15]} size={[0.6, 0.9, 0.5]} color="#e2e8f0" />
      <Tree position={[1.2, 0, -0.9]} />
      <Tree position={[1.8, 0, 0.3]} scale={0.8} />
      <Tree position={[-1.7, 0, 0.8]} scale={0.9} />
      <SensorNode position={[0, 0, 0.2]} led={unclear ? '#f59e0b' : '#10b981'} />
      <Label position={[0.22, 1.05, 0.2]} kind="node" align="right">SourceSense sensor measuring</Label>
      <Label position={[0, 0.25, 1.15]} kind={unclear ? 'waiting' : 'action'}>
        {unclear ? 'Identifying source: operator reviews first' : 'Air within limits: nothing to do'}
      </Label>
    </group>
  );
}

const SCENES = {
  construction_dust: ConstructionSite,
  vehicle_combustion: Junction,
  waste_burning: WasteFire,
  industrial_emissions: Factory,
  humid_haze: HazyCity,
  regional_haze: (props) => <HazyCity {...props} regional />,
};

export default function ActionScene3D({ classifierLabel, isRelayOn }) {
  const Scene = SCENES[classifierLabel];
  return (
    <div className="absolute inset-0">
      <Canvas camera={{ position: [0.9, 2.0, 6.3], fov: 30 }} dpr={[1, 2]} gl={{ alpha: true, antialias: true }}>
        <ambientLight intensity={0.75} />
        <directionalLight position={[8, 12, 8]} intensity={1.2} />
        {/* Lighting only, no downloaded environment map: the scene must render
            offline (venue Wi-Fi), and a failed HDR download used to crash the whole page. */}
        <hemisphereLight args={['#f5f3ff', '#cbd5e1', 0.9]} />
        <directionalLight position={[-8, 6, -6]} intensity={0.5} />
        <ContactShadows position={[0, -0.11, 0]} opacity={0.25} scale={7} blur={2.6} far={2} color="#4c1d95" />

        <group position={[0, -0.3, 0]}>
          {Scene
            ? <Scene key={classifierLabel} on={!!isRelayOn} />
            : <Monitoring unclear={classifierLabel !== 'clean'} />}
        </group>

        {/* Drag to look around within a range that keeps every label readable;
            no zoom or pan so scrolling the page never gets captured. */}
        <OrbitControls target={[0, 0.35, 0]} enableZoom={false} enablePan={false} enableDamping dampingFactor={0.08}
          minAzimuthAngle={-0.6} maxAzimuthAngle={0.75} minPolarAngle={Math.PI / 5} maxPolarAngle={Math.PI / 2.3} />
      </Canvas>
    </div>
  );
}
