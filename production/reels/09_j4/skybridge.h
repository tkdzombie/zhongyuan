#pragma once
#include "conjunction.h"
namespace film {
namespace migration {
inline void glassCanyon(Show&s){
    float u=s.u,q=drift(u),f=s.beat,t=s.local;
    static const Rail route({
        V(-332,304,177),V(-326,271,159),V(-322,231.7,143.2),V(-327,191,144),V(-323,169,169),
        V(-302.1,161.14,177.713),V(-274,155.717,175.413),V(-250.311,144.17,181.1),
        V(-226.44,134.61,182.4),V(-198.67,134.313,151),V(-149.63,142.53,108),V(-89.63,127.713,74.17),V(-49.71,116,39.14)
    },{11,9,7,4.1,3.47,4.11,5.37,5.17,8.61,11,17,23,31});
    float x=knot(route,1),z=knot(route,10),d=mix(x,z,q);
    auto a=route(d);
    auto eye=route.loc(d-.039,cos(u*7.1)*.53,sin(5.3*u)*.43);
    auto aim=mix(a.p,route.loc(d+.071),ss(q,.571,.981)*.72);
    s.look(eye,aim,95.714-16.413*u,-21.3+26.3*sin(5.31*q)-24.17*cosf(q*8.97)+38.17*q,len(eye-a.p),.044);
    // Transport the image up-vector through the vertical part of the dive.
    // The y-axis alone would flip the horizon within four frames.
    s.vertical=norm(mix(V(-.861,.369,-.117),Y,ss(q,.174,.384)));
    sundering(s,1.1,.971,.737);
    du::cloudBank(s,.00461,91.03,14.33,V(.041,.09,.161),1.67);
    s.shadow(eye+a.f*21,83.17);
    float force=throb(f,{54.7,55.13,57.09,58.41,59.81},.19);
    s.w.storm.x=.437*force;
    s.w.sun=vec4(norm(V(.591,.37,-.311)),.019);
    s.w.fog=Q(.001381,31,.416,91);
    s.w.custom[4].y=1.31;
    city::citySet(s,193+t*32,s.t,true,1);
    auto skyBegin=s.b.items.size();
    suspended(s,antipodes(1,.074,0,0,.061),1.531,0,4);
    // Set the near spur behind the glass towers. Its inverted cliff
    // would otherwise intersect the escape from the maintenance roof.
    for(size_t i=skyBegin;i<s.b.items.size();i++){
        auto& p=s.b.items[i].ob.origin;
        if(p.x<-276&&p.z> -61)p.x-=224;
    }
    du::lanternRain(s,V(-277,174,177),V(191,217,41),277,1.43,18.7,.94);
    du::fallPaper(s,T(-281,161,178),V(171,143,71),151,.871,3.11,1.3,711,1.44,true);
    Murmuration{1019,831,.63,1.157,.571,7.13,5,.163,.873,1.441}.build(s,route,t,d+.053,1,0,.21);
    vapor(s,route,t,3471,.113,2.36,811,.261,d+.067,.473,.77);
    guide(s,[&](float v){return route.loc(mix(x,z,v));},q,2.047,t*1.06,.417*cos(9*q+1),s.dur,1.61,true,true);
    if(f>57.113)bolt(s,V(-184,266,-46),V(-151,160,0),1131,hit(f,58.41,.29),.16,0xffcb7b,7);
    rainIn(s,2377,-1.3,.441,1,29);
    vibration(s,.216+.373*force);
    s.shutter=.397;
}
}
}
