#pragma once
#include "shuttles.h"
namespace film {
namespace confluence {
inline void overturn(Show&s){
    float u=s.u,q=drift(u),t=s.local,b=s.beat;
    float heat=throb(b,{26,27.67,28,28.5,29.73,30.11,31.73},.227,.064);
    auto eye=path({
        V(189,107,-48.13),V(216.17,153.84,-27.37),V(245,213.61,4.717),V(238.74,285.413,53.4),
        V(196,342.713,65.7),V(134.71,358.71,47.3),V(87.314,326.13,31.478),V(59.371,292.71,13.17)
    },q);
    auto target=path({
        V(27,86.37,14.71),V(24.11,149.3,6.71),V(24,213,1.3),V(26,319,1.6),
        V(24.1,330.7,4.73),V(18,303,2.3),V(21,277.13,-3.717),V(19.73,268,-7.311)
    },q);
    float angle=8.36+172.14*ss(q,.097,.886)+7.71*sin(q*8.34);
    s.look(eye,target,96.41+11.117*sin(PI*q)-21.316*ss(q,.53,1.1),angle);
    lighting(s,heat,.771);
    s.w.sun=vec4(norm(V(-.941,.271,-.113)),.024);
    s.w.key=Q(.316,.79,1.43,1.034);
    s.w.custom[4].y=3.471;
    s.w.fog=Q(.00193,61,.431,17);
    du::darkMoon(s,-1.41,.066,.194,1.41,.317);
    du::cloudBank(s,.0053,221.16,34.11,V(.041,.119,.171),1.79);
    s.shadow(mix(V(21,173,1),pivot,q),337-173*q,581);
    instrument(s,0,.37+heat,2);
    harbour(s,eastward(),1.067,1.217,.37*heat,1,heat,false);
    harbour(s,suspendedGate(),1.013,1.331,.17,1,heat,false,false);
    for(int j:{-1,1}){
        auto p=point(suspendedGate(),V(j*36.71,37.63,36));
        auto r=point(eastward(),V(j*36.71,37.63,36));
        s.lamp(p,0x82dfff,3817,6.61,157);
        s.lamp(r,0xff5413,3277,7.71,181);
        bolt(s,p,r,133+j,heat,.371,j<0?0x68d6ff:0xffb653,7);
    }
    bystanders(s,0,s.t-360,heat);
    du::lanternRain(s,V(36,223,26),V(269,331,463),897,1.19,31.4,1.43);
    du::fallPaper(s,T(pivot),V(139,219,183),616,1.437,23.47,-.17,479,1.237);
    s.b.add(du::upperCity(0),T(-431,411,33)*Rx(PI)*Ry(-PI*.5),1.31);
    s.b.add(du::cloudTemples(1),T(-267,103,147)*Ry(PI*.5),1.131);
    vibration(s,.107+heat*.941);
    s.shutter=.37;
}
}
}
