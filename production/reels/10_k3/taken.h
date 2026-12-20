#pragma once
#include "lift.h"
namespace film {
namespace confluence {
using namespace tide;
inline void consecration(Show&s){
    float u=s.u,t=s.local,b=s.beat,q=drift(u);
    float pulse=throb(b,{40,41.37,42,44,46.5,47.51},.327,.081);
    float delta=t-.437f;
    auto lead=trajectory(first,delta,1.11,.13);
    auto cam=lead+path({V(-.711,.133,.29),V(-.43,.139,.31),V(-.241,.173,.474),V(-.01,.416,.713),V(.473,.84,.997),V(1.74,2.17,1.73),V(4.37,5.71,6.37),V(6.13,9.61,16.73)},q);
    auto aim=mix(lead+Y*.087f,first+V(-13,27.1,-75.7),ss(q,.743,1.217)*.21);
    s.look(cam,aim,57.31+37.641*ss(q,.31,.94),-7.13+14.611*sin(q*5.67)+26.17*q,len(cam-aim),.0053+.033*sq(q));
    lighting(s,.31*pulse,.607);
    s.w.sun=vec4(norm(V(-.131,.573,-.671)),.029);
    s.w.fog=Q(.00194,41,.31,1.71);
    s.w.storm.x=.193*pulse;
    s.w.haze=Q(.013,.036,.067,.00217);
    s.w.bloom=Q(.237,.066,.316,.127);
    s.w.key=Q(.317,.647,.971,.914);
    s.w.custom[4].y=.079+1.711*sq(q);
    s.w.water=Q(0,.326,.831,.093);
    s.near=.016;
    s.shadow(lead,2.1+49*sq(q),121);
    s.lamp(lead+V(.24,.191,-.33),0xff6224,.077+.149*pulse,.106,1.73);
    s.lamp(lead+V(-.117,.39,-.19),0x8bd7ff,.073,.121,2.76);
    s.lamp(first+Y*.73,0xff7631,.56+1.81*hit(b,41.37,.471),.211,9.31);
    source(s,first,.13,1.23,delta,0,911,1.036+.33*pulse,1.11,2);
    lotusRise(s,delta,.812+.174*pulse);
    distant(s,.791);
    du::embers(s,first+Y*4.1f,V(19,14,22),2361,.011,2.917,1.74,719,.441);
    s.shutter=.47;
    vibration(s,.146*pulse);
}
inline void racing(Show&s){
    float u=s.u,t=s.local,b=s.beat,q=.683*drift(u)+.317*coast(u,.69);
    float energy=throb(b,{48.37,49.16,51.,52.76,53.71},.247,.067);
    auto& trail=arch(1);
    float a=migration::knot(trail,4),z=migration::knot(trail,9);
    float d=mix(a,z,q);
    auto k=trail(d);
    auto eye=path({V(166,119,141),V(179.3,166.3,78),V(213,213,36),V(179,243,-69),V(147,285,-149),
        V(97,286,-193),V(4,237,-216),V(-114,169,-203),V(-179.3,133.71,-143)},q);
    auto target=path({V(181,177,76),V(147,229,-7),V(79,221,-21),V(21,217,-14),V(-14,184,9),V(-37,149,17),
        V(-69.46,141,26.7),V(-87,108,17),V(-39,74,1.61)},q);
    s.look(eye,target,99.31-21.61*q,-21.36-19.731*sin(6.437*q)+29.77*sq(q),len(eye-target),.127);
    lighting(s,energy*.731,.717);
    s.w.sun=vec4(norm(V(-.561,.636,.47)),.027);
    s.w.key=Q(.742,1.433,2.66,.977);
    s.w.fog=Q(.0031,56,.417,76);
    s.w.water=Q(0,1.11,1.31,.083);
    du::cloudBank(s,.0091,153.11,22.14,V(.073,.149,.239),1.437);
    s.shadow(eye+norm(target-eye)*141,397,816);
    distant(s,1.113);
    instrument(s,t+4,energy,1);
    s.b.add(du::wallBase(0),suspendedGate(),1.37);
    s.b.add(du::upperCity(0),T(-1121,456,37)*Rx(PI)*Ry(-PI*.5),1.31);
    candleway(s,trail,77,8161,0,1,1,.173,t,3.41,1.36);
    candleway(s,arch(-1),117,5741,0,1,1,.211,t,3.1,1.31);
    for(int j:{-1,1}){
        vapor(s,arch(j),t,7613,.193,2.71,827+j,.161,1,1,.913);
        wisps(s,arch(j),"pilgrimage"+str(j),t,7,.067,1.131,67+j,.994);
    }
    du::embers(s,V(0,174,23),V(641,374,631),8193,.137,11.73,2.61,717,.471);
    du::lanternRain(s,V(0,106,0),V(473,271,539),1271,1.16,23.17,1.016);
    bolt(s,V(96,587,-277),V(151,157,0),316,throb(b,{48.37,49.16},.287,.063),.453);
    bolt(s,V(-207,513,247),V(-117,156,116),637,throb(b,{51.,52.76,53.71},.371,.053),.417);
    s.shutter=.351;
    vibration(s,.374+.647*energy);
}
}
}
