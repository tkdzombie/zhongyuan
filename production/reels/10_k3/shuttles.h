#pragma once
#include "absent.h"
namespace crossing {
inline const wings::Rail& pluck(){
    static const wings::Rail n({
        V(87.41,36.714,17.77),V(101,47.711,23.417),V(108.217,52.13,20.714),V(113.617,57.714,8.117),
        V(121.13,64.123,1.11),V(132.461,74.711,-.61),V(142.47,84.273,-.67),V(158.217,88.631,.39),
        V(167.713,94.641,6.117),V(167.211,104.31,15.17),V(151.638,113.714,21.73),V(134.11,117.816,16.411),
        V(119.37,111.171,3.917),V(101.17,94.71,-14.31),V(84.117,83.17,-17.7),V(64.37,76.1,-13.411)
    },{5,6,4,3,4,2.3,1.7,2.2,2.7,4.1,5.3,4.7,5.1,6.3,8.7,5.3});
    return n;
}
}
namespace crossing {
inline Mat eastward(){return T(-34.1,-7.317,0)*Ry(PI*.5)*S(fortressSize);}
inline Mat suspendedGate(){return T(-34.1,563.13,0)*Ry(PI*.5)*Rz(PI)*S(fortressSize);}
inline const v3 pivot=V(21,271.41,0);
inline Mat bellBridge(){return T(pivot)*Ry(PI*.5);}
inline void instrument(Show&s,float strike,float tremor,int detail){
    auto c=bellBridge();
    auto r=c*T(0,26.37,0)*Ry(.117)*Rz(.079*sin(strike*3.7))*S(67);
    du::windBell(s,r,.531*sin(strike*6.19f),.036f*sin(strike*4.4f),.113,detail,false,true);
    auto pole=c*T(0,36.7,0);
    s.b.box(pole,O,V(86.7,6.71,6.76),du::patina);
    for(int k:{-1,1}){
        du::chain(s.b,c,V(k*36.11,36.73,0),V(k*44.11,75.7,-4),1.34,2.71,detail,.17,du::cutgold);
        s.b.box(pole,V(0,k*3.187,.0),V(88.1,.72,7.16),du::cutgold);
        for(int j=0;j<4;j++){
            auto m=c*T(k*(32.17+j*6.71),32.71-j*4.371,3.1);
            du::invocation(s.b,m,6.1,55+j*7.9,j%2?2:3,819+5*k+j,detail,1.61);
        }
        s.lamp(point(c,V(k*16.94,-3.4,19.17)),k>0?0x74edff:0xff5721,1847+3167*tremor,4.71,103);
    }
    glow(s,point(c,V(0,-6,17)),6.7,0xff6f19,tremor*2.13);
}
}
namespace film {
namespace confluence {
using namespace wings;
inline void cables(Show&s){
    float u=s.u,q=drift(u),t=s.local,b=s.beat;
    auto& route=pluck();
    float a=migration::knot(route,1),z=migration::knot(route,14);
    float d=mix(a,z,q);
    auto e=route(d);
    float heat=throb(b,{20.13,21,21.71,23.43,24.13,25.5},.173);
    v3 eye=route.loc(d-.041,.373*sin(5*q),.517*cos(7.31*q));
    v3 aim=mix(e.p,route.loc(d+.029),.4f);
    s.look(eye,aim,91.61+10.81*sin(PI*q),28.47*cos(TAU*q-.37)+41.71*sin(q*8.81)+17.413*q,len(eye-e.p),.023);
    lighting(s,heat,.86);
    du::darkMoon(s,1.87,.36,.167,1.211,.36);
    s.shadow(eye+e.f*31,91,273);
    s.w.fog=Q(.00371,21,.331,19);
    s.w.sun=vec4(norm(V(.671,.51,-.417)),.023);
    s.w.key=Q(.747,1.37,2.076,.976);
    s.w.custom[4].y=1.379;
    bystanders(s,1,s.t-360,heat);
    harbour(s,eastward(),1.039,1.371,.33*heat,0,heat,false);
    instrument(s,0,0,0);
    du::fallPaper(s,T(143,91,0),V(79,94,39),171,.527,9.37,.49,233,1.23);
    du::embers(s,V(121,79,3),V(94,71,47),2913,.046,1.93,1.31,63,.116);
    for(int k:{-1,1}){
        float power=k<0?throb(b,{21,21.71,25.5},.176):throb(b,{23.43,24.13},.219);
        bolt(s,V(151,156,3.7*k),V(71,45.31,13.91*k),1161+k,power,.089,k<0?0x64daff:0xffdc88,6);
    }
    Murmuration{731,1461,.67,.773,.641,8.31,5,.15,.85,.97}.build(s,route,t,d+.023,1,0,.277);
    guide(s,[&](float q){return route.loc(mix(a,z,q));},q,1.873,t*1.14,.611*sin(8*q+1),s.dur,2.31,true,true);
    rainIn(s,1531,-1.84,.339,.77,21.7);
    s.shutter=.366;
    vibration(s,.146+.461*heat);
}
}
}
