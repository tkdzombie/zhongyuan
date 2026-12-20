// Only loaded by the making-of sequence. The barycentrics are evaluated on the actual
// post-deformation triangles. Thin surfaces and tiny triangles approach a solid silhouette.
if(g.mode>=3){
    float3 vNormal=normalize(i.n);
    if(dot(V,vNormal)<0.)vNormal=-vNormal;
    float3 front=float3(dot(vNormal,g.right.xyz),dot(vNormal,g.up.xyz),dot(vNormal,V));
    float diffuse=dot(front,normalize(float3(-.643,.819,.683)));
    float key=.061+.62*saturate(diffuse)+.018*front.y;
    float occ=shadow(p,n,.00057f,g,sh);
    float edgeLight=powr(1.f-saturate(dot(n,V)),3.f);
    float bounce=.139*pow(saturate(-front.x*.5-front.y*.5+.51f),1.73f);
    float mainVal=.19+.819*saturate(dot(vNormal,g.sun.xyz));
    float3 h=normalize(normalize(float3(-.643,.819,.683))+float3(0,0,1));
    float shine=powr(saturate(dot(front,h)),14.);
    float3 clay=float3(.924,.852,.738)*(key*.61+.23*occ*mainVal+.067*shine)+float3(.627,.779,1.07)*(edgeLight*.176+bounce*.41);
    float dist=length(g.cam.xyz-p);
    float haze=.13*smoothstep(.83f,5.f,dist/(g.lens.x+.01));
    clay=mix(clay,float3(.313,.343,.347),haze);
    float3 offset=max(float3(.000001),sqrt(sq3(dfdx(faceCoord))+sq3(dfdy(faceCoord))));
    float3 near=faceCoord/offset;
    float tri=1.f/(offset.x+offset.y+offset.z);
    float line=1.-smoothstep(.094f,.829f,min(near.x,min(near.y,near.z)));
    float fadeLine=.19+.81*smoothstep(.253f,1.421f,tri);
    float3 blueprint=float3(.008,.019,.023)+clay*float3(.142,.216,.223)+float3(.074,.143,.151)*edgeLight;
    float3 pigment=float3(.276,.747,.789)*(.29+.71*key);
    if(k==Rice||k==Corundum||k==Ceramic||k==Scales||k==GoldLeaf||k==LivingHand||k==SilkGold||k==Lampsilk||k==Silverstrand||k==Robe||k==RitualBone||k==FabricGold||k==Lantern){
        pigment=float3(.91,.456,.119)*(.476+.61*key);
    }
    float3 c=clay;
    if(g.mode==3)c=blueprint+pigment*line*fadeLine;
    if(g.mode==5)c=powr(saturate(float3(front.xy,front.z*.62)*.5+.5),float3(2.21));
    if(g.mode==6)c=mix(float3(.009,.006,.004),float3(.64,.563,.397),1.-exp(-dist/(g.lens.x+.01)));
    return half4(half3(c),0.h);
}
