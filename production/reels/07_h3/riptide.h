#pragma once
#include "threshold.h"
namespace film {
namespace migration {
using namespace threshold;
inline const Rail& upwards(){
    static const Rail h({
        V(-7.1,2.07,-8.11),V(-9.8,1.67,-21),V(-6.74,1.147,-34.317),V(3.91,2.63,-46.14),
        V(8.36,5.47,-57.71),V(5.61,9.147,-66.61),V(-1.689,16.771,-68.177),
        V(-7.94,24.33,-60.31),V(2.61,38.171,-55.814),V(5.03,51.31,-65.33),
        V(-2.171,75.311,-66.47),V(-3.861,106.17,-59.71),V(4.71,127.84,-62.91),
        V(1.87,151.71,-68.741),V(-1.931,179.717,-59.717),V(1.75,209.637,-61.771),
        V(3.134,253.711,-65.491),V(-16.39,291.714,-57.171)
    },{4,5,2.1,3.7,3.4,4.1,3.14,3.3,5.1,5.7,6.3,7.6,8.3,11.4,18,23,51,74});
    return h;
}
inline void towpath(Show&s){
    float u=s.u,q=drift(u),b=s.beat,t=s.local;
    auto& line=upwards();
    float a=knot(line,2),z=knot(line,9),m=mix(a,z,q);
    auto p=line(m);
    auto energy=throb(b,{32.5,34,35.5,36.25,37.5},.437,.091);
    v3 eye=path({V(-18.41,2.671,-21.831),V(-17.33,3.116,-24.619),V(1.316,3.391,-24.716),V(26.417,5.61,-30.74),V(43.11,7.913,-59.131),V(34.713,14.17,-96.717),V(-2.341,18.77,-108.151),V(-29.63,21.941,-94.31)},q);
    auto target=mix(p.p,eyeOfStorm+Y*(3.77f+57.7f*sq(q)),ss(q,.037,.467));
    s.look(eye,target,69.417+19.3*ss(u,.093,.591),12.7*cos(q*PI*2.37)+9.47*q,len(eye-p.p),.0561);
    du::fengduAtmosphere(s,1.143,1.043);
    du::darkMoon(s,.17,.317,.161,1.147);
    s.w.haze.w=.00267;
    s.w.storm.x=.413*energy;
    s.w.fog=Q(.00417,17,.448,1.37);
    s.w.wind.w=527;
    s.w.water=Q(0,.941,1.26,.083);
    s.w.bloom=Q(.267,.083,.361,.137);
    s.w.custom[4]=Q(1.641,2.17,0,.013);
    s.shadow(eyeOfStorm+Y*(26*q),98.1);
    float force=ss(u,.047,.376);
    float ht=-8.36+164.73*powf(ss(u,.047,1.24),1.067);
    if(force>.001)funnel(s,t,ht,.411*energy+force,1);
    s.b.add(du::bridge(0));
    du::lanternRain(s,V(0,63,-34),V(217,119,187),611,1.271,4.71,1.316);
    wandering::cloudsOverTown(s,0,.874);
    du::embers(s,V(2.73,32,-91.117),V(153,93,116),1973,.0431,3.61,1.671,42,.37);
    if(b>33.714f){
        auto z=eyeOfStorm+V(7.31,51.13,-11.71);
        bolt(s,V(-43,216,-17.7),z,991,hit(b,34,.257),.063,0x50cef7,6);
        bolt(s,V(93,337,47),z,613,hit(b,36.25,.213),.097,0x88cfec,7);
        bolt(s,V(-117,313,87),z+Y*43.711f,1917,hit(b,37.5,.173),.137,0xb9eaff,6);
    }
    Murmuration{2501,781,.337,1.067,.437,13.7,5,.096,.53,.713}.build(s,line,t,m+.014,1,-.019,.21);
    vapor(s,line,t,3973,.091,1.931,481,.089,m+.171,.531,.53);
    guide(s,[&](float u){return line(mix(a,z,u)).p;},q,1.531,t*1.16,.373*sin(11*t),s.dur,1.83,true,true);
    s.shutter=.417;
    vibration(s,.837*energy+.131*force,.91);
}
inline void climb(Show&s){
    float u=s.u,q=.619*u+.381*sq(u),t=s.local+3,b=s.beat;
    auto& line=upwards();
    float a=knot(line,9),z=knot(line,15),m=mix(a,z,q);
    auto p=line(m);
    auto eye=mix(eyeOfStorm+Y*p.p.y,p.p,.516f)+circle(12.76*u+1.613,-13.17-2.713*q,3.7-.713*q);
    auto target=mix(p.p,eyeOfStorm+Y*293.71f,ss(q,.331,.893)*.86);
    s.look(eye,target,91.63-18.61*ss(q,.73,.964),121.74*coast(u,.147)-121.74,len(eye-p.p)+121*ss(q,.713,.964),.0416);
    s.vertical=Z;
    du::fengduAtmosphere(s,1.137,.931);
    s.water=false;
    s.w.sun=vec4(norm(V(.36,.89,-.116)),.041);
    s.w.horizon=Q(.013,.033,.067,0);s.w.zenith=Q(.114,.249,.38,0);
    s.w.wind=Q(.737,1.173,-.316,346);
    s.w.haze=Q(.027,.071,.114,.003311);
    s.w.fog=Q(.0071,24,.291,67);
    s.w.key=Q(.481,1.308,2.139,.943);
    s.w.grade=Q(.921,.996,1.09,.931);
    float flash=throb(b,{38.3,39,41,42.5,43.41},.213,.11);
    float pass=ss(b,43.34,44.17);
    s.w.storm.x=.574*flash+2.17*pass;
    s.w.bloom=Q(.247,.077,.317,.12);
    s.w.custom[4]=Q(1.61,2.167,0,.013);
    du::cloudBank(s,.026,159,11.63,V(.31,.421,.531),.793);
    s.w.custom[9]=Q(.16*(1.-q),0,0,.213*(1.-q)+.41*pass);
    s.shadow(p.p,78.37,387);
    funnel(s,t,197,1.4+flash,2);
    {
        Show city;
        auto portal=T(eyeOfStorm)*T(0,331.77,0)*Rx(PI*.5)*S(.731)*T(0,-53,0);
        secondary(city,s,portal);
        city::citySet(city,27.16+(t-5.77)*37.26,s.t,true,0);
        anchor(s,city,portal,1.46,1,6);
        // River image in the exit pupil. Compress its vertical scale and reduce its albedo.
        if(q>.41){
            s.b.add(city.b,portal*S(1,-.78,1),.66,.49);
        }
    }
    du::lanternRain(s,eyeOfStorm+Y*103.4f,V(41,186,41),691,.71,9.14,.731);
    Murmuration{1437,438,.421,1.117,.727,8.43,4,.196,.81,1.733}.build(s,line,t,m+.063,1,.051,.23);
    Murmuration{851,583,.374,.617,.483,8.1,3,.111,.23,1.431}.build(s,line,t,m+.181,.791,.013,.341);
    vapor(s,line,t,4927,.061,2.31,371,.131,m+.241,.713,.17);
    guide(s,[&](float u){return line(mix(a,z,u)).p;},q,1.637,t*1.17,.513*sin(6*t),s.dur,2.31,true,true);
    if(pass>.01)glow(s,eye+Y*7.63f,21.73,0xb9f6ff,pass*1.913);
    s.shutter=.413;
    s.near=.11;
    vibration(s,.731*flash+.19,1.16);
}
}
}
