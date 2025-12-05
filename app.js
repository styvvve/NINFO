console.log('app.js module chargé');
// Use esm.sh which rewrites sub-module imports so the browser can resolve "three"
import * as THREE from 'https://esm.sh/three@0.158.0';
import { OrbitControls } from 'https://esm.sh/three@0.158.0/examples/jsm/controls/OrbitControls.js';
import { GLTFLoader } from 'https://esm.sh/three@0.158.0/examples/jsm/loaders/GLTFLoader.js';

const loadingEl = document.getElementById('loading');

const scene = new THREE.Scene();
scene.background = new THREE.Color(0x222222);

const camera = new THREE.PerspectiveCamera(45, window.innerWidth / window.innerHeight, 0.1, 1000);
camera.position.set(0, 1.5, 3);

const renderer = new THREE.WebGLRenderer({ antialias: true });
renderer.setSize(window.innerWidth, window.innerHeight);
renderer.setPixelRatio(Math.min(window.devicePixelRatio, 2));
document.body.appendChild(renderer.domElement);

const hemi = new THREE.HemisphereLight(0xffffff, 0x444444, 1.2);
hemi.position.set(0, 1, 0);
scene.add(hemi);

const dir = new THREE.DirectionalLight(0xffffff, 1);
dir.position.set(5, 10, 7.5);
dir.castShadow = true;
scene.add(dir);

const controls = new OrbitControls(camera, renderer.domElement);
controls.enableDamping = true;
// For keyboard FPS-style movement we disable mouse rotation to avoid conflicts
controls.enableRotate = false;
controls.enablePan = false;

const loader = new GLTFLoader();
const MODEL_PATH = './models/model.glb';

// Interaction / picking variables
const raycaster = new THREE.Raycaster();
const pointer = new THREE.Vector2();
let INTERSECTED = null;
const interactiveObjects = [];
let mixer = null;
// Interaction distance for the 'Tour' mesh (units)
const interactDistance = 3.0;

// Laser-game variables
const enemies = [];
let score = 0;
const scoreEl = document.createElement('div');
scoreEl.style.position = 'fixed';
scoreEl.style.right = '10px';
scoreEl.style.top = '10px';
scoreEl.style.zIndex = 2000;
scoreEl.style.color = '#fff';
scoreEl.style.background = 'rgba(0,0,0,0.6)';
scoreEl.style.padding = '6px 10px';
scoreEl.style.borderRadius = '6px';
scoreEl.style.fontFamily = 'sans-serif';
scoreEl.style.fontSize = '14px';
scoreEl.textContent = 'Score: 0';
document.body.appendChild(scoreEl);

const spawnIntervalMs = 8000; // spawn enemy every 6s (reduced frequency)
let spawnTimerId = null;

// Quest system: player must access the 'Tour' before the game (spawning/shooting) starts
const quest = {
  id: 'reach_tour',
  title: 'Accéder à la salle des serveurs',
  description: "Accédez à l’ordinateur principal et désinstallez les logiciels des GCT à licence payante.",
  completed: false
};
// Second quest: must access the 'Ecran' after completing the first quest
const quest2 = {
  id: 'reach_ecran',
  title: 'Accéder à la salle des serveurs',
  description: "Rendez-vous dans la salle où se touve le parc informatique jugé obsolète et insérez-y la clé USB.",
  completed: false,
  locked: true
};

const quest2El = document.createElement('div');
quest2El.style.position = 'fixed';
quest2El.style.left = '10px';
quest2El.style.bottom = '48px';
quest2El.style.zIndex = 2000;
quest2El.style.color = '#fff';
quest2El.style.background = 'rgba(0,0,0,0.45)';
quest2El.style.padding = '6px 10px';
quest2El.style.borderRadius = '6px';
quest2El.style.fontFamily = 'sans-serif';
quest2El.style.fontSize = '13px';
quest2El.textContent = `Quête: ${quest2.title} — Verrouillée (débloquée après la première quête)`;
document.body.appendChild(quest2El);

const questEl = document.createElement('div');
questEl.style.position = 'fixed';
questEl.style.left = '10px';
questEl.style.bottom = '10px';
questEl.style.zIndex = 2000;
questEl.style.color = '#fff';
questEl.style.background = 'rgba(0,0,0,0.6)';
questEl.style.padding = '8px 12px';
questEl.style.borderRadius = '6px';
questEl.style.fontFamily = 'sans-serif';
questEl.style.fontSize = '14px';
questEl.textContent = `Quête: ${quest.title} — ${quest.description}`;
document.body.appendChild(questEl);

const msgEl = document.createElement('div');
msgEl.style.position = 'fixed';
msgEl.style.left = '50%';
msgEl.style.transform = 'translateX(-50%)';
msgEl.style.top = '12px';
msgEl.style.zIndex = 2001;
msgEl.style.color = '#fff';
msgEl.style.background = 'rgba(0,0,0,0.6)';
msgEl.style.padding = '6px 10px';
msgEl.style.borderRadius = '6px';
msgEl.style.fontFamily = 'sans-serif';
msgEl.style.fontSize = '13px';
msgEl.style.display = 'none';
document.body.appendChild(msgEl);

function showMessage(text, duration = 1800) {
  msgEl.textContent = text;
  msgEl.style.display = '';
  clearTimeout(msgEl._hideTimeout);
  msgEl._hideTimeout = setTimeout(() => { msgEl.style.display = 'none'; }, duration);
}

// Variables partagées pour orientation caméra
let modelCenter = new THREE.Vector3(0, 0, 0);
let modelSize = 1;
let tourMesh = null; // store reference to Tour mesh for positioning

loader.load(MODEL_PATH, (gltf) => {
  const model = gltf.scene;
  scene.add(model);

  // setup animations if present
  if (gltf.animations && gltf.animations.length) {
    mixer = new THREE.AnimationMixer(model);
    gltf.animations.forEach((clip) => {
      mixer.clipAction(clip);
    });
  }

  // collect interactive meshes and mark the mesh named "Tour" and "SERVEUR"
  model.traverse((child) => {
    if (child.isMesh) {
      interactiveObjects.push(child);
      // save original emissive if available
      if (child.material && child.material.emissive) {
        child.userData._origEmissive = child.material.emissive.clone();
      }
      if (child.name === 'Tour') {
        child.userData.isTour = true;
        tourMesh = child; // store reference
      }
      if (child.name === 'SERVEUR') {
        tourMesh = child; // use SERVEUR as spawn point instead
      }
      if (child.name === 'Ecran') child.userData.isEcran = true;
      child.castShadow = true;
      child.receiveShadow = true;
    }
  });

  const box = new THREE.Box3().setFromObject(model);
  // store center/size for later orientation changes
  modelSize = box.getSize(new THREE.Vector3()).length();
  modelCenter = box.getCenter(new THREE.Vector3());

  // configure camera defaults based on model size
  camera.near = Math.max(0.01, modelSize / 100);
  camera.far = modelSize * 100;
  camera.updateProjectionMatrix();

  // Position camera next to the SERVEUR if it exists, otherwise use default
  if (tourMesh) {
    const tourWorldPos = new THREE.Vector3();
    tourMesh.getWorldPosition(tourWorldPos);
    // position camera to the side, at eye level (1.6 units high), looking straight ahead
    camera.position.set(tourWorldPos.x + 1.2, 1.6, tourWorldPos.z);
    camera.lookAt(tourWorldPos.x + 1.2, 1.6, tourWorldPos.z - 10);
    controls.target.copy(new THREE.Vector3(tourWorldPos.x + 1.2, 1.6, tourWorldPos.z - 10));
  } else {
    // fallback to default orientation
    setCameraOrientation('auto');
  }

  controls.update();

  loadingEl.style.display = 'none';
}, (xhr) => {
  if (xhr.total) loadingEl.textContent = 'Chargement: ' + Math.round((xhr.loaded / xhr.total) * 100) + '%';
}, (error) => {
  loadingEl.textContent = 'Erreur de chargement';
  console.error(error);
});

// Read ?cam= preset from URL
const urlParams = new URLSearchParams(window.location.search);
const camParam = urlParams.get('cam');
if (camParam) {
  // If model isn't loaded yet, this will reposition when model is ready (setCameraOrientation is safe)
  setTimeout(() => setCameraOrientation(camParam), 50);
}

/**
 * Set camera to a preset orientation relative to the model bounding box center.
 * Presets: 'auto', 'front', 'back', 'left', 'right', 'top', 'bottom', 'isometric'
 */
function setCameraOrientation(preset) {
  const center = modelCenter.clone();
  const size = Math.max( modelSize, 0.1 );

  // distance calculation similar to earlier logic
  const fov = camera.fov * (Math.PI / 180);
  const distance = Math.abs(size / (2 * Math.tan(fov / 2))) * 1.5;

  let dir = new THREE.Vector3();
  switch ((preset || 'auto').toLowerCase()) {
    case 'front':
      dir.set(0, 0, 1);
      break;
    case 'back':
      dir.set(0, 0, -1);
      break;
    case 'left':
      dir.set(-1, 0, 0);
      break;
    case 'right':
      dir.set(1, 0, 0);
      break;
    case 'top':
      dir.set(0, 1, 0);
      break;
    case 'bottom':
      dir.set(0, -1, 0);
      break;
    case 'isometric':
      dir.set(1, 1, 1).normalize();
      break;
    case 'auto':
    default:
      // default to camera's current forward direction projected from current position
      dir.copy(camera.position).sub(center).normalize();
      break;
  }

  // compute new camera position
  const newPos = center.clone().add(dir.clone().multiplyScalar(distance));

  camera.position.copy(newPos);
  camera.lookAt(center);
  controls.target.copy(center);
  controls.update();
}

// Small UI to choose orientation quickly
function createCameraUI() {
  const container = document.createElement('div');
  container.style.position = 'fixed';
  container.style.left = '10px';
  container.style.top = '10px';
  container.style.zIndex = 1000;
  container.style.background = 'rgba(0,0,0,0.5)';
  container.style.color = '#fff';
  container.style.padding = '6px';
  container.style.borderRadius = '4px';
  container.style.fontFamily = 'sans-serif';
  container.style.fontSize = '13px';

  const select = document.createElement('select');
  ['auto','front','back','left','right','top','bottom','isometric'].forEach(opt => {
    const o = document.createElement('option');
    o.value = opt;
    o.textContent = opt;
    select.appendChild(o);
  });
  select.value = 'auto';
  select.addEventListener('change', () => setCameraOrientation(select.value));

  const reset = document.createElement('button');
  reset.textContent = 'Reset';
  reset.style.marginLeft = '8px';
  reset.addEventListener('click', () => setCameraOrientation('auto'));

  container.appendChild(select);
  container.appendChild(reset);
  document.body.appendChild(container);
}

createCameraUI();

// -------------------------
// FPS-style keyboard controls
// -------------------------
const clock = new THREE.Clock();
let moveForward = false;
let moveBackward = false;
let rotateLeft = false;
let rotateRight = false;
const moveSpeed = 2.5; // units per second
const rotateSpeed = Math.PI; // radians per second

function onKeyDown(e) {
  switch (e.code) {
    case 'ArrowUp':
    case 'KeyZ': // optional: Z for AZERTY
      moveForward = true; e.preventDefault(); break;
    case 'ArrowDown':
    case 'KeyS':
      moveBackward = true; e.preventDefault(); break;
    case 'ArrowLeft':
    case 'KeyQ':
      rotateLeft = true; e.preventDefault(); break;
    case 'ArrowRight':
    case 'KeyD':
      rotateRight = true; e.preventDefault(); break;
    case 'Space':
      // shoot from center when space pressed
      shootCenter();
      e.preventDefault(); break;
  }
}

function onKeyUp(e) {
  switch (e.code) {
    case 'ArrowUp':
    case 'KeyZ':
      moveForward = false; break;
    case 'ArrowDown':
    case 'KeyS':
      moveBackward = false; break;
    case 'ArrowLeft':
    case 'KeyQ':
      rotateLeft = false; break;
    case 'ArrowRight':
    case 'KeyD':
      rotateRight = false; break;
  }
}

window.addEventListener('keydown', onKeyDown);
window.addEventListener('keyup', onKeyUp);

// --- Interaction helpers (picking & click handlers) ---
function setHighlight(mesh) {
  if (!mesh || !mesh.material) return;
  if (mesh.material.emissive) {
    mesh.material.emissive.setHex(0x3366ff);
  } else if (mesh.material.color) {
    mesh.material.color.offsetHSL(0, 0, 0.1);
  }
}

function restoreHighlight(mesh) {
  if (!mesh || !mesh.material) return;
  if (mesh.userData._origEmissive && mesh.material.emissive) {
    mesh.material.emissive.copy(mesh.userData._origEmissive);
  }
}

function onPointerMove(e) {
  const rect = renderer.domElement.getBoundingClientRect();
  pointer.x = ((e.clientX - rect.left) / rect.width) * 2 - 1;
  pointer.y = - ((e.clientY - rect.top) / rect.height) * 2 + 1;

  raycaster.setFromCamera(pointer, camera);
  const hits = raycaster.intersectObjects(interactiveObjects, true);

  // Only highlight and show pointer when hovering the mesh named 'Tour'
  if (hits.length > 0) {
    const hit = hits[0].object;
    const isTour = !!hit.userData.isTour;
    const isEcran = !!hit.userData.isEcran;
    if (isTour || isEcran) {
      // allow highlight / pointer only when camera is close enough
      const worldPos = new THREE.Vector3();
      hit.getWorldPosition(worldPos);
      const dist = worldPos.distanceTo(camera.position);
      let allowed = false;
      if (isTour) allowed = dist <= interactDistance;
      if (isEcran) allowed = (quest.completed && dist <= interactDistance);

      if (allowed) {
        if (INTERSECTED !== hit) {
          if (INTERSECTED) restoreHighlight(INTERSECTED);
          INTERSECTED = hit;
          setHighlight(INTERSECTED);
        }
        renderer.domElement.style.cursor = 'pointer';
      } else {
        if (INTERSECTED) { restoreHighlight(INTERSECTED); INTERSECTED = null; }
        renderer.domElement.style.cursor = '';
      }
    } else {
      if (INTERSECTED) { restoreHighlight(INTERSECTED); INTERSECTED = null; }
      renderer.domElement.style.cursor = '';
    }
  } else {
    if (INTERSECTED) restoreHighlight(INTERSECTED);
    INTERSECTED = null;
    renderer.domElement.style.cursor = '';
  }
}

function onClick(e) {
  const rect = renderer.domElement.getBoundingClientRect();
  pointer.x = ((e.clientX - rect.left) / rect.width) * 2 - 1;
  pointer.y = - ((e.clientY - rect.top) / rect.height) * 2 + 1;

  raycaster.setFromCamera(pointer, camera);
  const hits = raycaster.intersectObjects(interactiveObjects, true);
  if (hits.length === 0) return;

  const obj = hits[0].object;
  console.log('Clic sur :', obj.name || obj.id);
  // If we clicked an enemy, register a hit
  if (obj.userData.isEnemy) {
    // increment score and remove enemy
    score += 1;
    updateScore();
    showHitEffect(hits[0].point);
    removeEnemy(obj);
    return;
  }

  // If we clicked the 'Ecran' object
  if (obj.userData.isEcran) {
    if (!quest.completed) {
      showMessage('Quête verrouillée — accédez d\'abord à la Tour');
      return;
    }
    const worldPosE = new THREE.Vector3();
    obj.getWorldPosition(worldPosE);
    const distE = worldPosE.distanceTo(camera.position);
    if (distE <= interactDistance) {
      if (!quest2.completed) {
        quest2.completed = true;
        quest2.locked = false;
        quest2El.textContent = `Quête: ${quest2.title} — Terminée`;
        showMessage('Quête 2 accomplie !');
      }
      const ecranUrl = 'https://example.com/ecran';
      window.open(ecranUrl, '_blank');
    } else {
      console.log('Trop loin pour interagir avec l\'Ecran (distance:', distE.toFixed(2), ')');
    }
    return;
  }

  // Only respond when clicking the mesh named 'Tour'
  if (obj.userData.isTour) {
    // only allow opening the page when camera is near the Tour
    const worldPos = new THREE.Vector3();
    obj.getWorldPosition(worldPos);
    const dist = worldPos.distanceTo(camera.position);
    if (dist <= interactDistance) {
      // complete quest if not done
      if (!quest.completed) {
        quest.completed = true;
        questEl.textContent = `Quête: ${quest.title} — Terminée`;
        showMessage('Quête accomplie ! Le jeu commence...');
        // unlock quest2 and start spawning enemies now that quest is complete
        quest2.locked = false;
        quest2El.textContent = `Quête: ${quest2.title} — ${quest2.description}`;
        startSpawning();
      }
      const targetUrl = 'https://example.com';
      window.open(targetUrl, '_blank');
    } else {
      // optional: give brief feedback
      console.log('Trop loin pour interagir avec la Tour (distance:', dist.toFixed(2), ')');
    }
  }
}

renderer.domElement.addEventListener('pointermove', onPointerMove);
renderer.domElement.addEventListener('click', onClick);

// --- Laser game functions: spawn enemies, shoot, effects ---
function updateScore() {
  scoreEl.textContent = 'Score: ' + score;
}

function createEnemySprite() {
  const size = 128;
  const canvas = document.createElement('canvas');
  canvas.width = size; canvas.height = size;
  const ctx = canvas.getContext('2d');
  // background transparent
  ctx.clearRect(0, 0, size, size);
  // draw a simple enemy face (red circle with eyes)
  ctx.fillStyle = '#ff3333';
  ctx.beginPath(); ctx.arc(size/2, size/2, size*0.4, 0, Math.PI*2); ctx.fill();
  ctx.fillStyle = '#000'; ctx.beginPath(); ctx.arc(size*0.4, size*0.45, size*0.06, 0, Math.PI*2); ctx.fill();
  ctx.beginPath(); ctx.arc(size*0.6, size*0.45, size*0.06, 0, Math.PI*2); ctx.fill();
  ctx.fillStyle = '#fff'; ctx.fillRect(size*0.33, size*0.6, size*0.34, size*0.08);

  const tex = new THREE.CanvasTexture(canvas);
  const mat = new THREE.SpriteMaterial({ map: tex, transparent: true });
  const sprite = new THREE.Sprite(mat);
  // slightly larger enemy sprite
  sprite.scale.set(1.6, 1.6, 1.6);
  sprite.userData.isEnemy = true;
  sprite.userData.spawnTime = performance.now();
  return sprite;
}

function createEnemySpriteFromFile(url) {
  const texLoader = new THREE.TextureLoader();
  const tex = texLoader.load(url);
  const mat = new THREE.SpriteMaterial({ map: tex, transparent: true });
  const sprite = new THREE.Sprite(mat);
  sprite.scale.set(0, 0, 0); // start at scale 0 for animation
  sprite.userData.isEnemy = true;
  sprite.userData.spawnTime = performance.now();
  sprite.userData.isSpawning = true; // flag for spawn animation
  sprite.userData.spawnDuration = 0.4; // seconds to animate spawn
  return sprite;
}

function spawnEnemy() {
  const sprite = createEnemySpriteFromFile('./models/enemy.png');
  // position relative to camera with some random offset
  // spawn enemies further away and limit vertical spawn angle
  const minDistance = 6; // minimum distance from camera
  const maxDistance = 12; // maximum distance
  const distance = minDistance + Math.random() * (maxDistance - minDistance); // 6..12

  // Position enemy in front of camera with small lateral/vertical jitter
  const forward = new THREE.Vector3(0, 0, -1).applyQuaternion(camera.quaternion);
  const right = new THREE.Vector3(1, 0, 0).applyQuaternion(camera.quaternion);
  const up = new THREE.Vector3(0, 1, 0).applyQuaternion(camera.quaternion);

  // Small offsets to keep enemy near center of view
  // increase lateral spread slightly so enemies are a bit less centered
  const lateralOffset = (Math.random() - 0.5) * 5; // left/right offset
  const verticalOffset = (Math.random() - 0.5) * 0.4; // up/down offset

  const pos = camera.position.clone()
    .add(forward.clone().multiplyScalar(distance))
    .add(right.clone().multiplyScalar(lateralOffset))
    .add(up.clone().multiplyScalar(verticalOffset));

  // clamp vertical position so enemies don't spawn too far above/below camera
  const minY = camera.position.y - 0.3; // slightly below camera
  const maxY = camera.position.y + 0.8;  // slightly above camera
  pos.y = Math.max(minY, Math.min(maxY, pos.y));
  sprite.position.copy(pos);
  sprite.userData.targetScale = 1.6; // target final scale
  scene.add(sprite);
  interactiveObjects.push(sprite);
  enemies.push(sprite);
}

function startSpawning() {
  if (spawnTimerId) return;
  spawnTimerId = setInterval(spawnEnemy, spawnIntervalMs);
}

function stopSpawning() {
  if (!spawnTimerId) return;
  clearInterval(spawnTimerId);
  spawnTimerId = null;
}

function removeEnemy(obj) {
  // remove from scene and arrays
  try { scene.remove(obj); } catch(e) {}
  const i = interactiveObjects.indexOf(obj);
  if (i !== -1) interactiveObjects.splice(i,1);
  const j = enemies.indexOf(obj);
  if (j !== -1) enemies.splice(j,1);
  if (obj.userData.despawnTimer) clearTimeout(obj.userData.despawnTimer);
  if (obj.material && obj.material.map) obj.material.map.dispose();
  if (obj.material) obj.material.dispose();
}

function showLaser(from, to) {
  const geom = new THREE.BufferGeometry().setFromPoints([from.clone(), to.clone()]);
  const mat = new THREE.LineBasicMaterial({ color: 0xffaa00 });
  const line = new THREE.Line(geom, mat);
  scene.add(line);
  setTimeout(() => { scene.remove(line); geom.dispose(); mat.dispose(); }, 120);
}

function showHitEffect(point) {
  // small sphere that fades quickly
  const geom = new THREE.SphereGeometry(0.08, 8, 6);
  const mat = new THREE.MeshBasicMaterial({ color: 0xffff66 });
  const s = new THREE.Mesh(geom, mat);
  s.position.copy(point);
  scene.add(s);
  setTimeout(() => { scene.remove(s); geom.dispose(); mat.dispose(); }, 250);
}

function shootAtPointer(px, py) {
  // px,py in normalized device coords (-1..1)
  const p = new THREE.Vector2(px, py);
  raycaster.setFromCamera(p, camera);
  const hits = raycaster.intersectObjects(enemies, true).concat(raycaster.intersectObjects(interactiveObjects, true));
  const from = camera.position.clone();
  if (hits.length > 0) {
    const hit = hits[0];
    showLaser(from, hit.point);
    if (hit.object.userData.isEnemy) {
      score += 1; updateScore();
      showHitEffect(hit.point);
      removeEnemy(hit.object);
      return;
    }
  } else {
    // shoot forward a bit
    const forward = new THREE.Vector3(0,0,-1).applyQuaternion(camera.quaternion).multiplyScalar(20).add(camera.position);
    showLaser(from, forward);
  }
}

function shootCenter() {
  shootAtPointer(0,0);
}

// start spawning enemies immediately
startSpawning();

// Animation loop (single definition)
function animate() {
  requestAnimationFrame(animate);

  const delta = clock.getDelta();

  // update mixer animations if present
  if (mixer) mixer.update(delta);

  // Animate enemy spawn (scale up from 0 to target)
  enemies.forEach((enemy) => {
    if (enemy.userData.isSpawning) {
      const elapsed = (performance.now() - enemy.userData.spawnTime) / 1000;
      const progress = Math.min(elapsed / enemy.userData.spawnDuration, 1);
      const scale = enemy.userData.targetScale * progress;
      enemy.scale.set(scale, scale, scale);
      if (progress >= 1) {
        enemy.userData.isSpawning = false;
      }
    }
  });

  // Rotation (yaw) only, keep camera upright
  if (rotateLeft || rotateRight) {
    const dir = rotateLeft ? 1 : -1;
    camera.rotateOnWorldAxis(new THREE.Vector3(0, 1, 0), dir * rotateSpeed * delta);
  }

  // Movement forward/back constrained to horizontal plane
  if (moveForward || moveBackward) {
    const forward = new THREE.Vector3();
    camera.getWorldDirection(forward);
    forward.y = 0;
    forward.normalize();
    const dir = moveForward ? 1 : -1;
    const moveVec = forward.multiplyScalar(moveSpeed * delta * dir);
    camera.position.add(moveVec);
  }

  // Keep controls target in front of camera to simulate looking direction
  const fwd = new THREE.Vector3();
  camera.getWorldDirection(fwd);
  fwd.y = 0; fwd.normalize();
  controls.target.copy(camera.position.clone().add(fwd));

  controls.update();
  renderer.render(scene, camera);
}

// Start the animation loop
animate();

window.addEventListener('resize', () => {
  camera.aspect = window.innerWidth / window.innerHeight;
  camera.updateProjectionMatrix();
  renderer.setSize(window.innerWidth, window.innerHeight);
});