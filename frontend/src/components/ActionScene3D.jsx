import React, { useRef } from 'react';
import { Canvas, useFrame } from '@react-three/fiber';
import { OrbitControls, Sphere, Cylinder, Box, ContactShadows } from '@react-three/drei';
import SoftParticles from './SoftParticles';
import * as THREE from 'three';

// --- Mini Water Sprinkler (Mist Cannon) ---
const UP = new THREE.Vector3(0, 0, 1);
const NOZZLE = new THREE.Vector3(0, 0, 0.62);

function MiniWaterSprinkler({ isRelayOn, intensity = 75 }) {
  const turbine = useRef();
  const level = Math.max(20, Math.min(100, intensity)) / 100;

  // A real mist cannon sweeps slowly from side to side while it sprays.
  useFrame((state) => {
    if (!turbine.current) return;
    const target = isRelayOn ? Math.sin(state.clock.elapsedTime * 0.45) * 0.55 : 0;
    turbine.current.rotation.y += (target - turbine.current.rotation.y) * 0.05;
  });

  // Droplets leave the nozzle in a narrow cone, slow down in the air, sink a
  // little and spread into a soft cloud.
  const emit = (o, v) => {
    const m = turbine.current?.matrix;
    if (!m) return;
    o.copy(NOZZLE).applyMatrix4(m);
    o.x += (Math.random() - 0.5) * 0.25; o.y += (Math.random() - 0.5) * 0.25;
    v.copy(UP).transformDirection(m);
    const speed = (2.2 + Math.random() * 1.2) * (0.75 + level * 0.4);
    v.multiplyScalar(speed);
    v.x += (Math.random() - 0.5) * 0.9;
    v.y += (Math.random() - 0.5) * 0.45 + 0.55;
    v.z += (Math.random() - 0.5) * 0.4;
  };

  return (
    <group position={[0, -1, 0]}>
      {/* Heavy Steel Base Plate */}
      <Box args={[1.4, 0.15, 1.4]} position={[0, 0.08, 0]}>
        <meshStandardMaterial color="#475569" metalness={0.7} roughness={0.3} />
      </Box>

      {/* Support Arm */}
      <Box args={[0.3, 1.2, 0.3]} position={[0, 0.7, -0.2]}>
        <meshStandardMaterial color="#64748b" metalness={0.8} roughness={0.2} />
      </Box>

      {/* Mist Cannon Turbine */}
      <group ref={turbine} position={[0, 1.4, 0]} rotation={[-0.2, 0, 0]}>
        {/* Outer casing */}
        <Cylinder args={[0.5, 0.4, 1.2, 32]} rotation={[Math.PI / 2, 0, 0]}>
          <meshStandardMaterial color="#e2e8f0" metalness={0.6} roughness={0.2} />
        </Cylinder>
        {/* Inner nozzle */}
        <Cylinder args={[0.45, 0.35, 1.21, 32]} rotation={[Math.PI / 2, 0, 0]}>
          <meshStandardMaterial color="#1e293b" metalness={0.5} roughness={0.4} />
        </Cylinder>

        {/* Status Indicator */}
        <Sphere args={[0.08, 16, 16]} position={[0, 0.55, 0]}>
          <meshBasicMaterial color={isRelayOn ? '#7c5cff' : '#94a3b8'} />
        </Sphere>
        {isRelayOn && <pointLight position={[0, 0.7, 0]} color="#7c5cff" intensity={2} distance={4} />}
      </group>

      {/* Mist: a dense fine spray plus a wide, slow haze that lingers */}
      <SoftParticles count={900} active={isRelayOn} rate={220 + level * 200} emit={emit}
        color="#9dbad6" opacity={0.13} life={[1.2, 2.0]} size={[0.04, 0.42]} gravity={-0.5} drag={1.1} turbulence={0.6} />
      <SoftParticles count={360} active={isRelayOn} rate={70 + level * 60} emit={emit}
        color="#b4c9de" opacity={0.08} life={[2.2, 3.4]} size={[0.2, 1.2]} gravity={-0.12} drag={1.6} turbulence={0.8} />
    </group>
  );
}

// --- Traffic Advisory Scene ---
const EXHAUST = new THREE.Vector3(0.32, 0.72, -0.5);

function TrafficAdvisoryScene({ isRelayOn }) {
  const groupRef = useRef();
  const car = useRef();

  useFrame((state, dt) => {
    if (car.current) {
      // The car keeps driving; it slows down while the advisory is active.
      const speed = isRelayOn ? 0.6 : 1.4;
      let x = car.current.position.x + speed * Math.min(dt, 0.05);
      if (x > 2.6) x = -2.6;
      car.current.position.x = x;
    }
  });

  // Diesel exhaust: warm, rises, spreads and thins out.
  const emitExhaust = (o, v) => {
    o.copy(EXHAUST);
    o.y += (Math.random() - 0.5) * 0.05;
    v.set(-0.35 - Math.random() * 0.25, 0.35 + Math.random() * 0.3, (Math.random() - 0.5) * 0.2);
  };

  return (
    <group ref={groupRef} position={[0, -0.6, 0]} rotation={[0, -Math.PI / 4, 0]} scale={0.5}>
      {/* Road Base */}
      <Box args={[6, 0.1, 2.5]} position={[0, 0, 0]}>
        <meshStandardMaterial color="#64748b" roughness={0.6} />
      </Box>
      {/* Road Markings */}
      <Box args={[5.8, 0.12, 0.05]} position={[0, 0, 0]}>
        <meshStandardMaterial color="#ffffff" emissive="#ffffff" emissiveIntensity={0.8} />
      </Box>

      {/* Building 1 */}
      <group position={[-1.5, 1.5, -1.8]}>
        <Box args={[0.9, 3, 0.9]}>
          <meshStandardMaterial color="#334155" roughness={0.3} metalness={0.2} />
        </Box>
        {Array.from({ length: 5 }).map((_, i) => (
          <Box key={`w1-${i}`} args={[0.1, 0.2, 0.95]} position={[0.4, -1 + i * 0.5, 0]}>
            <meshStandardMaterial color="#38bdf8" emissive="#38bdf8" emissiveIntensity={0.5} />
          </Box>
        ))}
      </group>

      {/* Building 2 */}
      <group position={[-0.2, 1.8, -1.5]}>
        <Box args={[0.8, 3.6, 0.8]}>
          <meshStandardMaterial color="#f1f5f9" roughness={0.2} metalness={0.1} />
        </Box>
        <Box args={[0.9, 0.2, 0.9]} position={[0, 1.7, 0]}>
          <meshStandardMaterial color="#cbd5e1" />
        </Box>
        {Array.from({ length: 8 }).map((_, i) => (
          <Box key={`w2-${i}`} args={[0.85, 0.1, 0.1]} position={[0, -1.2 + i * 0.4, 0.4]}>
            <meshStandardMaterial color="#94a3b8" />
          </Box>
        ))}
      </group>

      {/* Building 3 */}
      <group position={[1.2, 1, -1.2]}>
        <Cylinder args={[0.7, 0.7, 2, 32]}>
          <meshStandardMaterial color="#e2e8f0" roughness={0.2} metalness={0.3} />
        </Cylinder>
        <Cylinder args={[0.72, 0.72, 0.05, 32]} position={[0, 0.5, 0]}>
          <meshStandardMaterial color="#7c5cff" emissive="#7c5cff" emissiveIntensity={0.6} />
        </Cylinder>
      </group>

      {/* Truck exhaust */}
      <SoftParticles count={240} rate={55} emit={emitExhaust} color="#7a8291" opacity={0.15}
        life={[2.0, 3.2]} size={[0.06, 0.6]} gravity={0.25} drag={0.9} turbulence={0.35} />

      {/* Yellow Car */}
      <group ref={car} position={[-1.2, 0.2, 0.6]}>
        <Box args={[0.7, 0.2, 0.35]} position={[0, 0, 0]}>
          <meshStandardMaterial color="#eab308" />
        </Box>
        <Box args={[0.4, 0.15, 0.3]} position={[-0.05, 0.15, 0]}>
          <meshStandardMaterial color="#1e293b" />
        </Box>
        <Cylinder args={[0.08, 0.08, 0.4]} rotation={[Math.PI / 2, 0, 0]} position={[-0.2, -0.1, 0]}>
          <meshStandardMaterial color="#0f172a" />
        </Cylinder>
        <Cylinder args={[0.08, 0.08, 0.4]} rotation={[Math.PI / 2, 0, 0]} position={[0.2, -0.1, 0]}>
          <meshStandardMaterial color="#0f172a" />
        </Cylinder>
      </group>

      {/* Truck */}
      <group position={[1.2, 0.35, -0.5]}>
        <Box args={[0.5, 0.4, 0.4]} position={[0.6, -0.05, 0]}>
          <meshStandardMaterial color="#f97316" />
        </Box>
        <Box args={[1.2, 0.6, 0.45]} position={[-0.25, 0.05, 0]}>
          <meshStandardMaterial color="#334155" />
        </Box>

      </group>

      {/* Traffic Light */}
      <group position={[2.5, 0, 1.2]} rotation={[0, Math.PI / 4, 0]}>
        <Cylinder args={[0.04, 0.05, 2.5, 16]} position={[0, 1.25, 0]}>
          <meshStandardMaterial color="#475569" metalness={0.5} roughness={0.2} />
        </Cylinder>
        <Box args={[0.3, 0.9, 0.3]} position={[-0.7, 2.1, 0]}>
          <meshStandardMaterial color="#1e293b" roughness={0.8} />
        </Box>

        {/* Red Light */}
        <Sphere args={[0.09, 16, 16]} position={[-0.7, 2.4, 0.18]}>
          <meshBasicMaterial color={isRelayOn ? "#dc2626" : "#450a0a"} />
        </Sphere>
        {isRelayOn && <pointLight position={[-0.7, 2.4, 0.3]} color="#dc2626" intensity={3} distance={5} />}

        {/* Yellow Light */}
        <Sphere args={[0.09, 16, 16]} position={[-0.7, 2.1, 0.18]}>
          <meshBasicMaterial color={!isRelayOn ? "#d97706" : "#422006"} />
        </Sphere>
        {!isRelayOn && <pointLight position={[-0.7, 2.1, 0.3]} color="#d97706" intensity={1.5} distance={3} />}

        {/* Green Light */}
        <Sphere args={[0.09, 16, 16]} position={[-0.7, 1.8, 0.18]}>
          <meshBasicMaterial color="#065f46" />
        </Sphere>
      </group>
    </group>
  );
}

// --- Emergency Siren ---
function EmergencySiren({ isRelayOn }) {
  const lightRef = useRef();
  const groupRef = useRef();

  const ember = useRef();
  useFrame((state, dt) => {
    const t = state.clock.elapsedTime;
    if (isRelayOn) {
      if (lightRef.current) lightRef.current.intensity = 2 + Math.sin(t * 8) * 1.5;
      if (groupRef.current) groupRef.current.rotation.y += Math.min(dt, 0.05) * 4;
    } else if (lightRef.current) {
      lightRef.current.intensity = 0;
    }
    // Embers flicker like a real fire.
    if (ember.current) ember.current.intensity = 1.2 + Math.sin(t * 13) * 0.3 + Math.sin(t * 7.3) * 0.3;
  });

  // Smoke from the burning waste pile: dark, buoyant, billowing.
  const emitSmoke = (o, v) => {
    o.set(-1.05 + (Math.random() - 0.5) * 0.3, 0.2, 0.8 + (Math.random() - 0.5) * 0.3);
    v.set((Math.random() - 0.5) * 0.15 + 0.08, 0.45 + Math.random() * 0.35, (Math.random() - 0.5) * 0.15);
  };

  return (
    <group position={[0, -0.5, 0]}>
      <Cylinder args={[0.8, 0.8, 0.3, 32]} position={[0, 0.15, 0]}>
        <meshStandardMaterial color="#475569" />
      </Cylinder>
      <group ref={groupRef} position={[0, 0.7, 0]}>
        <Cylinder args={[0.6, 0.6, 1, 32]} transparent opacity={0.6}>
          <meshPhysicalMaterial color={isRelayOn ? "#dc2626" : "#94a3b8"} transmission={0.5} roughness={0.2} />
        </Cylinder>
        <Box args={[0.2, 0.8, 0.2]} position={[0, 0, 0]}>
          <meshStandardMaterial color="#1e293b" />
        </Box>
        <pointLight ref={lightRef} color={isRelayOn ? "#dc2626" : "#000000"} distance={5} intensity={isRelayOn ? 1.5 : 0} />
      </group>
      <Cylinder args={[0.8, 0.8, 0.1, 32]} position={[0, 1.25, 0]}>
        <meshStandardMaterial color="#475569" />
      </Cylinder>

      {/* Burning waste pile beside the siren */}
      <group position={[-1.05, 0, 0.8]}>
        <Box args={[0.32, 0.18, 0.26]} position={[0, 0.06, 0]} rotation={[0, 0.4, 0.1]}>
          <meshStandardMaterial color="#3f3f46" roughness={1} />
        </Box>
        <Box args={[0.24, 0.14, 0.3]} position={[0.14, 0.05, 0.1]} rotation={[0.2, -0.3, 0]}>
          <meshStandardMaterial color="#57534e" roughness={1} />
        </Box>
        <Sphere args={[0.09, 12, 12]} position={[0.02, 0.15, 0.02]}>
          <meshBasicMaterial color="#fb923c" />
        </Sphere>
        <pointLight ref={ember} position={[0, 0.3, 0]} color="#f97316" intensity={1.2} distance={2} />
      </group>
      <SoftParticles count={320} rate={60} emit={emitSmoke} color="#6b7280" opacity={0.15}
        life={[2.4, 3.6]} size={[0.12, 0.95]} gravity={0.2} drag={0.7} turbulence={0.45} />
    </group>
  );
}

// --- Magnifying Glass ---
function MagnifyingGlass() {
  const groupRef = useRef();

  useFrame((state) => {
    const t = state.clock.elapsedTime;
    if (groupRef.current) {
      groupRef.current.position.y = 0.35 + Math.sin(t * 1.2) * 0.06;
      groupRef.current.rotation.y = Math.sin(t * 0.5) * 0.35;
    }
  });

  return (
    <group position={[0, 0.35, 0]} ref={groupRef} scale={0.72}>
      {/* Outer Rim Main */}
      <mesh>
        <torusGeometry args={[0.9, 0.12, 64, 128]} />
        <meshStandardMaterial color="#cbd5e1" metalness={0.9} roughness={0.1} />
      </mesh>
      {/* Lens */}
      <mesh rotation={[Math.PI / 2, 0, 0]} scale={[1, 0.18, 1]}>
        <sphereGeometry args={[0.84, 64, 64]} />
        <meshPhysicalMaterial
          color="#bae6fd"
          transmission={0.95}
          opacity={1}
          transparent
          roughness={0}
          metalness={0.1}
          ior={1.4}
          thickness={1.5}
        />
      </mesh>
      {/* Handle */}
      <group position={[0.9 * 0.707, 0.9 * -0.707, 0]} rotation={[0, 0, Math.PI / 4]}>
        <mesh position={[0, -0.9, 0]}>
          <cylinderGeometry args={[0.14, 0.19, 1.2, 32]} />
          <meshStandardMaterial color="#7c5cff" metalness={0.3} roughness={0.2} />
        </mesh>
      </group>
    </group>
  );
}

// Soft contact shadow under every scene so each one sits on the same "floor"
// without a heavy disc (rendered locally, no downloads).
function Stage() {
  return <ContactShadows position={[0, -0.62, 0]} opacity={0.32} scale={5} blur={2.6} far={2.2} color="#4c1d95" />;
}

const SCENES = {
  construction_dust: 'sprinkler',
  vehicle_combustion: 'traffic',
  waste_burning: 'siren',
};

export default function ActionScene3D({ classifierLabel, isRelayOn, intensity = 75 }) {
  // Industrial emissions → inspection; clean air, haze and unknown → monitoring. Both use the lens.
  const scene = SCENES[classifierLabel] || 'lens';
  return (
    <div className="absolute inset-0">
      <Canvas camera={{ position: [3.4, 2.4, 4.6], fov: 38 }} dpr={[1, 2]} gl={{ alpha: true, antialias: true }}>
        <ambientLight intensity={0.75} />
        <directionalLight position={[8, 12, 8]} intensity={1.2} />
        {/* Lighting only, no downloaded environment map: the scene must render
            offline (venue Wi-Fi), and a failed HDR download used to crash the whole page. */}
        <hemisphereLight args={['#f5f3ff', '#cbd5e1', 0.9]} />
        <directionalLight position={[-8, 6, -6]} intensity={0.5} />

        <Stage />
        {scene === 'sprinkler' && <MiniWaterSprinkler isRelayOn={isRelayOn} intensity={intensity} />}
        {scene === 'traffic' && <TrafficAdvisoryScene isRelayOn={isRelayOn} />}
        {scene === 'siren' && <EmergencySiren isRelayOn={isRelayOn} />}
        {scene === 'lens' && <MagnifyingGlass />}

        {/* Drag to look around; no zoom or pan so scrolling the page never gets captured. */}
        <OrbitControls enableZoom={false} enablePan={false} enableDamping dampingFactor={0.08}
          autoRotate autoRotateSpeed={0.6} minPolarAngle={Math.PI / 5} maxPolarAngle={Math.PI / 2.2} />
      </Canvas>
    </div>
  );
}
