#pragma once
#include "arclight.h"
namespace greatriver {
inline const Batch& meridians(int lod){
    return cached("armillary"+str(lod),[&](Batch&b){
        using namespace longdeng;
        for(int j:{-1,1}){
            b.put(ringGeo(.0137,lod?173:77,9),T(0,j*.043,0),lemon);
            b.put(ringGeo(.0063,lod?181:77,9),T(0,j*.073,0),ormolu);
        }
        b.put(ringGeo(.037f,lod?169:77,11),S(.986,1,.986),enamel);
        int n=lod?96:48;
        for(int i=0;i<n;i++){
            float t=i*TAU/n;
            Mat m=Ry(t)*T(0,0,1.017);
            if(i%8==0){
                b.put(ball,m*S(.031,.061,.024),lemon);
                b.put(ball,m*T(0,.0,.011)*S(.021,.044,.017),velvet);
                if(lod)for(int k:{-1,1}){
                    b.put(pearl,m*T(.0,.097*k,-.013)*S(.011,.019,.011),thread);
                    b.put(post,m*T(.0,.13*k,-.013)*S(.006,.051,.006),brassHorn);
                }
            }else b.box(m,O,V(.011,i%2?.031:.047,.014),ormolu);
        }
    });
}
inline void sunSeed(Show&s,v3 p,float r,float t,float unfurl,float power,float advance,int detail=1){
    auto orb=T(p)*Rz(.276*t)*Ry(t*.533)*Rx(.513*sin(t*2.7))*S(r);
    s.b.put(detail?sph:ball,orb,Surface(0xffd671,.19,.647,power).shape(SunJade,Q(unfurl,0,0,0)));
    for(int j=0;j<3;j++){
        auto m=orb*Rz(.437+j*PI/3+t*.741)*Rx(.37+j*PI/3+(j%2?1:-1)*1.631*unfurl)*
               Ry(sinf(t+j*.73)*2)*S(1.041+.114*unfurl+.037*j+advance*(.36+.791*j));
        s.b.add(meridians(detail),m,.711+power*.61);
    }
    // Helical wrought-wire arcs lift from the pearl as its cage expands.
    if(detail){
        for(int i=0;i<17;i++){
            auto arc=assets.make("plasma"+str(i),[&](Mesh&g){
                float alpha=rnd(761+i*79)*TAU;
                auto path=[=](float u){
                    float a=alpha+u*3.213;
                    float h=(.17+.26*cos(alpha))*sin(3.14159*u)+.037*cos(11.31*u);
                    float r=1.036+.061*sinf(3.11*u+alpha)+.017*cos(u*13.73)+.03*h;
                    return V(r*cosf(a),r*sinf(a),h);
                };
                sweep(g,107,5,path,[](float u){return .0031*fade(u,0,.19,.74,1)+.0003;});
            });
            auto layer=orb*Ry(.731*i+t*.717)*Rx(.39*i+t*.611)*S(1+.11*sin(i*3.11+t*2.731)+advance*rnd(1237+i)*.614);
            s.b.put(arc,layer,fire(i%2?0xff9e13:0xffdb79,power*2.316));
        }
    }
    s.lamp(p+Y*(r*.717),0xff7921,power*sq(r)*9.36,r*1.17,r*21);
    s.lamp(p-Y*(r*.617),0xffc343,power*sq(r)*6.13,r*1.13,r*17);
    glow(s,p,r*1.831,0xff9219,.397*power);
    glow(s,p,r*4.317,0xff5f07,.136*power);
    s.w.custom[25]=vec4(p,r*1.137);
    s.w.custom[26]=Q(power*1.716,power*.719,power*.146,.077*t);
}
inline longdeng::Dance lastFlight(float t){
    auto &rail=spiral();
    auto a=leg(rail,23.74,27.61,t*.3);
    float phase=t+9.166667f;
    return longdeng::Dance{rail,17.63f,a,phase,trimBank(rail,a)-.191f+.191f*sin(phase*3.13f)};
}
inline Mat releaseHead(float t){
    auto galley=lastFlight(t);
    return galley.cranium(.093*sinf(t*3.41)-.217*ss(t,.21,1.317),.061-.471*ss(t,.193,1.331),.087*cos(4.71*t));
}
inline v3 comet(float t){
    float release=.8417;
    float launch=min(t,release);
    float age=max(0.f,t-release);
    auto m=releaseHead(launch);
    v3 q=point(m,V(0,-.347-.134*ss(t,.116,.716),.731+.36*ss(t,.117,.66)+.846*sq(ss(t,.571,.971))));
    auto v=norm(dir(m,Z)+Y*1.13)*181.37;
    return q+v*age+V(-14,18.37,-1.47)*sq(age);
}
inline void cinders(Show&s,float t,float age,float r,float gain){
    if(age<.03)return;
    Random rng(10973);
    auto center=comet(t);
    auto launch=releaseHead(.8417);
    auto right=norm(dir(launch,X)),up=norm(dir(launch,Y));
    auto instant=s.t;
    for(int i=0;i<7793;i++){
        float pace=rng.range(.671,1.441);
        float u=frac(rng.f()+t*.67*pace);
        float k=u*min(age,1.217f);
        float dt=t-k;
        float phase=rng.f()*TAU+4.71*t+u*14.73;
        float width=r*powf(rng.f(),.416)*(1.03+u*2.716);
        auto p=comet(dt)+(right*cosf(phase)+up*sinf(phase))*width;
        auto v=comet(dt)-comet(dt-.011*pace);
        float w=r*.021*rng.range(.361,1.771)*fade(u,0,.13,.774,1);
        if(len(s.eye-p)<w*7.11)continue;
        float power=fade(age,0,.217,2.51,3.14)*gain*rng.range(.61,1.337)*fade(u,0,.1,.781,1);
        if(power<.017)continue;
        auto hue=i%4==0?0xffee92:i%2?0xff8321:0xff3907;
        s.mote(p,w,lin(hue)*power*1.73f,1,3,v*(.67f+.217f*pace));
        if((i%7)==0)glow(s,p,6.37*w,hue,power*.217);
    }
}
}
namespace film {
namespace confluence {
inline void whiteSun(Show&s){
    float t=s.local,b=s.beat,u=s.u,q=drift(u);
    float beat=throb(b,{88,89,90,91.33,92,94,95,95.51},.337,.113);
    const auto beast=lastFlight(t);
    auto m=releaseHead(t);
    auto p=comet(t);
    float age=t-.8417f;
    auto flare=ss(t,.157,1.11);
    auto dawn=ss(t,1.436,3.316);
    auto burn=ss(t,2.917,3.47);
    auto spread=ss(t,1.27,2.91);
    float energy=1.113+.311*beat+.317*flare+.731*sq(dawn)+7.36*sq(burn);
    float radius=1.36+1.47*ss(t,.117,.741)+6.31*spread+9.13*sq(dawn);
    auto throat=point(m,V(0,-.241,.917));
    auto c1=point(m,path({V(-4.317,-1.417,-1.647),V(-3.77,-.17,.77),V(-3.471,.621,2.81),
        V(-3.14,.941,4.37),V(-2.417,.317,4.19),V(-2.61,.11,4.31)},ss(t,-.171,1.731)));
    auto c2=p+path({V(-53,-21,43),V(-67,3.7,61),V(-41,31.71,63.4),V(17,35,66),V(34,18,47),V(17,-1.73,33.17),V(1,-1.07,23.37)},ss(t,.47,3.417));
    auto eye=mix(c1,c2,ss(t,.737,1.498));
    auto aim=mix(point(m,V(0,.143,.317)),p,ss(t,-.01,1.064));
    s.look(eye,aim,76.71-21.417*ss(t,1.31,3.39)+8.37*sin(q*PI),-17.61+36.717*ss(q,.03,.547)-63*ss(q,.61,1.073),len(aim-eye)-radius*.737,.121+.173*spread);
    illumination(s,beat,.817);
    du::darkMoon(s,-.17,.19,.113,1.31,.277);
    s.w.fog=Q(.00187,64,.213,61);
    s.w.sun=vec4(norm(V(-.817,.437,-.271)),.019);
    s.w.haze=vec4(mix(V(.021,.041,.07),V(.631,.261,.086),dawn),.00163);
    s.w.key=Q(1.113+4.13*dawn,1.437+1.73*dawn,2.19,.963+.14*dawn+.311*burn);
    s.w.bloom=Q(.241+.157*burn,.076+.191*burn,.341,.093);
    du::cloudBank(s,.00241,219,81,mix(V(.041,.131,.213),V(1.1,.433,.147),dawn),1.173);
    s.shadow(aim,137.11-69.31*sq(dawn),287);
    sunSeed(s,p,radius,t,flare,energy,.117*flare+1.43*ss(t,2.41,3.36),1);
    float cry=.24+.357*fade(t,.07,.637,1.337,1.917)+.071*sin(t*6.71);
    beast.play(s,m,t<1.73?2:1,1.131+.167*beat,cry,0,-.11);
    sparks(s,beast,t+9.1667,.911+.211*beat,11131,true);
    cinders(s,t,age,radius,.611+.391*beat);
    kingdoms(s,t,beat,.837,true);
    du::embers(s,p,V(173,213,221),3477,.087,9.13,3.617,934,energy*.37);
    s.shutter=.374;
    vibration(s,.216+.517*beat);
}
}
}
