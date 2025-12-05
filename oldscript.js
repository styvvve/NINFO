import * as THREE from 'three'
import { OrbitControls } from 'three/examples/jsm/Addons.js'
import { FirstPersonControls } from 'three/examples/jsm/Addons.js'


const scene = new THREE.Scene()

scene.background = new THREE.Color(0x641D0F)

const camera = new THREE.PerspectiveCamera( 70, iw/ih)

const geometry = new THREE.BoxGeometry(1,1,1)
const texture = new THREE.TextureLoader().load('diamond.jpg')
//const material = new THREE.MeshPhongMaterial( {map:texture})
const material = new THREE.MeshBasicMaterial( {map:texture})
const mesh = new THREE.Mesh(geometry,material)

//const light = new THREE.PointLight(0xeeeeeee)

scene.add(mesh)
//scene.add(light)

camera.position.set(0,0,4)
//light.position.set(0,0,4)




const renderer = new THREE.WebGLRenderer({canvas})

//const controls = new OrbitControls(camera, renderer.domElement)

const controls = new FirstPersonControls(camera , renderer.domElement)
controls.movementSpeed = 150
controls.lookSpeed = 0.1

loop()

function loop(){
    requestAnimationFrame(loop)
    mesh.rotation.y += 0.01
    mesh.rotation.x += 0.005

    renderer.render(scene,camera)

}
