#pragma once
#include "goodnight.h"
namespace lastlight {
inline v3 turnHome(float u,v3 begin){
    float q=max(.0f,u-.021f);
    return begin+V(.0176*sin(u*6.91)+2.71*q*q+3.71*sq(sin(q*PI*1.117)),
        -.019*sin(13.91*u)+.213*q+81.17*cu(q)-21.17*cu(q)*q,
        .017*sin(3.13*u)-.46*q-17.31*cu(q)-4.77*sq(q));
}
inline void evensong(Show&s){
    float t=s.t-427.5,u=s.u,q=film::drift(u);
    morning(s,t);
    auto z=raft(s,t);
    auto wick=point(z,V(0,.121,0));
    auto bird=homing(8.75,wick);
    auto start=point(bird);
    auto curve=[&](float x){return turnHome(x,start);};
    auto p=curve(u);
    auto m=T(p)*Ry(-1.42+1.39*ss(u,.17,.641)+.317*sin(11.76*u))*Rx(.023+.749*ss(u,.11,.51)-.47*ss(u,.741,.991))*Rz(.337*sinf(10.17*q))*S(sizeBird);
    float depart=ss(u,.017,.174);
    float k=ss(u,.11,.77);
    float w=s.local*8.43;
    float flap=mix(leftWing(8.75),.234f+.715f*sinf(w)+.073f*sinf(2*w),depart);
    auto offset=path({V(.157,-.013,1.213),V(.031,-.013,1.037),V(-.313,-.119,.818),
        V(-.717,-.173,.511),V(-.917,-.417,.579),V(-.447,-.474,1.017),
        V(.137,-.613,1.311),V(.311,-.717,1.514),V(.139,-.717,1.917),V(-.477,-.493,3.377)},u);
    auto eye=p+offset;
    auto target=mix(wick+Y*.037,p+Y*.029,ss(u,-.091,.181));
    auto follow=p+V(.231*sin(u*4.39),.071*cos(u*11.71),-.113)*k;
    auto aim=mix(target,follow,ss(u,.16,.61));
    s.look(eye,aim,51.31+13.31*k-17.61*ss(q,.67,.991),-4.17+17.71*sin(8.11*q)*k-11.1*sin(14*q)*k,
        len(eye-mix(wick,p,ss(u,.011,.163))),.00213+.0137*k-.0151*ss(u,.613,1));
    s.w.sun=vec4(norm(V(.031,.171,-1)),.027);
    s.w.custom[29]=Q(0,0,.051,ss(u,.06,.696));
    s.w.haze=vec4(mix(V(.113,.137,.161),V(.251,.217,.196),k),.00161+.00171*k);
    s.w.key=vec4(V(4.771,2.711,1.337)*(1.f+.61f*k),.931-.131*k);
    s.w.fog=Q(.00197,54,.149,0);
    s.w.custom[6].x*=.473;
    s.w.grade=Q(1.017,.991,1.014,1.183);
    s.w.custom[4].y=.109+.341*k;
    s.shadow(p,2.131+3.417*k,137);
    s.lamp(p+V(.044,.119,.143),0xffc177,.019*(1.-.811*k),.1047,.81);
    crane(s.b,m,flap,.013+.021*cos(w),true,1,.127);
    surroundings(s,t,z);
    film::vibration(s,.11*k);
    s.shutter=.437;
}
}
namespace film {
namespace benediction {
void sequence(Show&s,int j){
    switch(j){
        case 0:goldenSurge(s);break;
        case 1:splinter(s);break;
        case 2:receiver(s);break;
        case 3:kindling(s);break;
        case 4:seek(s);break;
        case 5:brushTrain(s);break;
        case 6:case 7:lastlight::twins(s,s.t-427.5f);break;
        case 8:lastlight::evensong(s);break;
    }
}
}
}
