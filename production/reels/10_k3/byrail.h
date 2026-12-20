#pragma once
#include "chapter_k.h"
#include "chapter_a.h"
#include "boulevard.h"
namespace again {
using namespace home;
using film::drift;
inline float firstTrain(float t){return -29.11+19.317*t;}
inline void dayAir(Show&s,float t,bool far){
    float w=ss(t,.0,29);
    s.w.sun=vec4(norm(V(.247+.024*w,.337+.084*w,-1)),.023);
    s.w.key=vec4(V(7.117,3.411,1.313)*(1.f+.24f*w),.911);
    s.w.dome=Q(.351,.449,.63,0);
    s.w.soil=Q(.231,.169,.117,0);
    s.w.env=Q(DawnCity,.311,2.6,1.16);
    s.w.sky=Q(.731,1.097,.713,1.471);
    s.w.horizon=Q(.921,.593,.331,0);
    s.w.zenith=Q(.076,.243,.51,0);
    s.w.haze=Q(.331,.297,.264,.0038);
    s.w.fog=Q(.00431,47.1,.211,-4);
    s.w.wind=Q(.611,.441,-.046,far?741:29);
    s.w.grade=Q(1.013,1.,.987,1.108);
    s.w.bloom=Q(.201,.057,.231,.064);
    s.w.custom[4]=Q(1.349,.391,0,.009);
    s.w.custom[29]=Q(0,0,.047,.891);
    s.near=.016;
    s.shutter=.5;
    if(far)du::cloudBank(s,.00413,69,21,V(.213,.17,.141),1.17);
}
inline void keepsake(Show&s,float t);
inline void lostCoin(Show&s){
    v3 p=film::supper::resting();
    auto c=p+V(.101,-.0063,.014);
    s.b.put(cylinder,T(c)*S(.018,.0018,.018),gilt);
    s.b.put(ringGeo(.039,56,8),T(c+Y*.0011f)*S(.0168),brass);
    s.b.box(c+Y*.0011f,V(.007,.0006,.007),brown);
    auto thread=Surface(0xc42617,.417,.019).map(Fabric,.341,.251,2,6);
    wire(s.b,"slack",T(p),{V(.101,-.006,.014),V(.094,-.003,.023),V(.039,-.006,.036),
        V(.041,-.004,.017),V(.014,-.005,-.011),V(-.011,-.005,.017),V(-.018,-.006,.023),V(-.041,-.005,.037)},.00063,thread,56,7);
}
inline void lay(Show&s,float t,int lod,bool outsideView=false,float steam=0){
    inside(s,1,.97,.019);
    dayAir(s,t,false);
    flat(s,ident(),lod?1:0,1,1,false,false);
    if(outsideView)s.b.add(block(),ident(),.131);
    else{
        suburb(s,firstTrain(t),1,0);
        window(s,.173,1);
    }
    patter::leaves(s,t);
    lostCoin(s);
    spread(s,ident(),lod,10,true,steam>.001,false,false,true);
    s.w.steamPower*=steam;
    s.w.steamPower.z*=.12;
    s.w.wind=Q(.071,.031,-.016,5.1);
    s.w.fog=Q(.091,1.57,.371,0);
    s.w.haze=Q(.461,.397,.311,.0083);
    s.w.grade=Q(1.026,.996,.973,1.14);
    s.w.key=Q(5.417,3.371,1.83,.791);
    s.w.dome=Q(.193,.279,.367,0);
    s.w.soil=Q(.154,.103,.076,0);
    s.w.custom[4]=Q(1.827,.131,0,.011);
    s.w.bloom=Q(.219,.051,.281,.093);
    s.lamp(V(.147,1.414,-1.62),0xffc578,1.073,.731,3.177);
    s.lamp(V(-.831,1.21,.947),0xb3d9ff,.21,.49,1.93);
    s.lamp(V(.136,.964,.41),0xffc878,.031,.147,.792);
    dustIn(s,V(.043,1.16,-.579),V(1.97,1.37,2.13),1097,.000914,0xffd397,.82,1781,.0374);
    s.near=.004;
}
inline v3 rails(float t){
    return path({V(4.17,7.341,-47.91),V(3.71,6.471,-42.316),V(1.71,5.821,-36.11),
        V(-.33,4.826,-31.41),V(-1.716,4.113,-27.79),V(-2.39,3.77,-23.31),
        V(-2.731,3.143,-18.163),V(-1.711,3.011,-13.39),V(-.416,2.317,-9.97),
        V(.63,2.116,-7.473),V(1.013,2.276,-5.783)},t/5.f);
}
inline v3 doorway(float t){
    return path({V(1.013,2.276,-5.783),V(1.136,2.083,-4.716),V(.661,1.718,-3.961),
        V(-.067,1.437,-3.447),V(-.316,1.286,-2.916),V(-.163,1.391,-2.563),V(.061,1.337,-2.061),
        V(.171,1.241,-1.687),V(.113,1.193,-1.376),V(-.013,1.241,-1.168),
        V(-.111,1.211,-.947)},(t-5.f)/5.f);
}
inline float wingBeat(float t){return .316+.589*sinf(7.821*t)+.059*cosf(15.642*t);}
inline float span(float t){return .154-.0376*ss(t,1.31,6.73);}
inline void glide(Show&s,float t,Mat m){
    crane(s.b,m,wingBeat(t),.031*cos(t*7.821),true,1,.079);
    auto p=point(m);
    s.lamp(p+V(.073,.197,.077),0xffe5a3,.013,.141,.71);
    if(t<8.31){
        float age=ss(t,8.31,1.61);
        glow(s,p,.227,0xfba01d,.081*age);
    }
}
}
namespace film {
namespace dawn {
using namespace again;
inline void returnTrain(Show&s){
    float t=s.local,u=s.u,q=drift(u);
    dayAir(s,t,true);
    auto p=rails(t);
    auto m=movingFrame(rails,t,span(t),.397*sin(2.74*t)+.236*cos(1.631*t),.031*sin(7.821*t));
    auto eye=p+path({V(-.476,-.567,2.637),V(-.417,-.271,2.416),V(-.339,.081,2.773),
        V(-.261,.471,2.919),V(.271,.617,3.611),V(.267,.739,4.13),
        V(-.331,1.04,3.717),V(-.781,.981,3.111),V(-.817,.639,2.477),
        V(-.811,.217,2.146),V(-.796,-.139,1.323)},u);
    auto focus=mix(len(p-eye)*1.097f,len(p-eye),ss(u,.021,.196));
    auto aim=p+path({V(.113,.091,-.076),V(.113,-.107,.071),V(-.019,-.136,.17),V(-.141,-.27,.097),V(.031,.021,0),V(.019,.013,0)},q);
    s.look(eye,aim,31.31+26.37*ss(q,.113,.616)-13.71*ss(q,.741,.997),-.76-7.16*sin(q*5.137),focus,.00873+.0061*(1-q));
    s.shadow(p-Y*6.27,48.69,173);
    s.w.custom[4].y=.89-.617*q;
    s.w.custom[29].z=.046;
    s.w.sun=vec4(norm(V(.197,.201,-1)),.027);
    s.w.fog=Q(.0027,47,.117,-4);
    s.w.grade.w=1.173;
    suburb(s,firstTrain(t),1,1);
    avenue(s,t);
    newday::sleepers(s,firstTrain(t),q,true);
    glide(s,t,m);
    dustIn(s,p,V(9,5.6,7.3),273,.00216,0xffc174,.7,1977,.16);
    microSway(s,.231,.861);
}
inline void returning(Show&s){
    float t=s.t-440,q=drift(s.u),u=s.u;
    auto p=doorway(t);
    auto m=movingFrame(doorway,t,span(t),.243*sin(3.131*t),.053*cos(7.821*t));
    auto offset=path({V(.837,.121,-1.617),V(.731,.131,-1.237),V(.049,.043,-.991),V(-.531,.096,-.731),
        V(-.571,.149,-.576),V(-.297,.214,-.611),V(-.129,.156,-.717),
        V(-.137,.124,-.749),V(-.033,.093,-.687),V(.114,.091,-.716),V(.217,.074,-.557)},u);
    auto eye=p+offset;
    auto aim=mix(V(.171,1.293,-1.537),p+Y*.027,ss(q,-.361,.241));
    auto focus=mix(len(eye-V(.171,1.293,-1.537)),len(eye-p),ss(u,-.116,.154));
    lay(s,t,1,true);
    keepsake(s,t);
    s.w.fog=Q(.0567,2.43,.213,0);
    s.w.key.w=.744;
    s.w.wind.w=7.71;
    s.look(eye,aim,59.73+14.1*sin(q*4.177),3.93*sin(6.311*u)-4.7*sin(11.17*u),focus,.00671-.0047*q);
    s.shadow(p,5.317-2.711*ss(u,.163,.914),19);
    s.w.custom[4].y=.177;
    glide(s,t,m);
    dustIn(s,V(.093,1.231,-2.774),V(1.611,1.516,3.314),893,.00081,0xffd091,1.071,7917,.029);
    microSway(s,.277,.711);
}
}
}
