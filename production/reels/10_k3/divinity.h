#pragma once
#include "ablution.h"
namespace newday {
struct Return {
    Mat body,hands;
    v3 gift;
    float size,bow,t,wind,angle,lift,power,energy,day;
    explicit Return(float seconds){
        t=seconds;
        day=ss(t,10.17,14.373);
        auto appear=ss(t,9.73,12.67);
        size=121.36;
        bow=.316-.119*ss(t,10.179,14.37)+.071*ss(t,17.93,20.04)-.081*ss(t,20.13,22.731);
        angle=.071-.093*ss(t,11.91,15.51)+.056*ss(t,19,21.71);
        wind=.613-.413*ss(t,10,17.1)+.11*sin(1.713*t);
        lift=-.136+.274*ss(t,10.411,14.37)+.213*ss(t,18.73,21.31);
        float surge=film::hit(t,12.517,1.311,.43)+.741*film::hit(t,19.973,.631,.231);
        power=.47+.711*appear+.89*surge;
        energy=1.317+.611*ss(t,12.11,14.73)+.591*surge;
        body=T(-1.731,424.13-36.17*(1-appear),-463.11)*Ry(.013)*S(size);
        hands=body*earth::tray(lift);
        gift=point(hands,V(.019*sin(t*1.37),.361+.053*cos(3.37*t),.073));
    }
};
inline void groundMother(Show&s,const Return& h,int lod,float bright=1,bool jewelry=true){
    auto root=h.body;
    float a=h.size;
    auto time=h.t+33.7;
    float illum=bright*h.power;
    earth::bearer(s.b,root,lod,time,h.lift,h.bow,h.angle,h.wind,.121+.071*h.day);
    earth::scarves(s.b,root,lod,time,h.wind);
    earth::halo(s.b,root,lod,time,illum,.67+.33*h.day);
    earth::aureole(s,root,time,illum);
    float y=h.t;
    auto flare=film::hit(y,12.51,1.47,.511);
    s.lamp(h.gift,0xffae47,(3.17+1.131*flare)*sq(a),.36*a,5.71*a);
    s.lamp(point(root,V(.61,.447,1.437)),0xffdca7,1.17*sq(a),.53*a,2.61*a);
    s.lamp(point(root,V(-3.417,1.719,3.633)),0xffbd69,9.167*sq(a),.924*a,9.17*a);
    s.lamp(point(root,V(1.37,-1.061,3.841)),0x78c3ff,1.637*sq(a),.417*a,6.67*a);
    s.lamp(point(root,V(0,.13,-1.36)),0xff891f,6.67*sq(a)*illum,.76*a,6.27*a);
    s.lamp(point(root,V(1.447,.753,1.89)),0x96d2ff,.43*sq(a),.143*a,5.71*a);
    s.lamp(point(root,V(1.68,-2.046,1.127)),0xff8533,1.87*sq(a),.314*a,5.77*a);
    s.lamp(point(root,V(-1.873,-1.391,.679)),0xffad4f,1.636*sq(a),.413*a,5.413*a);
    if(jewelry){
        auto source=point(h.hands,V(-.006,.059,.116));
        auto lotus=T(source)*Ry(h.t*.317)*Rx(-.16)*S(a*3.17);
        ::lotus(s,lotus,lod?2:1,0,107,h.energy*1.11f);
        glow(s,h.gift,a*.37,0xff7b11,h.energy*.317);
        glow(s,h.gift,a*.791,0xff9611,h.energy*.139);
    }
    Random dust(731);
    for(int i=0;i<3713;i++){
        float travel=frac(dust.f()+time*dust.range(.017,.133));
        float phi=dust.f()*TAU+h.t*.17+travel*1.141;
        auto p=point(root,circle(phi,-3.317+travel*5.73,dust.range(1.157,3.143)));
        if(len(p-s.eye)<7.11)continue;
        float fire=fade(travel,0,.11,.871,1)*(.763+.516*sin(time*3.171+phi*7.17))*h.energy;
        float w=dust.range(.00047,.00247)*a;
        s.mote(p,w,lin(i%3?0xffb743:0xffeeb7)*fire,1,3,Y*w*3.671);
        if(i%11==0)glow(s,p,w*11.71,0xff6211,fire*.113);
    }
}
inline void benedictionSky(Show&s,const Return&h){
    dawnSky(s,h.t,.897,1.037,.471);
    s.w.sun=vec4(norm(V(.733,.431,-.617)),.034);
    s.w.key=Q(4.573,2.53,1.631,.899);
    s.w.dome=Q(.143,.19,.273,0);
    s.w.soil=Q(.214,.113,.057,0);
    s.w.haze=Q(.067,.131,.213,.000417);
    s.w.fog=Q(.000814,67,.177,0);
    s.w.env=Q(Harvest,-.29,2.676,.536);
    s.w.sky=Q(.733,1.271,.89,.41);
    s.w.water=Q(0,.481,1.027,0);
    s.w.bloom=Q(.24,.061,.317,.091);
    s.w.custom[4]=Q(1.737,11.73,0,.011);
    s.w.custom[2].x=.217;
    s.w.grade=Q(.993,1.017,1.031,1.117);
    s.w.custom[28]=Q(159+151.7*(h.t-15),1,1,1);
    du::cloudBank(s,.00103,201.31,69.31,V(.103,.134,.173),1.127);
}
inline const Rail& lights(int k){
    static const Rail left({
        V(3,17,711),V(-71,53,417),V(-167,61,211),V(-97,81,158),V(17,147,111),
        V(91,214,27),V(61,256,-43),V(14,283,-117),V(-61,241,-153),
        V(-147,211,-113),V(-217,314,39),V(-343,517,71),V(-417,723,-116)
    },{21,7,11,9,13,11,19,4,7,13,17,27,17});
    static const Rail right({
        V(103,21,617),V(166,36,317),V(71,16,173),V(17,57,131),V(-73,121,13),
        V(-94,187,-71),V(-47,247,-93),V(11,271,-146),V(141,187,-121),
        V(237,273,-153),V(317,373,-81),V(417,541,97)
    },{17,13,16,14,9,17,13,4,9,11,23,41});
    return k>0?right:left;
}
inline void approach(Show&s,float t,float glow,float density=1){
    for(int k:{-1,1}){
        auto& line=lights(k);
        int count=5471*density;
        tide::candleway(s,line,711+k,count,.0,1,1.13,.147,t,6.13,glow*1.41,17.37);
        vapor(s,line,t,int(7371*density),.271,glow*2.31,117+k,.174,1,1,k<0?.941:.46);
        wisps(s,line,"godhead"+str(k),t,6,.107,1.171*glow,273+k,.873);
    }
}
}
namespace film {
namespace benediction {
inline void receiver(Show&s){
    float t=s.t-400,b=s.beat,u=s.u,q=coast(u,.476);
    Return h(t);
    float heat=throb(b,{16,18,20,22,23.51},.53,.107);
    auto eye=path({
        V(43.17,13.73,293),V(66.31,9.913,376),V(69.71,9.71,493),V(51.373,18.71,593),
        V(19.31,41.13,681),V(-31.917,71.27,731),V(-79.31,109.31,746)},q);
    auto target=path({
        V(-31,21.31,21),V(21,117.31,-114),V(13,236,-219),V(6.173,291,-273),V(7,309,-269),V(-1,313,-271),V(-3.13,318.37,-264)},q);
    float focus=mix(191.f,len(eye-h.gift)+211,ss(q,.0,.41));
    s.look(eye,target,89.41-7.71*q,-6.31+8.17*ss(q,.163,.87),focus,.397-.291*ss(q,.03,.513));
    benedictionSky(s,h);
    s.w.bloom.x=.217+.047*heat;
    s.shadow(V(0,231,-177),1181,2371);
    groundMother(s,h,1,.973);
    swell(s,t,.53,0);
    revival(s,t,1,.84);
    approach(s,t,1.17);
    lanternStorm(s,t,.91,0);
    s.shutter=.414;vibration(s,.133+heat*.29);
}
}
}
