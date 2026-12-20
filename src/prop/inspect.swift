import AppKit
import SceneKit
import Metal
import Foundation
import simd
let base=URL(fileURLWithPath:"cache/prop/",isDirectory:true)
let file=URL(fileURLWithPath:CommandLine.arguments[1])
let scene=try SCNScene(url:file,options:[.checkConsistency:true])
let root=scene.rootNode
var meshes=0,polys=0
root.enumerateChildNodes{n,_ in
    if let g=n.geometry{
        print(n.name ?? "geom",g.sources(for:.vertex)[0].vectorCount,g.firstMaterial?.name ?? "none",g.firstMaterial?.isDoubleSided ?? false,g.firstMaterial?.diffuse.contents is NSImage ? "image":"color")
        meshes+=1
        for e in g.elements{polys+=e.primitiveCount}
    }
}
print("SCN import",meshes,polys,"primitives",root.boundingBox)
precondition(meshes==18 && polys>242000)
let cnode=SCNNode()
let cam=SCNCamera()
cnode.camera=cam
cam.zNear=0.001
cam.zFar=24
cam.fieldOfView=34.0
root.addChildNode(cnode)
let target=SCNVector3(0,0.072,0)
let render=SCNRenderer(device:MTLCreateSystemDefaultDevice(),options:nil)
scene.background.contents=NSColor(srgbRed:0.028,green:0.060,blue:0.095,alpha:1)
func lamp(_ kind:SCNLight.LightType,_ color:NSColor,_ intensity:CGFloat,_ x:CGFloat,_ y:CGFloat,_ z:CGFloat) {
    let n=SCNNode()
    n.position=SCNVector3(x,y,z)
    let t=SCNLight()
    t.type=kind
    t.color=color
    t.intensity=intensity
    n.light=t
    root.addChildNode(n)
    n.look(at:target)
}
lamp(.ambient,.white,330,0,1,0)
lamp(.directional,NSColor(srgbRed:1,green:0.84,blue:0.75,alpha:1),1350,-0.4,0.58,0.5)
lamp(.directional,NSColor(srgbRed:0.69,green:0.78,blue:1,alpha:1),1150,0.05,0.3,-0.44)
lamp(.directional,NSColor(srgbRed:1,green:0.60,blue:0.25,alpha:1),750,0.7,0.06,0.06)
render.scene=scene
render.pointOfView=cnode
for (index,v) in [SCNVector3(0.0,0.378,0.50),SCNVector3(-0.115,0.408,-0.482),SCNVector3(-0.348,0.461,0.293),SCNVector3(0.245,0.583,-0.25)].enumerated(){
    cnode.position=v
    cnode.look(at:target)
    let im=render.snapshot(atTime:0,with:CGSize(width:1220,height:1220),antialiasingMode:.multisampling4X)
    let d=NSBitmapImageRep(data:im.tiffRepresentation!)!.representation(using:.png,properties:[:])!
    try d.write(to:base.appendingPathComponent("view\(index).png"))
}
