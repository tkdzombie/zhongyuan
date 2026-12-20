#pragma once
#include "riptide.h"
#include "rivercrossing.h"
namespace film {
namespace migration {
inline const Rail& rift(int side){
    static const Rail p({
        V(-23,239,-383),V(13,194,-303),V(71,153,-219),V(133,141,-155),V(147,91,-97),V(82,63,-21),V(-67,78,65),V(-147,137,112),V(-183,161,231),V(-109,136,321),V(54,114,398),V(116,101,566),V(19,54,733)
    },{7,12,14,23,11,7,16,23,17,13,18,39,61});
    static const Rail m({
        V(43,231,-361),V(-103,174,-261),V(-137,152,-124),V(-84,121,-51),V(47,141,94),V(177,192,133),V(193,179,211),V(146,123,260),V(78,83,323),V(47,44,431),V(-96,33,600)
    },{13,26,31,9,7,14,11,7,13,23,41});
    return side>0?p:m;
}
inline void sundering(Show&s,float fire=1,float haze=1,float density=1){
    du::fengduAtmosphere(s,haze,1.073);
    s.w.haze=Q(.018,.043,.078,.00127*haze);
    s.w.fog=Q(.00163*haze,68,.471,1);
    s.w.key=Q(.393,.861,1.53,1.067);
    s.w.soil=Q(.153,.084,.047,0);
    s.w.dome=Q(.097,.142,.22,0);
    s.w.bloom=Q(.267,.081,.371,.137);
    s.w.wind=Q(6.71,.79,-1.34,1471);
    s.w.sun=vec4(norm(V(.413,.44,-.671)),.033);
    s.w.water=Q(0,.941,.973,.071);
    s.w.custom[4]=Q(1.64,3.716,0,.0097);
    s.w.custom[2].x=.513;
    s.shutter=.457;
    s.near=.143;
    du::darkMoon(s,.233,.213,.143,1.27*fire,.413);
    du::cloudBank(s,.0091*density,118,33.1,V(.072,.169,.263),1.421);
}
inline Mat antipodes(float surge=0,float angle=0,float x=0,float z=0,float rotation=0){
    return T(x,546.731-61.73*surge,z-417)*Ry(rotation)*Rz(PI+angle)*S(.961)*T(0,0,467);
}
inline void suspended(Show&s,Mat root,float power,int detail=1,int limit=9){
    Show hell;
    secondary(hell,s,root);
    du::skyline(hell.b,detail);
    du::cityLamps(hell,1.137);
    if(detail)du::upperFalls(hell,1.16);
    du::lanternRain(hell,V(0,87,-171),V(536,191,687),1487,1.24,3.86,1.131);
    anchor(s,hell,root,power,1,limit);
}
inline void transfer(Show&s,float t,float alive=1,int level=1){
    float a=.41+.0931*t;
    for(int k:{1,-1}){
        auto& line=rift(k);
        float v=a-(k>0?0:.11);
        Murmuration{level?1983:1221,41+k*3,.456f,k>0?1.85f:1.371f,.811f*alive,10.61,4,.091,.77,4.17}.build(s,line,t,v,1,0,.337);
        vapor(s,line,t,3147,.361,1.711*alive,681+k,.0561,v+.017,.473,.171);
        wisps(s,line,"confluence"+str(k),t,4,.0291,.361*alive,k+711,.417);
    }
}
inline void ascent(Show&s){
    float u=s.u,t=s.local,q=coast(u,.617),b=s.beat;
    float force=throb(b,{45.91f,46.27f,50.f,51.71f,52.33f},.296,.071);
    float flash=1-ss(u,-.03,.114);
    float pull=ss(u,-.27,1.1);
    auto eye=path({V(-7,46.31,103),V(-21.11,37.71,157),V(-31.81,26.11,207),V(-17.83,17.91,291),V(24.91,17.41,386),V(71.13,28.71,477),V(97.47,64.411,586)},q);
    auto aim=path({V(41,44.13,-93),V(36,69.61,-221),V(21,129.41,-241),V(1.61,156,-198),V(-7.811,159.731,-161),V(-13.31,169.61,-141),V(-35,165.63,-153)},q);
    s.look(eye,aim,83.7-19.1*ss(q,.652,1.137),-9.17*sq(1-u)+5.31*sq(u));
    sundering(s,1.16,.636,.61);
    s.w.storm.x=.43*force+2.13*flash;
    du::darkMoon(s,-.083,.114,.117,1.47,.537);
    s.w.custom[1]=Q(.17,1.831,3.12,.713);
    s.w.sun=vec4(norm(V(-.124,.146,-.973)),.031);
    s.w.key=Q(.431,1.131,1.633,1.073);
    s.w.fog=Q(.001291,47,.379,.34);
    du::cloudBank(s,.00661,193,27,V(.024,.123,.231),1.43);
    s.shadow(V(0,117,-47),476,1271);
    auto top=antipodes(pull,-.133+.194*pull,0,0,.043);
    suspended(s,top,1.638,1,9);
    city::citySet(s,27+33*t,s.t,true,1);
    du::lanternRain(s,V(0,31,39),V(388,81,537),786,1.13,6.73,.87);
    du::embers(s,V(7.3,64,211),V(393,156,431),2318,.14,5.7,1.431,33,.47);
    transfer(s,t,1.171);
    if(flash>.001)glow(s,eye+norm(aim-eye)*15,44.71,0xcdffff,1.37*flash);
    for(int k:{-1,1}){
        auto pt=point(top,V(-k*71.7,201.7,-411.713));
        float pow=k<0?throb(b,{45.91f,46.27f,51.71f,52.33f},.246,.071):hit(b,50,.36,.081);
        bolt(s,pt,V(k*151,159.3,0),612+k*13,pow,.37,k<0?0xbcd8ff:0x5ad7ff,7);
        if(pow>.01)s.lamp(V(k*151,161,4.11),0x76caff,68317*pow,18,263);
    }
    vibration(s,force*.821+.077,1.17);
}
}
}
