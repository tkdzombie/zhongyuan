#pragma once
#include "formation.h"
#include "chapter_h.h"
#include "chapter_e.h"
namespace film {
namespace migration {
using namespace earth;
using namespace wings;
inline void robeFlight(Show&s){
    float u=s.u,b=s.beat,q=coast(u,.627);
    Gesture h(64+b*.8);
    sanctum(s,h,8);
    auto p=sigil(h);
    auto eye=path({V(-5.407,-2.261,1.013),V(-4.716,-1.793,.581),V(-3.679,-1.417,.694),V(-2.683,-.967,1.163),V(-1.917,-.636,1.317),V(-1.45,-.917,1.62),V(-1.27,-1.117,2.316),V(-1.714,-.911,3.617),V(-1.174,-.476,3.476)},q);
    auto target=path({V(-3.131,-1.613,.791),V(-1.874,-1.573,.59),V(-1.581,-1.163,.369),V(-1.19,-1.041,.481),V(-.746,-1.561,1.361),V(-.417,-1.716,2.414),p+V(-.11,-.127,0),p+V(0,.083,0)},q);
    float d=ss(q,.137,.73);
    auto focal=path({V(-2.84,-1.41,.547),V(-1.614,-1.193,.447),V(-1.237,-1.111,.671),V(-.44,-1.356,2.071),p,p},q);
    float focus=len(eye-focal);
    float roll=path({V(-16.2,0,0),V(6.3,0,0),V(42.1,0,0),V(19.1,0,0),V(-18.3,0,0),V(-39.65,0,0),V(-23.7,0,0),V(8.3,0,0)},q).x;
    s.look(eye,target,84.4+4.1*sin(PI*u)-32.1*ss(u,.611,1.066),roll,focus,.013+.0041*d);
    s.shadow(mix(V(-2.71,-1.47,.01),p,d),4.317-1.41*d,11.11);
    s.w.custom[4]=Q(1.719,.156,0,.013);
    s.shutter=.417;
    s.near=.011;
    swept(s,h,1);
    du::embers(s,V(-2.41,-1.13,1.117),V(6.23,2.833,3.111),1471,.00711,.311,2.63,51,.621);
    vibration(s,.417*(1-u)*throb(b,{0,2,4,7,8},.637),1.12);
}
inline v3 takeoff(float q){
    static const Rail a({sigil(Gesture(72.08)),V(.214,-.564,2.961),V(.474,-.271,3.271),V(.47,.26,3.77),V(-.224,.861,4.341),V(-.877,1.131,5.171),V(-1.676,1.287,6.636),V(-2.186,.911,8.139),V(-1.914,.611,10.27),V(-.314,-.37,12.917),V(1.746,-1.791,16.391),V(2.071,-3.261,19.617),V(1.776,-5.7,22.117)});
    return a.loc(q);
}
inline void liftBird(Show&s){
    float u=s.u,t=s.local,b=s.beat;
    float q=.056*u+.944*powf(u,2.493f);
    float plume=ss(b,10.073,11.291);
    Gesture h(72+t*1.6);
    float dip=ss(u,.671,.97);
    dawnLight(s,1.047,.31,t,1.317);
    horizon(s,.378*(1.-dip));
    s.w.grade=Q(.981,1.014,1.073,1.041);
    s.w.sky.z*=1-.676*dip;
    s.w.zenith=vec4(mix(V(.006,.029,.054),V(.002,.009,.027),dip),0);
    s.w.haze=vec4(mix(V(.223,.134,.081),V(.014,.041,.087),dip),.009+.033*dip);
    s.w.fog=Q(.011+.034*dip,2.74,.346,-3.3);
    s.w.wind.w=63;
    du::cloudBank(s,.296,-5.373,1.471,mix(V(.371,.241,.154),V(.061,.171,.296),dip),.714);
    bearer(s.b,ident(),1,h.t,h.lift,h.bow,h.angle,h.wind,1.317);
    scarves(s.b,ident(),1,h.t,h.wind);
    halo(s.b,ident(),1,h.t,h.light);
    aureole(s,ident(),h.t,h.light);
    v3 p=takeoff(q);
    auto eye=p+path({V(-.762,.061,1.043),V(-.413,-.091,1.275),V(.443,-.36,1.741),V(.661,-.561,1.978),V(.334,-.681,2.246),V(-.743,.017,2.643),V(-2.311,1.013,1.794),V(-2.34,1.13,.041),V(-1.411,1.48,-2.637)},drift(u));
    auto target=mix(p+V(.031,.073,0),V(0,.189,.237),pulse(u,.513,.196)*.116);
    auto dir=norm(takeoff(q+.007)-takeoff(q-.007));
    target+=dir*(ss(u,.591,.98)*.437f);
    float f=len(p-eye);
    s.look(eye,target,57.131+26.71*ss(u,.071,.771),7.471-13.33*sin(TAU*u)+37.641*ss(u,.631,1),f,.009+.019*ss(u,.263,.811));
    s.near=.014;
    s.shadow(p,3.57+.831*q,24);
    s.w.custom[4]=Q(1.574,.171,0,.015);
    s.shutter=.416;
    swept(s,h,1);
    float flap=t*.936+.166*sin(t*4.313)+.046;
    float bank=.517*sin(7.817*u)-.273*sin(18.11*u);
    guide(s,[&](float a){return takeoff(a);},q,.473,flap,bank,s.dur,1.141+.58*plume,true,true);
    static Rail smoke({V(0,-1.093,2.647),V(-.236,.34,4.361),V(-1.577,1.17,6.63),V(-2.343,.611,9.713),V(-.597,-.331,13.71),V(2.179,-2.157,17.83),V(2.373,-5.31,22.37)}, {.31,1.91,1.37,2.96,4.1,3.61});
    vapor(s,smoke,t,2747,.0131,1.332,4771,.281,q+.33,.937,.671);
    if(q>.091){
        static Rail back({V(-.13,-1.227,1.891),V(.261,.146,4.817),V(-1.577,.936,6.63),V(-2.343,.611,9.713),V(-.597,-.331,13.71),V(2.179,-2.157,17.83),V(2.373,-5.31,22.37)}, {.41,2.14,1.41,2.31,3.17,3.41});
        Murmuration{731,171,.733,.259,.531,4.1,7,.197,.813}.build(s,back,t,max(.0f,q-.103f),ss(q,.104,.674),0,.18);
    }
    glow(s,p,.671,0xffc55f,.057+.169*throb(b,{10,12,14,17.5},.31,.171));
}
}
}
