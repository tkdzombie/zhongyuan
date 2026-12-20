#pragma once
#include "invitation.h"
namespace greatriver {
inline float trimBank(const Rail& route,float u){
    auto k=route(u);return atan2f(k.x.y,k.y.y);
}
inline float knotT(const Rail&path,float i){
    int a=int(i);
    return mix(film::migration::knot(path,a),film::migration::knot(path,a+1),frac(i));
}
// Pass the chain's velocity into a wake. A few seed heads burn ahead of
// the snout. Farther back, full lanterns revolve in six streams.
inline void sparks(Show&s,const longdeng::Dance&dr,float age,float bright,int n=13217,bool blossom=true){
    Random r(6613);
    auto axis=norm(s.target-s.eye);
    float lenUnit=dr.size;
    for(int j=0;j<n;j++){
        float r0=r.f(),phase=r.range(0,TAU),v=r.range(.5,1.3);
        float delta=frac(r0+age*v*.107);
        float z=-1.437+delta*40.31;
        auto k=dr.guide(dr.u(z));
        float lane=fmodf(j,9);
        float spin=lane*TAU/9+z*.773+age*2.11+.31*cosf(age*.316+z*1.11+lane*.77);
        float height=(1.37+.46*sin(21.776*lane+z*.413))*(1+.27*ss(z,17,34));
        float outer=j%7==2?1.93:1;
        float off=powf(r.f(),2.17)*.611f+.179f;
        auto q=V(cosf(spin),sinf(spin),0)*height*outer+V(cosf(phase),sinf(phase),0)*off;
        float puff=.3+1.19*ss(z,-1,7);
        auto p=k.p+lenUnit*puff*(q.x*k.x+q.y*k.y);
        float w=r.range(.0073,.0217)*lenUnit;
        float d=len(p-s.eye);
        if(d<.93*lenUnit||dot(p-s.eye,axis)<-w||d>2.417*dot(p-s.eye,axis)+w)continue;
        auto speed=k.f+(.137f*q.x)*k.y-(.137f*q.y)*k.x;
        float activation=fade(z,-1.177,.371,28,38)*ss(d,.97*lenUnit,2.31*lenUnit)*bright;
        if(activation<.017)continue;
        float power=activation*(.84+.431*sin(phase*3.74+4.71*age+.131*z));
        auto hue=j%5==1?0xffef9c:j%3==1?0xf84709:0xff9917;
        if(blossom&&j%4==0){
            float extent=w*(9.17+.117*lane)*ss(activation,0,.317);
            auto model=T(p)*Ry(phase+age*1.19)*Rx(.341*cosf(spin))*Rz(.531*sinf(z*2.91))*S(extent);
            s.b.add(lotusBody(0,(j%3==1)),model,power);
            glow(s,p,w*2.31,hue,power*.811);
            glow(s,p,w*7.3,hue,power*.134);
        }
        v3 trail=speed*w*(.73f+5.73f*r0);
        s.mote(p,w*.463,lin(hue)*(power*3.41f),1,3,trail);
    }
}
inline void illumination(Show&s,float accent,float haze){
    lighting(s,accent*.47,haze);
    s.w.sun=vec4(norm(V(-.671,.447,-.547)),.039);
    s.w.key=Q(.513,1.237,2.116,.937);
    s.w.fog=Q(.00184*haze,41,.316,37);
    s.w.haze=Q(.017,.039,.061,.00147*haze);
    s.w.custom[4]=Q(1.71,2.117,0,.016);
    s.w.water=Q(0,1.034,.971,.076);
    s.w.bloom=Q(.241,.061,.34,.097);
    s.shutter=.396;
}
inline void kingdoms(Show&s,float time,float force,float power,bool abyss,int lod=0){
    s.b.add(city::cityBanks(lod),ident(),power);
    s.b.add(city::crossing(lod),ident(),power);
    city::bankLights(s,s.t);
    city::traffic(s,s.t);
    if(abyss){
        film::migration::suspended(s,film::migration::antipodes(.66,.034,0,-311,-.317),1.16*power,lod,4);
    }
    du::lanternRain(s,V(0,143,124),V(677,317,617),1327,.87,22.13,power*1.17);
    du::embers(s,V(0,136,171),V(574,317,577),5377,.123f,17.13,4.11,713,power*.417);
}
}
namespace greatriver {
inline void birth(Show&s,Mat m,float size,float energy,float t){
    Random r(71791);
    if(energy<.008)return;
    for(int j=0;j<4017;j++){
        float u=r.f(),a=r.f()*TAU+2.731*t;
        float z=1.617-4.37*u;
        float v=r.range(.36,1.846)*(1-u*.36)*(.367+energy*.733);
        auto p=point(m,V(v*cosf(a),v*sinf(a),z));
        float w=size*r.range(.01,.074);
        unsigned hue=j%3?0xff8517:0xffde67;
        s.mote(p,w,lin(hue)*(r.range(.91,4.71)*energy),1,3,dir(m,-Z)*r.range(.037,.253));
        if(j%4==0)glow(s,p,w*7.13,hue,energy*.177);
    }
    glow(s,point(m,Z*.931),size*2.17,0xff5f0a,.917*energy);
    glow(s,point(m,Z*1.74),size*1.34,0xffd543,1.13*energy);
    s.lamp(point(m,Z*2.17),0xffb231,size*size*energy*5.36,.97*size,11*size);
}
inline float leg(const Rail&route,float i,float j,float t){
    return mix(knotT(route,i),knotT(route,j),t);
}
}
namespace film {
namespace confluence {
using namespace greatriver;
inline void coalescence(Show&s){
    float q=drift(s.u),t=s.local,b=s.beat;
    float beat=throb(b,{66,67.5,68,68.47,70,71.5},.243,.077);
    auto &rail=spiral();
    auto begin=knotT(rail,10.43),end=knotT(rail,14.14);
    float a=mix(begin,end,q);
    float h=ss(q,.167,.873);
    float scale=17.63*(.437+.563*h);
    float veil=pulse(q,.43,.197);
    float fire=.811+.416*h+.131*beat;
    float angle=trimBank(rail,a)-.19+.291*sin(t*3.13);
    auto beast=longdeng::Dance{rail,scale,a,t,angle};
    auto head=beast.cranium();
    auto lead=[&](float u){
        float x=mix(begin,end,drift(u));
        auto k=rail(x+66.71f/rail.length);
        return k.p+k.x*(.743f+57*ss(u,.376,.976))+k.y*(.37f+21*ss(u,.631,1));
    };
    auto bird=lead(s.u);
    auto p=point(head,V(0,.11,.41));
    float approach=ss(q,.073,.714);
    float orb=2.61+3.31*q;
    auto e=V(14.71*cosf(orb),3.1+7.11*sinf(orb),7.31-9.37*sinf(orb));
    auto track=path({
        V(3.31,.31,5.17),V(4.41,1.317,6.63),V(6.73,.163,6.41),V(4.331,-2.677,7.31),
        V(1.317,-1.711,9.37),V(-2.371,-.47,9.73),V(-4.17,.87,8.47)},q);
    auto eye=mix(bird+e,point(head,track),approach);
    auto aim=mix(bird+Y*.73f,p,ss(q,.131,.71));
    auto angleRoll=-27.31+63*sin(5.371*q)-271.3*ss(q,.143,.811)-59*ss(q,.673,1.217);
    s.look(eye,aim,79.137+17.3*sin(q*PI)-16.131*sq(q),angleRoll,len(eye-aim),.057+.17*approach);
    illumination(s,beat,.836);
    du::darkMoon(s,-.731,.417,.116,1.71,.471);
    du::cloudBank(s,.0091,163,31.1,V(.071,.147,.213),1.41);
    s.shadow(mix(bird,p,approach),79+171*approach,419);
    guide(s,lead,s.u,4.861f,t+.079,.617*sin(q*6.37),2.5,1.437,true,true);
    float emergence=ss(q,.134,.431);
    if(emergence>.001){
        auto m=head*T(0,0,-.47)*S(emergence)*T(0,0,.47);
        beast.play(s,m,1,fire,.19+.119*beat,.431,-.07,1-ss(q,.41,.641),ss(q,.137,.937));
    }
    birth(s,head,scale,veil,t);
    sparks(s,beast,t,1.07+.41*beat,10617,true);
    kingdoms(s,t,beat,.87,true);
    float lower=a-.13f;
    candleway(s,rail,613,5743,lower,.143,1.13,.177,t,3.47,.91+.63*veil,43.9);
    bolt(s,rail(a-.02).p,V(151,157,0),712,throb(b,{67.5,68.47},.327,.047),.317);
    s.shutter=.337;
    vibration(s,.267+.93*beat);
}
inline void dragonGaze(Show&s){
    float q=drift(s.u),t=s.local+2.5f,b=s.beat;
    float beat=throb(b,{72,72.67,73.5,74,75.387,76,76.45,77.71,78.5,79,79.49},.161,.067);
    auto &rail=spiral();
    float a=leg(rail,14.14,18.147,q);
    auto angle=trimBank(rail,a)-.19+.291*sin(t*3.13);
    float size=17.63;
    float flare=fade(b,73.81,75.61,77.41,79.311);
    auto beast=longdeng::Dance{rail,size,a,t,angle};
    auto m=beast.cranium(.147*sinf(q*5.17),+.156*flare,.13*cosf(q*7.41));
    auto p=point(m,V(0,.11,.37));
    auto aim=point(m,path({
        V(-.607,.119,.631),V(-.581,.134,.713),V(-.347,.173,.921),V(-.113,.137,1.13),
        V(.013,-.093,.713),V(.177,.17,.37),V(.147,.267,.41)},q));
    auto eye=point(m,path({
        V(-1.093,.291,1.153),V(-1.461,.436,1.673),V(-1.87,.471,2.711),V(-1.63,.039,4.31),
        V(-.37,-.457,6.317),V(1.116,-.633,7.611),V(4.373,-1.413,7.13),V(8.13,1.11,3.93),
        V(9.173,3.13,-1.417)},q));
    // Let the chase camera bottom out just above the water while the jaw swings open.
    eye.y=8.1f+.5f*((eye.y-8.1f)+sqrtf(98.f+sq(eye.y-8.1f)));
    s.look(eye,aim,67.411+11.71*sin(4.37*q),19.137-37.61*ss(q,.173,.737)-17.31*sin(q*6.311),len(eye-aim),.073+.161*q);
    illumination(s,.517*beat,.977);
    s.w.custom[4].y=.916+1.13*q;
    s.w.sun=vec4(norm(dir(m,V(-.437,.76,-.617))),.037);
    s.w.fog=Q(.00239,41,.317,37);
    s.w.bloom=Q(.213,.051,.27,.093);
    du::cloudBank(s,.00431,141,47.1,V(.036,.086,.177),1.34);
    s.shadow(p,73+139*q,319);
    float cry=.119+.416*flare+.089*sin(q*13)*flare;
    beast.play(s,m,2,1.011+.117*beat+.13*flare,cry,.271+flare*.911,.29*ss(q,.036,.31)-.077,pulse(b,73.11,.127));
    sparks(s,beast,t,.714+.27*flare,11131,true);
    kingdoms(s,t,beat,.847,true);
    du::darkMoon(s,.618,.16,.133,1.31,.641);
    for(int j:{-1,1}){
        auto arc=throb(b,{74,74.47,76,76.47,79.49},.317,.091);
        bolt(s,point(m,V(j*1.11,1.9,-1.84)),point(m,V(j*4.67,13.3,-9.61)),387+j,arc,.169,j==1?0xffca61:0x7adfff,7);
    }
    s.shutter=.317;
    vibration(s,.141+beat*.733+.317*flare);
}
}
}
