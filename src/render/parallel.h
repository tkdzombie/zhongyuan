#pragma once
#include "chapter_i.h"
#include "souls.h"
#include "refraction.h"
namespace crossing {
inline float express(float t){return -84+26*t;}
inline void lighting(Show&s,float energy,float haze=1,bool outside=true){
    film::migration::sundering(s,1.03,haze,.83);
    du::darkMoon(s,1.177,.316,.163,1.14,.32);
    s.w.sun=vec4(norm(V(.917,.31,-.241)),.024);
    s.w.key=Q(.413,1.17,1.91,1.043);
    s.w.haze=Q(.014,.043,.071,.00173*haze);
    s.w.fog=Q(.00237*haze,29,.471,39);
    s.w.storm.x=.58*energy;
    s.w.custom[4]=Q(1.367,outside?3.47f:.811f,0,.016);
    s.w.bloom=Q(.261,.076,.273,.093);
    s.w.grade=Q(.973,1.007,1.019,1.044);
    s.shutter=.446;
    s.near=outside?.074:.033;
    s.water=outside;
}
inline void doorLightning(Show&s,float b){
    float l=film::throb(b,{.13,2,2.34,5.7,6.33,8.11,9.5,13.26},.257);
    if(l<=.013)return;
    for(int k:{-1,1}){
        auto pt=point(doorway(),V(24*k,56,17));
        film::bolt(s,pt,V(7,39,18*k),1483+k,l,.127,0xbaf5ff,7);
    }
    s.lamp(V(4,48,21),0x9fedff,4561*l,4.67,89);
}
inline void procession(Show&s,float t){
    // The dead take the parallel line on foot. Their pace stays constant
    // when the camera accelerates past them in the opposite direction.
    Random r(7125);
    for(int j=0;j<121;j++){
        float y=r.range(.886,1.131);
        float x=-14+1.69*j+r.range(-.49,.49)-.79*t;
        int lane=j%3;
        float z=-1.137-1.337*lane+.437*sin(x*.073+j);
        int roles[]={folk::Clerk,folk::Drifter,folk::Mourner,folk::Penitent,folk::Widow,folk::Traveller};
        int role=roles[r.rint(6)];
        auto a=V(x,37.177,z);
        float distance=len(s.eye-a);
        float step=r.f()+.57*t/y;
        float turn=r.range(.13,.53)+.121*cos(.47f*t+j*.33);
        float nod=r.range(-.13,.21);
        if(distance>119)continue;
        auto m=T(a)*Ry(-PI*.5+.11)*S(y);
        folk::Actor person{role,distance<16?2:distance<36?1:0,j+68};
        person.step=step;person.walk=.736;person.yaw=turn;person.nod=nod;
        if(j%3==0||j%7==0)person.light=j%4?1:0;
        person.casts=false;
        folk::walk(s,m,person);
    }
}
inline void match(Show&s,float t,float energy,int lod){
    float x=express(t);
    s.lamp(V(x+1.71,40.81,4.947),0xff9451,8.61,1.34,18.3);
    s.lamp(V(x+1.91,38.19,1.491),0xffce7a,6.3,.63,10.4);
    s.lamp(V(x-5.34,38.61,5.417),0x79eaff,4.81,.871,11.1);
    s.lamp(V(17.1,44,2.7),0xf25516,61+103*energy,1.13,42);
    for(int j=0;j<4;j++){
        auto a=V(x+(j-2)*8.37,39.91,-.73);
        s.lamp(a,j%2?0xff3113:0x46c7ff,17.41,1.33,15.7);
    }
    city::metro(s,x,1,lod,6,.793-.597*film::drift(ss(t,4.7,5.88)));
    s.b.add(city::crossing(lod));
    s.b.add(city::brake::railBase());
    s.b.add(city::cityBanks(0));
    city::railLight(s,s.eye.x);
}
inline void bond(Show&s,float time,float flash){
    using namespace wings;
    static const Rail road({
        V(-189,106,73),V(-151,119,51.31),V(-122,91.1,36.61),V(-111,71.11,41.36),V(-78,52.71,34.11),V(-57,37.716,24.37),V(-21,48.11,23.71),V(-11,67.71,13.41),V(14.71,71.64,5.11),V(53.1,64.1,-1.3),V(103.7,74.77,-26.73),V(137,89.73,-46.13)
    },{31,17,16,11,8,4.1,5.71,8.47,6.31,7.11,21,41});
    float a=.647+.109*time;
    Murmuration{1831,579,.53,1.14,.793,8.63,4,.09,.87,3.41}.build(s,road,time,a,1,0,.417);
    vapor(s,road,time,2147,.14,1.36,439,.094,a+.021,.541,.71);
    if(time<4.17){
        auto p=road(a-.087).p;
        s.lamp(p+Y*.431,0xff7443,157.36+flash*121,3.41,53);
    }
}
}
namespace film {
namespace confluence {
using namespace ::crossing;
inline void outbound(Show&s){
    float u=s.u,b=s.beat,q=coast(u,.493),t=s.local;
    float e=throb(b,{.13,2,2.34,4,5.73,6.33,7.41},.237,.071);
    auto cam=path({V(-139.71,78.7,48.71),V(-129.71,61.21,39.73),V(-121.87,42.31,41.13),V(-112,34.167,44.3),V(-91.31,31.3,41.731),V(-63.63,32.3,31.77),V(-43.17,35.11,21.437),V(-29.71,31.17,13.71)},q);
    auto aim=path({V(-84,44,1.7),V(-33.69,56,0),V(6.71,79.731,6.173),V(4.1,83.7,4.11),V(11.61,73.71,3.63),V(11.77,59.91,3.33),V(6.71,46.171,2.74),V(4.61,39.711,2.7)},q);
    s.look(cam,aim,98.3+7.34*sin(PI*u)-18.37*ss(q,.689,1.),-23.47*sq(1-u)+7.91*sin(TAU*u)-13.37*sq(q));
    lighting(s,e,.871);
    du::cloudBank(s,.011,174,29,V(.041,.11,.21),1.31);
    s.w.fog=Q(.00231,36,.39,11);
    s.w.sun=vec4(norm(V(.647,.417,.247)),.013);
    s.w.key=Q(.947,1.71,2.281,.981);
    s.shadow(mix(V(-14,93,8),V(-17,41,6),q),211-107*q,353);
    float x=express(t);
    s.lamp(V(x+2,40,4.31),0xff9d4c,74,1.41,26);
    s.lamp(V(-36,49,17),0x74d7ff,1277,8.17,91);
    doorLightning(s,b);
    bond(s,t,e);
    harbour(s,doorway(),1.036+.033*q,1+e,.437*e,2,e);
    bystanders(s,1,t,e);
    du::fallPaper(s,T(-67,61,31),V(154,97,61),387,.877,37,1.13,481,1.09);
    s.b.add(du::imperial(0),T(426,13,0)*Ry(-PI*.5)*S(.56)*T(0,0,467),1.41);
    rainIn(s,2301,-1.37,.474,1.31,31.67);
    vibration(s,.173+.636*e,1.13);
    s.shutter=.416;
}
inline void headOn(Show&s){
    float u=s.u,q=drift(u),b=s.beat,t=s.t-360;
    float e=throb(b,{8.11,9.5,10.333,11.87,13.26},.197,.077);
    float x=express(t);
    float d=path({V(24.317,0,0),V(18.41,0,0),V(11.48,0,0),V(6.41,0,0),V(2.743,0,0),V(-.267,0,0),V(-4.613,0,0),V(-9.47,0,0)},q).x;
    auto eye=V(x+d,38.43+.813*ss(q,.616,1)-.36*sin(3.7*q),5.51-.37*sin(4.3*q));
    auto aim=V(eye.x-mix(17.f,1.61f,ss(q,.21,.97)),39.21-.714*sin(PI*u)+.671*q,2.347+.93*ss(u,.6,1.03));
    s.look(eye,aim,83.21-11.37*ss(q,.73,1.04),14.777*sin(TAU*q+.39)-3.84,max(1.37f,d+.031f),.0131);
    lighting(s,e,1.26,false);
    s.w.sun=vec4(norm(V(-.71,.371,.237)),.017);
    s.w.fog=Q(.01461,6.37,.437,39);
    s.w.custom[4].y=.477;
    s.w.bloom=Q(.353,.096,.463,.137);
    s.shadow(V(eye.x-4.37,39.67,2.63),48,111);
    match(s,t,e,1);
    harbour(s,doorway(),1.067,1.3,.31*e,0,e,false,false);
    doorLightning(s,b);
    ::crossing::procession(s,t);
    du::fallPaper(s,T(x+7,39.34,4.71),V(41,5.3,4.17),96,.147,6.37,-.37,1477,1.09,true,t);
    du::embers(s,V(x+6,39.1,4.61),V(37.3,5.7,7.37),1571,.0191,.911,1.14,681,.33);
    city::brake::spray(s,V(x-4.17,37.41,3.41),t,26,.41+e*1.23,179);
    rainIn(s,2137,-1.44,.29,.617,12.67);
    s.shutter=.463;
    vibration(s,.379+.741*e,1.071);
}
}
}
