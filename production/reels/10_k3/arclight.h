#pragma once
#include "rushlights.h"
namespace greatriver {
inline const Rail& torrent(int j){
    static const Rail right({
        V(161,431,-73),V(226,334,34),V(177,246,131),V(69,184,167),V(-9,163,117),
        V(-17,86,16),V(76,57,71),V(113,54,171),V(53,33,341),V(-29,18,553),V(-91,23,841)},
        {11,7,11,9,6,11,9,21,11,7,19});
    static const Rail left({
        V(-231,417,-241),V(-151,317,-137),V(-71,194,51),V(96,119,111),V(57,66,167),V(-23,31,147),
        V(-61,26,201),V(-41,14,343),V(61,9,517),V(167,61,811)},
        {11,7,11,9,6,11,9,14,9,21});
    return j==1?right:left;
}
inline void flightpath(Show&s,float t,float fire,float intensity,bool birds){
    for(int k:{-1,1}){
        auto&line=torrent(k);
        vapor(s,line,t,7441,.291,fire*1.41,446+k,.13,1,1,k>0?.337:.971);
        if(birds)Murmuration{1461,991+k,.631f,2.181f,1.217f*intensity,21.417f,6,.127f,.631f,13.47f}.build(s,line,t,.473+t*.173,1,.017,.617);
        else tide::candleway(s,line,43+k,4891,.0,1,1,.131,t,3.73,fire,29.37);
        wisps(s,line,"pilgrimageExt"+str(k),t,6,.071,1.37*fire,721+k,.641);
    }
}
}
namespace film {
namespace confluence {
inline void span(Show&s){
    float q=drift(s.u),t=s.local+5.8333333f,b=s.beat;
    float beat=throb(b,{80,81.37,82.5,84,86,86.71,87.41},.331,.117);
    auto &rail=spiral();
    float a=leg(rail,18.147,23.74,q);
    float bank=trimBank(rail,a)-.19+.291*sin(t*3.13);
    auto beast=longdeng::Dance{rail,17.63,a,t,bank};
    auto m=beast.cranium(.166*cosf(t*3.61),-.114*sinf(3.471*t),.053*sin(t*3.91));
    auto p=point(m);
    auto eye=path({
        V(113.1,10.17,497),V(67,27.11,579),V(14,51.374,643),V(-31.13,79.37,693),
        V(-71.63,109.37,721),V(-111,131.37,717)},q);
    auto aim=path({V(39.31,93.17,163),V(6.11,116.17,151),V(-26.73,129.7,117),V(-34.17,141.1,113),
        V(-17.17,143.71,117),V(3.17,147.17,127)},q);
    s.look(eye,aim,86.71-17.61*q,-11.3+17.31*q-5.17*sin(q*5.61),len(eye-aim),.167);
    illumination(s,beat,.437);
    s.w.fog=Q(.00116,113,.39,19);
    s.w.haze=Q(.023,.063,.097,.000873);
    s.w.key=Q(.716,1.367,2.174,.986);
    s.w.storm.x=.37*beat;
    s.w.custom[4].y=4.67;
    s.w.sun=vec4(norm(V(.747,.313,-.613)),.034);
    s.w.bloom=Q(.287,.071,.393,.141);
    du::darkMoon(s,-.73,.371,.147,.981,.131);
    du::cloudBank(s,.00461,194,43.1,V(.051,.129,.204),1.237);
    s.shadow(aim,671,1461);
    beast.play(s,m,1,1.416+.211*beat,.317+.131*sin(t*3.11),.63+.19*beat,-.117);
    sparks(s,beast,t,1.071+.193*beat,16931,true);
    kingdoms(s,t,beat,.817,false,1);
    migration::suspended(s,migration::antipodes(.91,.016,-11,-71,.057),1.33,1,9);
    flightpath(s,s.local,.827+.171*beat,1.057,true);
    for(int j:{-1,1}){
        auto from=V(141*j,423,-271+113*j);
        auto toward=V(151*j,159,0);
        auto boltFlash=throb(b,j<0?std::initializer_list<float>{80.f,82.5f,86.71f}:std::initializer_list<float>{81.37f,84.f,86.f,87.41f},.31,.11);
        bolt(s,from,toward,71+j,boltFlash,.513,j<0?0x91f0ff:0xff9641,8);
    }
    du::embers(s,eye+norm(aim-eye)*103,V(417,174,371),2177,.061,7.49,2.17,441,.53);
    vibration(s,.316+.47*beat);
    s.shutter=.279;
}
}
}
