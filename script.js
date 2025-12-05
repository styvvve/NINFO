import * as THREE from 'three'
import * as CANNON from 'cannon-es'
//import Stats from 'https://unpkg.com/three@0.122.0/examples/jsm/libs/stats.module.js'
import { PointerLockControlsCannon } from './js/PointerLockControlsCannon.js'
import { VoxelLandscape } from './js/VoxelLandscape.js'
import { GLTFLoader } from 'three/examples/jsm/loaders/GLTFLoader.js'

let camera, scene, renderer//, stats
let material, floor
let world, controls
const timeStep = 1 / 60
let lastCallTime = performance.now() / 1000
let sphereShape, sphereBody, physicsMaterial, voxels
const balls = []
const ballMeshes = []
const boxes = []
const boxMeshes = []

const nx = 50, ny = 8, nz = 50
const sx = 0.5, sy = 0.5, sz = 0.5

initThree()
initCannon()
initPointerLock()
animate()

function loadAndVoxelizeMesh() {
  const loader = new GLTFLoader()
  loader.load('./world/uni.glb', (gltf) => {
    const root = gltf.scene
    scene.add(root)
    root.updateMatrixWorld(true)

    const meshes = []
    root.traverse(obj => {
      if (obj.isMesh) {
        obj.geometry.computeBoundingBox()
        obj.updateMatrixWorld(true)
        meshes.push(obj)
      }
    })

    if (meshes.length === 0) {
      console.error('Aucun mesh trouvé dans GLB')
      return
    }

    const globalBB = new THREE.Box3()
    meshes.forEach(m => globalBB.expandByObject(m))

    const size = new THREE.Vector3()
    globalBB.getSize(size)
    const min = globalBB.min

    const gridNx = 60, gridNy = 40, gridNz = 60
    const cellSx = size.x / gridNx
    const cellSy = size.y / gridNy
    const cellSz = size.z / gridNz

    voxels = new VoxelLandscape(world, gridNx, gridNy, gridNz, cellSx, cellSy, cellSz)

    const raycaster = new THREE.Raycaster()
    const up = new THREE.Vector3(0, 1, 0)

    for (let i = 0; i < gridNx; i++) {
      for (let k = 0; k < gridNz; k++) {
        const x = min.x + i * cellSx
        const z = min.z + k * cellSz
        raycaster.set(new THREE.Vector3(x, min.y - 5, z), up)

        let hits = []
        for (const m of meshes) hits.push(...raycaster.intersectObject(m, true))

        hits.sort((a, b) => a.point.y - b.point.y)

        for (let j = 0; j < gridNy; j++) {
          const y = min.y + j * cellSy
          const count = hits.filter(h => h.point.y <= y).length
          voxels.setFilled(i, j, k, count % 2 === 1)
        }
      }
    }

    const toClear = []
    for (let i = 0; i < gridNx; i++) {
      for (let j = 0; j < gridNy; j++) {
        for (let k = 0; k < gridNz; k++) {
          if (!voxels.isFilled(i, j, k)) continue
          let exposed = false
          const hNeighbors = [[1,0,0],[-1,0,0],[0,0,1],[0,0,-1]]
          for (const n of hNeighbors) {
            const ni = i + n[0], nj = j + n[1], nk = k + n[2]
            if (ni < 0 || ni >= gridNx || nj < 0 || nj >= gridNy || nk < 0 || nk >= gridNz) { exposed = true; break }
            if (!voxels.isFilled(ni, nj, nk)) { exposed = true; break }
          }
          if (!exposed) toClear.push([i,j,k])
        }
      }
    }
    for (const c of toClear) voxels.setFilled(c[0], c[1], c[2], false)

    voxels.update()

    for (let i = 0; i < voxels.boxes.length; i++) {
      const pb = voxels.boxes[i]
      pb.position.x += min.x
      pb.position.y += min.y
      pb.position.z += min.z
    }

    for (let m of boxMeshes) scene.remove(m)
    boxMeshes.length = 0

    for (let i = 0; i < voxels.boxes.length; i++) {
      const b = voxels.boxes[i]
      const geom = new THREE.BoxGeometry(cellSx * b.nx, cellSy * b.ny, cellSz * b.nz)
      const mesh = new THREE.Mesh(geom, material)
      mesh.visible = false
      mesh.castShadow = false
      mesh.receiveShadow = false
      mesh.position.set(b.position.x, b.position.y, b.position.z)
      mesh.quaternion.copy(b.quaternion)
      boxMeshes.push(mesh)
      scene.add(mesh)
    }

    console.log('Voxelisation terminée :', voxels.boxes.length)
  })
}

function initThree() {
  camera = new THREE.PerspectiveCamera(75, window.innerWidth / window.innerHeight, 0.1, 1000)
  scene = new THREE.Scene()
  scene.fog = new THREE.Fog(0x000000, 0, 500)
  renderer = new THREE.WebGLRenderer({ antialias: true })
  renderer.setSize(window.innerWidth, window.innerHeight)
  renderer.setClearColor(scene.fog.color)
  renderer.shadowMap.enabled = true
  renderer.shadowMap.type = THREE.PCFSoftShadowMap
  document.body.appendChild(renderer.domElement)

  // stats = new Stats()
  // document.body.appendChild(stats.dom)

  const ambientLight = new THREE.AmbientLight(0xffffff, 0.25)
  scene.add(ambientLight)

  const spotlight = new THREE.SpotLight(0xffffff, 1.2, 0, Math.PI / 4, 1)
  spotlight.position.set(10, 30, 20)
  spotlight.target.position.set(0, 0, 0)
  spotlight.castShadow = true
  spotlight.shadow.camera.near = 1
  spotlight.shadow.camera.far = 200
  spotlight.shadow.camera.fov = 40
  spotlight.shadow.bias = -0.001
  spotlight.shadow.mapSize.width = 2048
  spotlight.shadow.mapSize.height = 2048
  scene.add(spotlight)

  const testDir = new THREE.DirectionalLight(0xffffff, 0.6)
  testDir.position.set(10, 20, 10)
  testDir.castShadow = true
  scene.add(testDir)

  material = new THREE.MeshStandardMaterial({ color: 0xdddddd })

  const floorGeometry = new THREE.PlaneGeometry(300, 300, 50, 50)
  floorGeometry.rotateX(-Math.PI / 2)
  floor = new THREE.Mesh(floorGeometry, material)
  floor.receiveShadow = true
  scene.add(floor)

  window.addEventListener('resize', onWindowResize)
}

function onWindowResize() {
  camera.aspect = window.innerWidth / window.innerHeight
  camera.updateProjectionMatrix()
  renderer.setSize(window.innerWidth, window.innerHeight)
}

function initCannon() {
  world = new CANNON.World()
  world.defaultContactMaterial.contactEquationStiffness = 1e9
  world.defaultContactMaterial.contactEquationRelaxation = 4
  const solver = new CANNON.GSSolver()
  solver.iterations = 7
  solver.tolerance = 0.1
  world.solver = new CANNON.SplitSolver(solver)
  world.gravity.set(0, -20, 0)
  world.broadphase.useBoundingBoxes = true
  physicsMaterial = new CANNON.Material('physics')
  const physics_physics = new CANNON.ContactMaterial(physicsMaterial, physicsMaterial, { friction: 0.0, restitution: 0.3 })
  world.addContactMaterial(physics_physics)

  const radius = Math.min(sx, sz)
  sphereShape = new CANNON.Sphere(radius)
  sphereBody = new CANNON.Body({ mass: 5, material: physicsMaterial })
  sphereBody.addShape(sphereShape)
  sphereBody.position.set(nx * sx * 0.5 - 2.5, ny * sy + radius * 2 - 4.5, nz * sz * 0.5 - 2 )
  sphereBody.linearDamping = 0.9
  world.addBody(sphereBody)

  const groundShape = new CANNON.Plane()
  const groundBody = new CANNON.Body({ mass: 0, material: physicsMaterial })
  groundBody.addShape(groundShape)
  groundBody.quaternion.setFromEuler(-Math.PI / 2, 0, 0)
  world.addBody(groundBody)

  loadAndVoxelizeMesh()

  const shootVelocity = 15
  const ballShape = new CANNON.Sphere(0.1)
  const ballGeometry = new THREE.SphereGeometry(ballShape.radius, 16, 16)

  function getShootDirection() {
    const vector = new THREE.Vector3(0, 0, 1)
    vector.unproject(camera)
    const ray = new THREE.Ray(sphereBody.position, vector.sub(sphereBody.position).normalize())
    return ray.direction
  }

  window.addEventListener('click', (event) => {
    if (!controls.enabled) return
    const ballBody = new CANNON.Body({ mass: 1 })
    ballBody.addShape(ballShape)
    const ballMesh = new THREE.Mesh(ballGeometry, material)
    ballMesh.castShadow = true
    ballMesh.receiveShadow = true
    world.addBody(ballBody)
    scene.add(ballMesh)
    balls.push(ballBody)
    ballMeshes.push(ballMesh)
    const shootDirection = getShootDirection()
    ballBody.velocity.set(shootDirection.x * shootVelocity, shootDirection.y * shootVelocity, shootDirection.z * shootVelocity)
    const x = sphereBody.position.x + shootDirection.x * (sphereShape.radius * 1.02 + ballShape.radius)
    const y = sphereBody.position.y + 0.5 + shootDirection.y * (sphereShape.radius * 1.02 + ballShape.radius)
    const z = sphereBody.position.z + shootDirection.z * (sphereShape.radius * 1.02 + ballShape.radius)
    ballBody.position.set(x, y, z)
    ballMesh.position.copy(ballBody.position)

    // Remove this ball after 15 seconds to avoid memory/physics accumulation
    const lifeMs = 15000
    const timeoutId = setTimeout(() => {
      const idx = balls.indexOf(ballBody)
      if (idx !== -1) {
        // remove from physics world and scene, keep arrays aligned
        try { world.removeBody(ballBody) } catch (e) { }
        try { scene.remove(ballMesh) } catch (e) { }
        balls.splice(idx, 1)
        ballMeshes.splice(idx, 1)
      }
    }, lifeMs)

    // store timeout id on body in case we want to cancel later
    ballBody._autoRemoveTimeout = timeoutId
  })
}

function initPointerLock() {
  const instructions = document.getElementById('instructions')
  controls = new PointerLockControlsCannon(camera, sphereBody)
  scene.add(controls.getObject())
  controls.getObject().position.copy(sphereBody.position)
  instructions.addEventListener('click', () => controls.lock())
  controls.addEventListener('lock', () => { controls.enabled = true; instructions.style.display = 'none' })
  controls.addEventListener('unlock', () => { controls.enabled = false; instructions.style.display = null })
}

function animate() {
  requestAnimationFrame(animate)
  const time = performance.now() / 1000
  const dt = time - lastCallTime
  lastCallTime = time
  if (controls.enabled) {
    world.step(timeStep, dt)
    for (let i = 0; i < balls.length; i++) {
      ballMeshes[i].position.copy(balls[i].position)
      ballMeshes[i].quaternion.copy(balls[i].quaternion)
    }
    for (let i = 0; i < voxels.boxes.length; i++) {
      boxMeshes[i].position.copy(voxels.boxes[i].position)
      boxMeshes[i].quaternion.copy(voxels.boxes[i].quaternion)
    }
  }
  controls.update(dt)
  renderer.render(scene, camera)
  //stats.update()
}
