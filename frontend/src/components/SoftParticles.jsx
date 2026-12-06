import { useEffect, useMemo, useRef } from 'react';
import { useFrame, useThree } from '@react-three/fiber';
import * as THREE from 'three';

// Soft, round, fading sprites for mist and smoke. Each particle grows and fades
// over its life, slows with air drag and drifts with a little turbulence, so the
// cloud reads as vapour instead of a pile of balls. Pure shader, no textures to
// download, so it works offline.

const VERT = /* glsl */ `
  attribute float aSize;
  attribute float aAlpha;
  uniform float uScale;
  varying float vAlpha;
  void main() {
    vAlpha = aAlpha;
    vec4 mv = modelViewMatrix * vec4(position, 1.0);
    gl_PointSize = aSize * uScale / max(-mv.z, 0.001);
    gl_Position = projectionMatrix * mv;
  }
`;

const FRAG = /* glsl */ `
  uniform vec3 uColor;
  varying float vAlpha;
  void main() {
    float d = length(gl_PointCoord - 0.5) * 2.0;
    if (d > 1.0) discard;
    float a = pow(1.0 - d * d, 2.2) * vAlpha;
    gl_FragColor = vec4(uColor, a);
  }
`;

const tmpO = new THREE.Vector3();
const tmpV = new THREE.Vector3();

export default function SoftParticles({
  count = 600,
  color = '#ffffff',
  active = true,
  rate = 160, // particles per second
  emit, // (origin: Vector3, velocity: Vector3) => void
  life = [1.6, 2.6], // seconds
  size = [0.12, 0.9], // world units, start → end
  opacity = 0.22,
  gravity = 0, // m/s², negative falls, positive rises
  drag = 1.2,
  turbulence = 0.35,
}) {
  const geom = useRef();
  const mat = useRef();
  const { gl, size: viewport, camera } = useThree();

  const s = useMemo(() => ({
    pos: new Float32Array(count * 3),
    vel: new Float32Array(count * 3),
    age: new Float32Array(count).fill(1e9),
    maxAge: new Float32Array(count).fill(1),
    sz: new Float32Array(count),
    al: new Float32Array(count),
    seed: Float32Array.from({ length: count }, () => Math.random() * 100),
    next: 0,
    carry: 0,
  }), [count]);

  const uniforms = useMemo(() => ({ uColor: { value: new THREE.Color(color) }, uScale: { value: 1 } }), []); // eslint-disable-line react-hooks/exhaustive-deps
  useEffect(() => { mat.current?.uniforms.uColor.value.set(color); }, [color]);

  useFrame((state, rawDt) => {
    const dt = Math.min(rawDt, window.__ssDtCap || 0.05);
    const t = state.clock.elapsedTime;
    if (mat.current) mat.current.uniforms.uScale.value = (viewport.height * gl.getPixelRatio()) / (2 * Math.tan(THREE.MathUtils.degToRad((camera.fov || 40) / 2)));

    if (active && emit) {
      s.carry += rate * dt;
      while (s.carry >= 1) {
        s.carry -= 1;
        const i = s.next;
        s.next = (s.next + 1) % count;
        tmpO.set(0, 0, 0); tmpV.set(0, 0, 0);
        emit(tmpO, tmpV);
        s.pos[i * 3] = tmpO.x; s.pos[i * 3 + 1] = tmpO.y; s.pos[i * 3 + 2] = tmpO.z;
        s.vel[i * 3] = tmpV.x; s.vel[i * 3 + 1] = tmpV.y; s.vel[i * 3 + 2] = tmpV.z;
        s.age[i] = 0;
        s.maxAge[i] = life[0] + Math.random() * (life[1] - life[0]);
      }
    }

    const damp = Math.exp(-drag * dt);
    for (let i = 0; i < count; i++) {
      if (s.age[i] >= s.maxAge[i]) { s.al[i] = 0; continue; }
      s.age[i] += dt;
      const k = Math.min(s.age[i] / s.maxAge[i], 1);
      const j = i * 3;
      const sd = s.seed[i];
      s.vel[j] = s.vel[j] * damp + Math.sin(t * 1.7 + sd) * turbulence * dt;
      s.vel[j + 1] = s.vel[j + 1] * damp + gravity * dt + Math.sin(t * 1.1 + sd * 2.3) * turbulence * 0.5 * dt;
      s.vel[j + 2] = s.vel[j + 2] * damp + Math.cos(t * 1.3 + sd * 1.7) * turbulence * dt;
      s.pos[j] += s.vel[j] * dt;
      s.pos[j + 1] += s.vel[j + 1] * dt;
      s.pos[j + 2] += s.vel[j + 2] * dt;
      const grow = 1 - (1 - k) * (1 - k);
      s.sz[i] = size[0] + (size[1] - size[0]) * grow;
      const fadeIn = Math.min(k / 0.12, 1);
      s.al[i] = opacity * fadeIn * Math.pow(1 - k, 1.4);
    }

    const g = geom.current;
    if (g) {
      g.attributes.position.needsUpdate = true;
      g.attributes.aSize.needsUpdate = true;
      g.attributes.aAlpha.needsUpdate = true;
    }
  });

  return (
    <points frustumCulled={false}>
      <bufferGeometry ref={geom}>
        <bufferAttribute attach="attributes-position" args={[s.pos, 3]} />
        <bufferAttribute attach="attributes-aSize" args={[s.sz, 1]} />
        <bufferAttribute attach="attributes-aAlpha" args={[s.al, 1]} />
      </bufferGeometry>
      <shaderMaterial ref={mat} vertexShader={VERT} fragmentShader={FRAG} uniforms={uniforms} transparent depthWrite={false} />
    </points>
  );
}
