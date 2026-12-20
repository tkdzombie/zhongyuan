#pragma once
#include "commuters.h"
namespace newday {
inline float arrival(float u){
    float start=.079*u+.914*u*u*(3-2*u);
    return .247*u+.753*start;
}
inline const Rail& returnRail(){
    // Clear the road deck on the negative-z side of the river. The crane enters
    // the half-light between the two decks at the next cut.
    static const Rail way({
        V(1.87,302.16,-144.71),V(3.13,309.47,-137.6),V(9.73,324.319,-127.731),
        V(10.137,341.43,-113.13),V(-12.13,351.213,-91.37),V(-41.31,336.47,-74.27),
        V(-56.11,297.37,-69.31),V(-51.1,253,-83.13),V(-19.11,193.61,-113.41),
        V(-21.371,146.173,-107.73),V(-53.11,109.471,-83.76),V(-87.11,82.47,-67.11),
        V(-107.1,63.7,-47.13),V(-116.11,46.11,-34.37),V(-111.311,40.713,-19.711),
        V(-108.41,40.13,-12.1),V(-107.31,40,-5.79),V(-105.6,40,2.11)
    },{3,6,9,13,21,14,11,17,11,9,7,4,3,1});
    return way;
}
inline float flightDistance(float u){
    return mix(.011f,film::migration::knot(returnRail(),14),.19f*u+.81f*(u*u*(3-2*u)));
}
inline v3 snowbird(float u){
    return returnRail()(flightDistance(u)).p;
}
inline float shrink(float u){return (19.37-18.11*ss(u,.237,.997));}
inline void followThrough(Show&s,float u,float bright){
    auto& way=returnRail();
    float front=flightDistance(u);
    auto &r=way;
    int n=2141;
    auto dir=norm(s.target-s.eye);
    for(int i=0;i<n;i++){
        Random rng(4413+17*i);
        float age=rng.f();
        float w=front-age*.36;
        if(w<.0)continue;
        auto k=r(w);
        float spin=age*8.73+u*13.17;
        float outward=rng.range(.41,.91);
        auto p=k.p+k.x*(k.w*outward*(i%2?1:-1)*cosf(spin))+k.y*(k.w*outward*sinf(spin))+rng.ball()*k.w*age;
        auto delta=p-s.eye;
        if(dot(dir,delta)<0||len(delta)<k.w*.71)continue;
        float power=fade(age,.07,.31,.611,1)*bright*ss(w,.0,.097);
        float size=k.w*rng.range(.004,.0137);
        auto col=lin(i%3?0xffd473:0xff7321);
        s.mote(p,size,col*(power*2.17),1,3,k.f*size*2.71);
        if(i%4==0)s.mote(p,size*5.71,col*power*.11f);
    }
}
inline float cab(float t){return -714.f+25.17f*t;}
inline v3 wingrail(float u){
    float x=cab(23.75f+u*3.75f);
    auto p=path({
        V(8.13,40.61,-5.13),V(8.617,40.14,-1.131),V(7.311,39.136,2.36),V(5.31,38.977,4.41),
        V(1.13,39.44,5.137),V(-1.871,39.861,5.217),V(-3.617,39.73,5.517),V(-2.11,40.173,5.69),
        V(1.31,40.013,5.73),V(6.731,39.13,6.314),V(11.31,38.74,8.21)},u);
    return p+X*x;
}
}
namespace film {
namespace benediction {
inline void seek(Show&s){
    float u=s.u,t=s.t-400,q=drift(u),b=s.beat;
    Return h(t);
    float beat=throb(b,{30,31.67,33.33,35,36,37.73},.371,.116);
    auto p=snowbird(u);
    auto k=returnRail()(flightDistance(u));
    float weight=ss(q,.047,.417);
    float size=shrink(u);
    auto cameraShift=path({V(-38.13,18.31,51.317),V(-21.13,7.371,49.17),V(3.11,7.917,47.37),
        V(46.71,13.37,47.113),V(61.37,39.17,16.41),V(37.1,59.411,-23.761),V(3.717,43.171,-41.73),
        V(-13.731,31.73,-31.11),V(-18.17,21.41,-16.711),V(-9.31,6.413,-13.37),V(-1.87,1.311,-6.171)},q);
    // The giant lotus occupies the north side of the plunge. Lean back
    // over its southern lip as the bird dives; keep some forward distance
    // during the transition into the vertical track.
    float orbit=fade(u,.354,.501,.561,.674);
    cameraShift+=V(-26.73,2.131,55.114)*orbit;
    auto eye=p+cameraShift;
    auto aim=mix(h.gift+Y*16.731f,p,ss(u,-.11,.071))+Y*(size*.131)+k.f*(4.371f*sin(PI*u));
    float turn=sin(q*7.311);
    s.look(eye,aim,67.71+26.3*ss(q,.21,.753)-21*ss(q,.79,1.11),-7.31+14.71*turn-39.37*sin(q*5.71)*weight,len(eye-p),.129+.137*sin(q*PI));
    benedictionSky(s,h);
    s.w.custom[4].y=.873+1.1*sin(PI*u);
    s.w.bloom=Q(.213,.051,.239,.087);
    s.w.fog=Q(.00119,81,.291,19);
    s.w.sun=vec4(norm(V(.63,.49,-.871)),.027);
    s.shadow(p,156+51*sin(PI*u)-117*ss(q,.673,1),571);
    s.near=.041;
    float ignite=1.13+.611*beat;
    guide(s,snowbird,u,size,(t-18.73)*1.036,.51*sin(q*8.71)+.281*turn,5.,ignite);
    followThrough(s,u,ignite);
    groundMother(s,h,1,.83);
    revival(s,t,1,.91);
    approach(s,t,.917*(1-.71*ss(q,.391,.937)),.573);
    du::embers(s,p,vec(191),3437,.043,7.31,1.713,731,.771);
    s.shutter=.361;
    vibration(s,.17+.21*beat);
}
inline void brushTrain(Show&s){
    float u=s.u,t=s.t-400,q=drift(u),b=s.beat;
    float heat=throb(b,{38,39.71,40,41,42.5,43.51},.31,.097);
    auto p=wingrail(u);
    auto head=cab(t);
    auto eye=X*head+path({
        V(11.13,40.41,-5.13),V(12.37,40.19,-3.314),V(12.73,39.137,1.71),
        V(11.34,38.13,4.61),V(6.37,39.116,6.73),V(.71,39.91,7.314),
        V(-2.713,39.36,7.611),V(-3.977,39.417,7.37),V(-2.913,40.111,7.317),
        V(1.11,40.31,7.411),V(7.31,39.817,7.171)},u);
    auto aim=p+Y*.091;
    float size=1.216-.831*ss(u,-.017,.711);
    float tilt=.337+3.71*sin(q*7.13);
    s.look(eye,aim,73.13+11.71*sin(q*7.37),tilt-6.31*sin(q*14.11),len(eye-aim),.019);
    dawnSky(s,t,.931,.791,.631);
    s.near=.061;
    s.w.key=Q(5.31,2.87,1.431,.971);
    s.w.sun=vec4(norm(V(-.81,.236,.63)),.017);
    s.w.custom[4]=Q(1.773,.431,0,.009);
    s.w.haze=Q(.196,.21,.247,.00137);
    s.w.fog=Q(.00173,43,.311,0);
    s.w.custom[28]=Q(1237,1,1,1);
    s.w.bloom=Q(.196,.057,.261,.084);
    s.shadow(p,51.37,171);
    guide(s,wingrail,u,size,t-.11,.43*sin(u*11.71),3.75,.741+.141*heat);
    s.lamp(p+V(.37,.87,.137),0xffb146,.473,.241,4.71);
    revival(s,t,1,.87);
    sleepers(s,head,u);
    du::embers(s,p,V(97,16,21),1741,.011,4.73,1.871,713,.437);
    vibration(s,.317+.137*heat,1.137);
    s.shutter=.391;
}
}
}
