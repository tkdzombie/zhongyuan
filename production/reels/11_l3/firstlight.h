#pragma once
#include "chapter_j.h"
namespace newday {
using namespace wings;
inline void dawnSky(Show&s,float t,float ev,float warm=1,float cover=1){
    // A cool city underneath, brilliant cloud and sun above: the illuminated
    // walls remain submerged in fog while the roof lines begin to flare.
    s.w.sun=vec4(norm(V(-.281,.231-.073*ss(t,2,27),-.941)),.031);
    s.w.key=vec4(V(7.13,3.616,1.43)*warm,ev);
    s.w.dome=Q(.256,.293,.37,0);
    s.w.soil=Q(.143,.11,.071,0);
    s.w.env=Q(DawnCity,-.091,2.771,1.17*warm);
    s.w.sky=Q(.611,1.093,.917,1.19);
    s.w.zenith=Q(.039,.119,.246,0);
    s.w.horizon=Q(.911,.49,.3,0);
    s.w.haze=Q(.207,.186,.217,.00197*cover);
    s.w.fog=Q(.002873*cover,57,.297,0);
    s.w.seaColor=Q(.013,.041,.071,0);
    s.w.ocean=Q(1.231,.891,.691,.96);
    s.w.water=Q(0,.683,1.17,0);
    s.w.grade=Q(1.021,.986,.974,1.076);
    s.w.bloom=Q(.211,.061,.29,.077);
    s.w.custom[2].x=.27;
    s.w.custom[4]=Q(1.473,3.19,0,.013);
    s.w.wind=Q(3.92,.731,-1.43,1517);
    s.water=true;s.near=.116;
    du::cloudBank(s,.00331*cover,114,39.7,V(.187,.17,.161),1.173);
}
inline const v3 plunge=V(-17.37,0,157.71);
constexpr float contact=3.4375f;
inline const Rail& dive(){
    static const Rail r({
        V(71,183,116),V(-41,273,44),V(-116,269,-81),V(-157,214,-161),V(-113,161,-231),
        V(17,137,-194),V(103,173,-131),V(157,237,-89),V(109,287,-19),V(21,331,44),
        V(-74,314,119),V(-131,249,171),V(-104,161,191),V(-67,93,187),
        V(-26,23,164),plunge,V(13,-81,123),V(46,-173,37),V(13,-271,-11),V(-43,-373,-73),
        V(-101,-561,-99),V(-117,-761,-117)
    },{17,21,17,31,26,17,14,17,21,27,16,17,23,19,11,9,14});
    return r;
}
inline longdeng::Dance cascade(float t){
    auto& path=dive();
    float end=film::migration::knot(path,15);
    auto beat=t/contact;
    // The pearl hits the light first. The head accelerates under gravity and
    // the scales arrive at the same point in succession, at uniform arc-length intervals.
    float distance=t<contact?165.4f*(t-contact)+8.73f*sq(t-contact):165.4f*(t-contact);
    float a=end+distance/path.length;
    float bank=greatriver::trimBank(path,min(end,a))-.11+.311*sinf(2.136*t);
    return longdeng::Dance{path,18.316f,a,13.33333f+t,bank};
}
inline void illuminateDragon(Show&s,float t,float power){
    if(t>contact+3.91)return;
    auto dance=cascade(t);
    auto m=dance.cranium(.147*sinf(t*3.19),-.091*sinf(t*3.1));
    float exit=1-ss(t,contact+2.716,contact+3.91);
    bool eyes=t<contact+.39;
    dance.play(s,m,1,power*exit,.17+.267*film::throb(t,{1.3,2.9},.313,.211),0,0,.47*ss(t,3.07,3.51),1,eyes);
    greatriver::sparks(s,dance,dance.time,exit*1.19,13621,true);
}
inline float impactRing(float age,int tier=0){
    float t=max(0.f,age-.11f*tier);
    return (7+24.31*t+10.3*sqrtf(t))*(1-.17f*tier);
}
inline void swell(Show&s,float t,float energy=1,int detail=1){
    float age=t-contact;
    if(age<=.007||age>8.97)return;
    float power=fade(age,0,.193,6.173,8.916)*energy;
    auto center=plunge;
    s.w.custom[27]=Q(center.x,center.z,age,max(.0001f,power));
    s.w.water.y=.971+.237*power;
    for(int j=0;j<3;j++){
        auto shape=assets.make("shock wave "+str(detail)+":"+str(j),[&](Mesh&g){
            g.sheet(detail&&j==0?791:473,detail&&j==0?83:51,[&](float u,float v){
                return circle(u*TAU,.41*v,1+v);
            });
        });
        auto water=Surface(0x84b7d3,.13,.16,energy*(1.61-.19*j)).shape(Deluge,Q(j,0,0,0)).move(24);
        if(age>.11*j)s.b.put(shape,T(center)*S(impactRing(age)),water);
    }
    // Each column is launched from the expanding ring with its own momentum.
    // Crests shed droplets and turn to foam; disintegrating lanterns fly higher.
    float radius=impactRing(age);
    Random rng(7910543);
    int n=detail?823:531;
    auto axis=norm(s.target-s.eye);
    for(int j=0;j<n;j++){
        Random r(37417+j*733);
        float a=r.f()*TAU;
        float spread=r.range(.013,.139);
        auto outward=circle(a,0,1);
        auto tangent=V(outward.z,0,-outward.x);
        float channel=1.13+.319*sinf(7*a)+.236*cosf(19*a)+.137*sinf(73*a);
        float base=j%7==0?r.range(.53,1.47):r.range(.23,.93);
        float phase=r.f();
        float energy0=r.range(.71,1.317);
        float on=j%3==0?r.range(.11,.66):r.range(.0,2.71);
        float launch=sq(phase)*2.11+on;
        float height=r.range(16.7,39.7)*expf(-.19*launch)*channel;
        float dr=r.range(13,31);
        float start=impactRing(launch);
        float time=age-launch;
        if(time<-.137||time>8)continue;
        for(int i=0;i<(detail?47:29);i++){
            float z=time+r.range(-.317,.113);
            float rr=start+z*(dr+r.range(-5,6));
            float ang=a+spread*r.range(-.81,1.51);
            auto dir=circle(ang,0,1);
            float vel=height*r.range(.661,1.073);
            float vY=vel-9.807*z;
            float h=1.73+r.range(-.47,2.11)+z*(vel-4.9035*z);
            float x=r.range(.7,1.287),w=r.range(.13,.443)*energy0*x;
            v3 p=center+dir*rr+Y*h+tangent*(.31f*z*z);
            if(z<0||h<0||abs(p.x)>214)continue;
            auto d=p-s.eye;
            if(dot(d,axis)<.27f||len(d)>2.717*dot(d,axis)||len(d)<w*5.3)continue;
            float visibility=ss(z,.0,.231)*ss(h,0,1.31)*ss(age,8.419,6.871)*ss(len(d),w*5.31,w*11.73);
            if(visibility<.013)continue;
            bool ember=i%7==0;
            auto velocity=dir*dr+vY*Y;
            v3 tint=lin(ember?0xffb02e:((i+j)%2?0x94edff:0xffecbf));
            if(i%5==0&&detail&&len(d)<164){
                float r0=w*.437*visibility;
                auto loc=T(p)*faceY(velocity)*S(r0,1.37*r0+.0171*len(velocity),r0);
                s.b.put(pearl,loc,Surface(0xffebbd,.096,.487,1.037*energy0).shape(Rice));
            }
            float alpha=visibility*base;
            s.mote(p,w*(ember?.271:.537),tint*((ember?3.911f:1.827f)*alpha),.796f,3,velocity*(ember?.0473f:.0361f));
            if(i%4==3)glow(s,p,w*7.31,ember?0xff7817:0xd4f7ff,.14*alpha);
        }
    }
    float collision=film::hit(age,.091,.714,.211);
    s.lamp(center+Y*5.71,0xff9117,power*(3917+9137*collision),11.17,187);
    glow(s,center+Y*7.17,61+31*collision,0xff6c17,(1.73*collision+.163)*power);
    for(int j=0;j<9;j++){
        float a=j*TAU/9+.313;
        auto p=center+circle(a,5.11,radius);
        s.lamp(p,j%2?0xff8613:0x93ddff,431*power*(.73+collision),6.37,71);
    }
}
}
