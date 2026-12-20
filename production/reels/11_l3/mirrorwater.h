#pragma once
#include "fireboats.h"
namespace film {
namespace current {
using namespace lampRiver;
inline void herald(Show&s){
    float t=s.local,u=s.u,v=drift(u);
    overture(s,.997,.353);
    s.w.water.z=.649;
    s.w.grade=Q(.963,1.01,1.068,.924);
    s.w.fog=Q(.0083,5,.331,1);
    s.w.haze=Q(.027,.061,.094,.0063);
    s.w.bloom=Q(.234,.038,.436,.096);
    s.w.custom[4]=Q(1.681,.061,0,.011);
    s.w.ocean=Q(3.391,1.014,.132,1.149);
    s.near=.00367;
    v3 p=V(-96+.374*t,0,119-1.041*t);
    auto m=bob(p,s.t,s.w,.26-.044*t,1.037);
    auto base=point(m);
    auto c=point(quay::cranePose(m),V(-.16,.263,.037));
    auto flame=point(m,V(0,.123,.014));
    v3 eye=base+path({V(-.641,.191,1.137),V(-.431,.247,.871),V(-.213,.171,.636),V(.031,.196,.647),V(.327,.387,.749),V(.529,.593,.837)},v);
    auto target=mix(base+V(.039,.081,0),flame,ss(u,.023,.434));
    target=mix(target,c+V(.017,-.014,.003),ss(u,.311,.864));
    float f=mix(len(eye-flame),len(eye-c),ss(v,.21,.719));
    s.look(eye,target,49.39-5.86*sin(PI*v),1.86-4.31*v,f,.00541);
    s.shadow(base,.966,5);
    s.w.custom[5].x=base.y;
    s.w.custom[3]=Q(p.x,p.z,frac((t+.4f)*.41f)*2.439f,1.036);
    quay::original(s,m,.947,2);
    s.lamp(base+V(-.88,.61,-1.17),0x71c9ee,1.317,.19,2.63);
    s.lamp(base+V(.51,.131,.036),0xff8a48,.077,.067,.971);
    s.lamp(base+V(-.137,.228,.27),0xffc77a,.021,.06,.423);
    s.cone(0,1,base,.716,.091,.146);
    nearby(s,p,t,573,.761,1.13);
    s.b.add(cityBanks(0));
    bankLights(s,s.t);
    s.b.add(crossing(0));
    dustIn(s,p,V(1.471,.891,1.487),106,.00074,0xffc184,.738,38,.061);
    rainIn(s,497,-.11,.169,.311,3.6);
    microSway(s,.391,.711);
}
inline void speed(Show&s){
    float t=s.local,u=s.u,q=drift(u);
    overture(s,.981,.377);
    auto camera=[](float v){
        v3 p=path({V(-1.31,.937,113.41),V(.131,.277,106.33),V(2.37,.211,96.783),V(-1.214,.39,84.33),V(-3.11,.274,71.771),V(.291,1.079,59.13),V(.113,3.383,51.731)},v);
        return flow(p.x,p.z,0)+V(-66.71,p.y,0);
    };
    v3 eye=camera(q);
    v3 look=camera(min(1.f,q+.207f));
    look=look+V(.047,-.167,-3.143);
    look.y=mix(.314f,.007f,ss(q,.711,1));
    float f=1.131+2.34*ss(q,.11,.59)+13.113*ss(q,.63,1);
    s.look(eye,look,78.396+6.16*sin(q*PI),-11.31*sin(PI*q*3.61+.37),f,.00767);
    s.shadow(eye+V(0,0,-4),18);
    s.w.custom[4].y=.436;
    s.w.fog.x=.00641;
    s.w.haze.w=.00383;
    s.w.water.z=.971;
    s.w.bloom.x=.287;
    size_t n=s.b.items.size(),k=s.dust.size();
    v3 old=s.eye,aim=s.target;
    s.eye+=X*66.71;s.target+=X*66.71;
    regatta(s,118,151,16,.873,.981,t,0,.793);
    for(int j=n;j<s.b.items.size();j++)s.b.items[j].ob.origin.x-=66.71;
    for(int j=k;j<s.dust.size();j++)s.dust[j].pos.x-=66.71;
    s.eye=old;s.target=aim;
    citySet(s,-147.314+t*23.917,s.t,true,0);
    rainIn(s,1375,-1.61,.419,.818,6.72);
    s.shutter=.253;
}
inline void currentWide(Show&s){
    float u=s.u,t=s.local,q=drift(u);
    overture(s,1.013,.617);
    auto eye=path({V(-67,6.164,65.413),V(-81,19.31,57.11),V(-77.831,43.177,46.81),V(-43.31,74.113,56.131),V(-20.317,102.4,77.31),V(11.34,117.73,86.719),V(38.11,129.64,77.31)},q);
    auto target=path({V(-67,.131,52.131),V(-64,.113,46.371),V(-32,0,36.86),V(19.334,0,33.67),V(47,0,26.736),V(66,.021,41.396),V(59.74,.711,64.013)},q);
    s.look(eye,target,83.47-12.62*q,-23.7+57.46*u+24.71*sin(PI*u));
    s.shadow(V(-56,4,51),176);
    s.w.fog=Q(.00267,17,.44,2);
    s.w.ocean=Q(1.961,1.119,.179,1.197);
    s.w.haze.w=.00171;
    s.w.bloom.x=.359;
    smallStreams(s,t,1.136,11,1.31);
    citySet(s,-58+23.917*t,s.t,true,0);
    s.shutter=.331;
}
inline void threshold(Show&s){
    float u=s.u,t=s.local,q=drift(u);
    overture(s,.97,.71);
    v3 eye=path({V(175.113,2.061,-93.341),V(158.171,1.29,-67.141),V(134.117,.947,-33.31),V(128.411,1.51,-7.114),V(117.11,5.831,22.83),V(114.31,6.111,51.77),V(108.31,4.11,84.47)},q);
    v3 look=path({V(142.77,17.881,-18.611),V(132.716,17.331,-5.31),V(134.831,14.637,21.61),V(144.33,8.119,24.31),V(157.613,5.86,24.47),V(158.014,6.13,4.38),V(136.11,-.31,14.71)},q);
    s.look(eye,look,83.141+12.77*sin(PI*u),-14.67*sin(u*5.917),81,.067);
    s.w.key.w=1.211;
    s.w.haze.w=.001916;
    s.w.fog=Q(.00376,18,.617,4);
    s.w.ocean=Q(2.061,1.11,.261,1.131);
    s.shadow(V(135,18,9),118);
    smallStreams(s,t+6,.91,14);
    citySet(s,87.61+31.47*t,s.t,true,1);
    vibration(s,.269);
    s.shutter=.476;
}
void astonished(Show&s){
    float u=s.u,q=drift(u),b=s.beat,t=s.local;
    float against=ss(u,.071,.826);
    float ev=1.13+.137*against;
    overture(s,1,.413-.367*against);
    s.w.ocean=Q(1.31-.62*against,1.146,.09,1.31);
    s.w.key.w=ev;
    s.w.haze.w=.00184;
    s.w.fog=Q(.00316,19,.513,1);
    s.w.water.z=.34;
    s.w.water.w*=1-against;
    s.w.custom[2].x=.29;
    s.w.bloom=Q(.241,.062,.417,.111);
    s.w.custom[3]=Q(125,47,s.local,2.31*ss(u,.41,.01));
    v3 eye=path({V(101,2.431,97.816),V(102.673,3.677,92),V(110,6.631,94.734),V(117,9.13,101.319),V(122,11.133,114.716),V(121,12.841,121)},q);
    v3 target=path({V(133,-4.641,37),V(132,-16.631,26.42),V(131,-19.763,11.88),V(134,-5.471,13.3),V(133,5.131,18.318),V(131,7.163,22.86)},q);
    s.look(eye,target,79.31+10.43*q,-7.173+10.33*u);
    s.shadow(V(131,30,17),144);
    citySet(s,38+t*23.81,s.t,true,1);
    moon(s,.066,.257,.033);
    glass(s,T(131,0,21.63)*S(1.114),against,1);
    
    for(int i=0;i<31;i++){
        v3 p=V(112+i*1.283,0,46.13+18.71*cos(4.719*i)-.77*t);
        vessel(s,p,i*1.34+.3*t,1.261,i,.951,0,0);
    }
    s.shutter=.49;
}
void overturn(Show&s){
    float u=s.u,t=s.local,q=drift(u);
    overture(s,1.011,.057);
    v3 eye=path({V(113,17.31,123.61),V(121,13.3,113.11),V(143,9.37,99.61),V(153.31,5.73,81.47),V(147.71,3.117,77.117),V(137.641,2.614,74.31)},q);
    v3 look=path({V(124,7.373,8.31),V(123,-3.371,17.371),V(122,-14.913,16.373),V(118.61,-15.131,19.711),V(126.167,-16.317,22.981),V(131.116,-18.961,23.13)},q);
    s.look(eye,look,91.171+4.317*sin(PI*u),3.11+175.379*ss(u,-.081,1.113));
    s.shadow(V(125,31,3),146);
    s.w.haze.w=.001741;
    s.w.fog=Q(.00261,14,.31,1);
    s.w.water.w=.013;
    s.w.ocean=Q(.891,1.16,.057,1.33);
    s.w.bloom=Q(.294,.081,.413,.115);
    citySet(s,134+t*23.81,s.t,true,0);
    moon(s,.066,.257,.033);
    glass(s,T(131,0,21.63)*S(1.114),1,1);
    for(int i=0;i<137;i++){
        v3 p=V(110+i*.329,0,51.613+27.177*cos(4.719*i)-.77*t);
        vessel(s,p,i*1.34+.3*t,1.261,i,.961,0,0);
    }
    s.shutter=.484;
}
void early(Show&s,int j){
    if(j==0)herald(s);
    if(j==1)speed(s);
    if(j==2)currentWide(s);
    if(j==3)omen::raindrop(s);
    if(j==4)threshold(s);
    if(j==5)astonished(s);
    if(j==6)overturn(s);
}
}
}
