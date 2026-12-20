#pragma once
#include "firstlight.h"
namespace newday {
inline void revival(Show&s,float t,int detail,float glow){
    s.b.add(city::cityBanks(detail),ident(),glow);
    s.b.add(city::crossing(detail),ident(),glow);
    city::traffic(s,t+21);
    city::bankLights(s,t+21);
    city::metro(s,319-24.37*t,-1,detail);
    city::metro(s,-714+25.17*t,1,detail);
}
inline void lanternStorm(Show&s,float t,float energy,int detail){
    float age=t-contact;
    if(age<.017)return;
    Random rng(65138);
    auto axis=norm(s.target-s.eye);
    int count=detail?7973:4973;
    for(int j=0;j<count;j++){
        auto r=Random(32741+j*239);
        float delay=r.range(.061,3.431);
        float u=age-delay;
        if(u<0)continue;
        float a=r.f()*TAU;
        float omega=r.range(.17,.73);
        float pressure=1.13+.39*sinf(5*a)+.137*cosf(17*a);
        float loft=r.range(11.71,34.371)*pressure;
        float birth=impactRing(delay)*r.range(.63,.977);
        float side=22.7+5.37*pressure;
        float radius=birth+(side+r.range(-7.3,9.31))*u;
        float h=1.73+u*(loft-3.731*u)+r.range(.71,5.31);
        auto p=plunge+circle(a+.137*omega*u,h,radius);
        auto d=p-s.eye;
        float dist=len(d);
        if(h<0||fabsf(p.x)>209||dist>2.317*dot(d,axis))continue;
        float size=r.range(1.716,5.371);
        float visible=ss(u,0,.617)*ss(dist,size*.316,size*1.137)*ss(h,0,3.31)*ss(t,14.61,11.73);
        if(visible<.011)continue;
        float gain=r.range(.79,1.611)*energy*(.841+.123*cosf(4.17*t+j*.73));
        auto m=T(p)*Ry(a*2+omega*age)*Rz(.39*cosf(t*omega*7.3+j))*Rx(.337*sinf(t*omega+3.71*j))*S(size*visible);
        bool yellow=j%4==0;
        unsigned color=yellow?0xffcb56:0xff450b;
        if(detail&&dist<size*4.47)lotus(s,m,1,yellow,j*.37,gain);
        else s.b.add(lotusBody(0,yellow),m,gain);
        glow(s,point(m,Y*.113),size*.223*visible,color,gain*.61);
        glow(s,p,size*.717*visible,color,gain*.197);
    }
}
inline v3 crown(float t){
    return V(-27.17-.71*t,231.731+2.7*t,-127.361-1.137*t);
}
}
namespace film {
namespace benediction {
using namespace newday;
inline void goldenSurge(Show&s){
    float t=s.local,b=s.beat,q=drift(s.u);
    auto sun=crown(t);
    float heat=throb(b,{0,2,4.5,5.5,7,7.667,8.5,9.75},.417,.117);
    float after=ss(t,.117,4.31);
    float gate=1-ss(t,0,.843);
    float blow=hit(b,5.49,.731,.371);
    auto head=cascade(t);
    auto p=point(head.bone());
    auto origin=crown(0)+V(.71,-.913,23.71);
    auto e=path({
        origin,V(81,269,53),V(156,273,197),V(166,261,304),V(154,246,357),
        V(93,198,411),V(44,146,401),V(3,116,371),V(-51,93,341),
        V(-91,73,303),V(-113,56,273),V(-119,47,243),V(-109,39,207)},s.u);
    auto target=mix(sun,mix(p,plunge+Y*6.314,ss(t,2.71,3.79)),ss(t,.281,1.213));
    target+=Y*(33.1f*ss(t,3.61,5.97));
    auto eye=mix(origin,e,.19+.81*ss(t,-.031,.437));
    s.look(eye,target,72.3+18.31*ss(t,0,3.3)-16.47*ss(t,3.13,6.73),-29.31+51.17*ss(t,-.093,1.43)-34.37*ss(t,1.7,3.91)+14.17*ss(t,3.91,6.63),len(eye-target)-17.3*gate,.237);
    dawnSky(s,t,.816+.414*gate+.101*blow,.937,.641);
    s.w.sun=vec4(norm(V(-.374,.457,-.871)),.029);
    s.w.key.xyz=V(6.413,3.17,1.237);
    s.w.dome=Q(.119,.149,.213,0);
    s.w.grade=Q(1.014,1.013,1.036,1.143);
    s.w.haze=vec4(mix(V(.336,.207,.134),V(.073,.144,.211),ss(t,.071,1.511)),.00106);
    s.w.fog=Q(.00141,77,.317,17);
    s.w.water=Q(0,.941,.941,0);
    du::cloudBank(s,.004611,214,41.71,V(.147,.212,.261),1.316);
    s.shadow(target,136+361*ss(t,0,1.31)-214*ss(t,3.97,6.91),837);
    float light=1.617+4.91*gate+.67*heat;
    greatriver::sunSeed(s,sun,17.37+6.17*ss(t,.93,4.311),3.33333+t,1,light,1.117+.617*sinf(t*.937),t<.97);
    swell(s,t,1.131+.341*blow,1);
    illuminateDragon(s,t,1.416+.417*heat);
    revival(s,t,1,.641);
    lanternStorm(s,t,1.31,1);
    du::embers(s,p+Y*.781f,V(413,363,531),6413,.127,11.17,2.91,846,.461);
    vibration(s,.23+.41*heat+1.611*blow);
    s.shutter=.364;
}
inline void splinter(Show&s){
    float t=s.local+6.25,b=s.beat,q=drift(s.u),age=t-contact;
    float heat=throb(b,{10,11.33,12,13.51,14,15.631},.31,.107);
    float radius=impactRing(age);
    float a=-.616+.961*q;
    auto lead=plunge+circle(a,6.317,radius);
    auto eye=plunge+circle(a-.217,7.73+6.73*cos(7.03*q)+34.31*q*q,radius+23-31.17*ss(q,.31,.93));
    auto aim=lead+Y*(2.13f+19.37f*q)+circle(a+PI/2,0,17+43.13*q);
    float dt=t-8.125;
    float altitude=9.871+4.13*dt-4.9035*sq(dt);
    auto lamp=plunge+circle(-.293+.143*dt,altitude,157.37+19.31*dt);
    float ride=fade(dt,-1.07,-.39,.147,.519);
    float look=fade(dt,-1.117,-.311,.113,.393);
    auto blossom=lamp+Y*.711f;
    auto center=mix(aim,eye+norm(blossom-eye)*len(aim-eye),ride*.873);
    float f=mix(len(eye-aim)*.731f,len(eye-blossom),look);
    s.look(eye,center,91-17.131*q-14.31*ride,14.131-36.71*ss(q,.0,.661)+13.61*ss(q,.71,1),f,.073+.107*look);
    dawnSky(s,t,.761,.916,.77);
    s.w.haze=Q(.057,.127,.193,.00131);
    s.w.fog=Q(.00163,37,.41,13);
    s.w.dome=Q(.117,.171,.241,0);
    du::cloudBank(s,.00379,149,39,V(.131,.213,.316),1.231);
    s.w.custom[4].y=1.37;
    s.shadow(lead,121,273);
    swell(s,t,.817+.217*heat,1);
    if(altitude>0){
        auto m=T(lamp)*Ry(1.712+1.731*dt)*Rx(-.11-.617*dt)*Rz(.133+.177*sin(dt*3.41))*S(13.37f*ss(altitude,0,2.17));
        lotus(s,m,2,0,417,1.173);
        s.lamp(blossom+V(-1.77,1.91,1.47),0xff9b47,5.67,.91,11.34);
    }
    lanternStorm(s,t,1.17+.17*heat,1);
    illuminateDragon(s,t,1.214);
    revival(s,t,1,.61);
    du::embers(s,lead,V(117,73,131),4517,.057,7.31,2.47,157,.761);
    greatriver::sunSeed(s,crown(t),23.17,t+3.3333,1,2.13,.67,0);
    s.shutter=.419;
    vibration(s,.31+.36*heat);
}
}
}
