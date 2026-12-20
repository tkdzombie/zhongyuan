#pragma once
#include "riverhands.h"
#include "capital.h"
namespace omen {
void channel(Show&s,size_t start,int route){
    for(auto k=start;k<s.b.items.size();k++)s.b.items[k].ob.origin.w+=route*100;
}
void auxiliary(Show&s,v3 eye,v3 axis,float tanHalf,float power){
    auto f=norm(axis);
    auto h=norm(cross(f,Y));
    auto v=norm(cross(h,f));
    s.w.custom[18]=vec4(eye,power);
    s.w.custom[19]=vec4(f,tanHalf);
    s.w.custom[20]=vec4(h,0);
    s.w.custom[21]=vec4(v,0);
}
inline void otherSky(Show&s,v3 moonDirection,float moonSize,float brightness=1){
    s.w.custom[22]=Q(DuNight,-.13,2.171,.97*brightness);
    s.w.custom[23]=vec4(norm(moonDirection),moonSize);
    s.w.custom[24]=vec4(lin(0xff9236)*4.77f*brightness,.39f);
}
const Batch& vision(int level){
    return cached("round the drop"+str(level),[&](Batch&b){
        b.add(du::pagoda(7,level),T(.167,-.27,-2.63)*Ry(-.46)*S(1.02),2.33);
        b.add(du::hall(0,0,true),T(-19,-6.49,2.7)*Ry(.21),1.76);
        b.add(du::hall(0,1,true),T(17.31,-3,-1.7)*Ry(-.47),1.91);
        b.add(du::pagoda(4,0),T(-34.61,-9.37,-34)*Ry(.47),2.09);
        b.add(du::pagoda(5,0),T(28.64,-5.11,-28)*Ry(-.57),1.56);
        for(int i:{-1,1}){
            b.box(V(i*17,-8,0),V(38,18,37),granite);
            b.add(du::pine(3,0,false),T(i*11.4,.09,3.61)*S(1.21));
        }
        b.box(V(.01,-16.44,0),V(139,22,118),granite);
        du::lightBridge(b,V(-20,14,4.91),V(20,16,7.3),9.36,26,.711,0,8);
        Random r(749);
        for(int j=0;j<114;j++){
            auto p=V(r.range(-42,42),r.range(0,44),r.range(-22,15));
            b.put(pearl,T(p)*S(.147),fire(j%3?0xff7a0a:0xffdb88,r.range(1.91,7.63)));
        }
    });
}
void future(Show&s,float u,float power=1){
    auto f=norm(s.target-s.eye);
    auto yaw=atan2f(-f.x,-f.z);
    auto a=T(0,0,0)*Ry(yaw);
    auto p=point(a,V(4.571-8.367*u,18.631+2.311*u,35.613-11.31*u));
    auxiliary(s,p,f,1.584,1.014*power);
    otherSky(s,dir(a,V(-.161+.13*u,.419,-1)),.343,1.06);
    auto begin=s.b.items.size();
    s.b.add(vision(1),a);
    channel(s,begin,4);
}
void beadCrown(Show&s,v3 p,float size,float time,float warm=1){
    if(time<.001||time>1.2)return;
    auto crown=assets.make("water crown",[](Mesh&m){
        m.sheet(181,18,[](float u,float v){
            float a=TAU*u;
            float x=.511+.236*cos(13*a)+.16*sin(7*a+.9)+.13*cos(16*a+.3)+.079*sin(39*a+.41);
            float h=.531+.541*sin(7*a+.39)*cos(4*a)+.317*cos(15*a+1.1);
            return circle(a,(.471+.69*x+.46*h*pow(v,7))*v*v,1.18-.553*sin(v*2.764)+.124*x+.13*sq(v));
        });
    });
    float q=ss(time,0,.43),a=ss(time,1.2,.54);
    auto surf=Surface(0xbdf7ff,.127,.291,.041).shape(TearLens,Q(.74,0,1.7,0));
    s.b.put(crown,T(p-Y*(.16f*size))*Ry(.15*time)*S((.44+.66*q)*size,(.37+.337*q)*size*a,(.44+.66*q)*size),surf);
    Random r(2141);
    for(int j=0;j<79;j++){
        float t=time-r.range(.007,.257);
        if(t<.001)continue;
        float h=t*(r.range(2.5,7.53)-6.27*t);
        float a=TAU*r.f();
        float x=.89+t*r.range(.26,2.71);
        float z=r.range(.017,.092);
        if(h<0)continue;
        s.b.put(ball,T(p+circle(a,h,x)*size)*S(z*size),surf);
    }
}
inline Mat wetFlower(Show&s){
    return bob(O,s.t,s.w,-.083+.011*s.u,1.37);
}
inline Mat anchor(Show&s,Mat m){
    Random gen(170);
    // First petal in the outer whorl.
    float pitch=.215+gen.range(-.048,.044);
    float bank=gen.range(-.09,.09);
    return m*T(0,.013,.01)*Rx(pitch)*Rz(bank);
}
void raindrop(Show&s){
    float u=s.u,t=s.local;
    city::night(s);
    s.w.fog=Q(.009,3.6,.203,1);
    s.w.water=Q(0,.177,.117,.011);
    s.w.ocean=Q(1.34,.87,.021,.931);
    s.w.haze=Q(.031,.067,.096,.0076);
    s.w.grade=Q(.96,1.03,1.081,.967);
    s.w.key.w=1.197;
    s.w.bloom=Q(.251,.063,.34,.119);
    auto m=wetFlower(s);
    auto a=anchor(s,m);
    v3 c=point(a,petalCoord(0,.5,1));
    float r=.00531;
    float loose=ss(u,.126,.417);
    auto birth=point(a,petalCoord(0,.517,.877+.123*loose));
    auto pos=mix(birth+Y*.0046f,c+V(-.0001,-.004,.0047),loose);
    float f=ss(u,.438,.883);
    v3 water=V(c.x-.00191,0,c.z+.0227);
    water.y=swell(water,s.t,s.w);
    float jump=max(0.f,(u-.429f)/.453f);
    pos.y=mix(pos.y,water.y,jump*jump);
    pos.z=mix(pos.z,water.z,jump);
    pos.x=mix(pos.x,water.x,jump);
    float impact=ss(u,.819,.91);
    v3 target=mix(pos,water,impact);
    target.y+=.0021*impact;
    auto eye=target+path({V(.079,.034,.103),V(.063,.013,.079),V(.032,.006,.063),V(.014,.003,.061),V(.003,.0031,.049),V(-.004,.003,.048),V(-.017,.0064,.048),V(-.037,.0167,.056),V(-.044,.031,.079)},film::drift(u));
    s.look(eye,target,56.74-19.886*pulse(u,.55,.29),-9.3+21.61*u,len(eye-target)-.634f*r,.000048f+.000241f*sq(1-ss(u,0,.347)));
    s.near=.00041;
    s.w.custom[4]=Q(1.261,.006,0,.0067);
    s.shadow(c,.371,2.13);
    future(s,u,.963+.27*f);
    quay::original(s,m,.913,2);
    if(u<.937){
        float aspect=1+.31*pulse(u,.334,.064)-.19*pulse(u,.14,.18)+.018*sinf(46*u)*ss(u,.466,.531);
        auto x=T(pos)*Ry(.241*sin(t*2.11))*Rz(.133*sin(t*6.71))*S(r/sqrtf(aspect),r*aspect,r/sqrtf(aspect));
        s.b.put(sph,x,Surface(0xd3e5eb,.071,.034).shape(TearLens,Q(1.106,.1,.151,0)));
    }
    if(u>.875){
        float tm=(u-.875f)*7.471f;
        beadCrown(s,water,.0091,tm);
        s.w.custom[3]=Q(water.x,water.z,tm*.311,1.61);
    }
    s.w.custom[5].x=water.y;
    s.w.custom[5].y=1;
    s.lamp(target+V(-.061,.074,.047),0xfb9a53,.0061,.0091,.311);
    s.lamp(target+V(.073,.083,-.021),0x57c9ff,.0071,.011,.438);
    s.lamp(target+V(-.01,.167,.031),0xffeba7,.0043,.006,.51);
    s.lamp(V(.41,.36,-.77),0x729fff,.47,.087,1.391);
    s.shutter=.419;
}
}
