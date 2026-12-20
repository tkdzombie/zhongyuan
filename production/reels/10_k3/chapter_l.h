#pragma once
#include "colophon.h"
namespace riverprint {
inline void echo(Show&s){
    float t=s.local,u=s.u,q=film::drift(u);
    night(s,t+7.5);
    s.w.water=Q(0,.159,.331,0);
    s.w.ocean=Q(1.277,.813,.139,1.043);
    s.w.custom[6].x=.057;
    s.w.bloom=Q(.191,.044,.213,.071);
    s.w.key=Q(.463,.821,1.131,.976);
    s.w.dome=Q(.067,.147,.231,0);
    s.w.soil=Q(.073,.023,.009,0);
    s.w.grade=Q(.993,1.007,1.041,1.107);
    s.w.fog=Q(.071,1.1,.317,0);
    s.w.haze=Q(.017,.066,.083,.117);
    s.w.custom[4]=Q(1.717,.079,0,.007);
    auto m=bob(V(.027*t,0,-.074*t),s.t,s.w,.617+.073*t,1.117);
    auto a=omen::anchor(s,m);
    auto p=point(m);
    auto tip=point(a,petalCoord(0,.5,1));
    auto flame=point(m,V(0,.119,0));
    constexpr float touch=20.f/24;
    float loose=ss(t,.0,.414);
    auto drop=mix(point(a,petalCoord(0,.507,.917+.083*loose))+Y*.0046f,tip+V(.0027,-.004,.003),loose);
    auto wave=tip+V(.026,.0,.017);
    wave.x+=.013*max(.0f,t-touch);
    wave.z+=.074*max(.0f,t-touch);
    wave.y=swell(wave,s.t,s.w);
    float jump=max(.0f,(t-.433f)/(touch-.433f));
    drop.x=mix(drop.x,wave.x,jump);
    drop.y=mix(drop.y,wave.y,jump*jump);
    drop.z=mix(drop.z,wave.z,jump);
    auto eye=p+path({V(.017,.237,.771),V(-.016,.244,.803),V(-.056,.257,.831),
        V(-.103,.291,.871),V(-.173,.389,1.01),V(-.258,.537,1.217),V(-.343,.61,1.381)},q);
    auto aim=p+V(.041-.039*q,.057-.024*q,.031);
    auto focus=mix(flame,mix(drop,wave,ss(t,.63,touch)),fade(t,.07,.39,.891,1.27)*.713);
    s.look(eye,aim,42.11+3.17*q,-.97+1.4*q,len(eye-focus),.00171+.0011*q);
    s.near=.007;
    s.shadow(p,1.431,3.17);
    quay::original(s,m,.881,2,false);
    if(t<touch+.037){
        float h=1.117+.294*pulse(t,.361,.083);
        s.b.put(sph,T(drop)*Ry(t*2.031)*S(.00471,.00471*h,.00471),Surface(0xd3e5eb,.071,.034).shape(TearLens,Q(.971,.1,.151,0)));
    }
    if(t>=touch){
        omen::beadCrown(s,wave,.0131,(t-touch)*2.173);
        s.w.custom[3]=Q(wave.x,wave.z,(t-touch)*.837,.971);
    }
    s.lamp(wave+V(.071,.153,.066),0x83dbff,.00931,.051,.473);
    s.lamp(flame+V(-.131,.139,-.131),0xff6017,.0197,.093,.616);
    Random r(613);
    for(int i=0;i<119;i++){
        float age=frac(r.f()+t*r.range(.247,.51));
        auto d=r.ball();
        auto a=flame+V(-.213*age,.31*age,.0)+d*(.173*age);
        s.mote(a,r.range(.00047,.00131),lin(0xff9c37)*(fade(age,.091,.243,.51,.97)*r.range(.113,1.317)));
    }
    s.master=ss(t,2.241,1.284);
    s.shutter=.614;
}
}
namespace film {
namespace dawn {
void sequence(Show&s,int j){
    switch(j){
        case 0:returnTrain(s);break;
        case 1:returning(s);break;
        case 2:landing(s);break;
        case 3:paired(s);break;
        case 4:brooch(s);break;
        case 5:unoccupied(s);break;
        case 6:riverprint::titles(s);break;
        case 7:riverprint::echo(s);break;
    }
}
}
}
