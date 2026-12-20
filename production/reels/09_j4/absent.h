#pragma once
#include "parallel.h"
#include "nostalgia.h"
namespace crossing {
// This set only contributes to the train glazing. Directions are mapped from
// the car pane into a second, co-moving camera during each shutter sample.
inline void lookingBack(Show&s,float u,float strength){
    using namespace remembrance;
    auto head=point(grandmother(),V(0,1.517,.121));
    float turn=ss(u,.213,.86)*1.15;
    float nod=ss(u,.81,.191);
    float lift=.93-.084*nod;
    v3 eye=head+path({V(1.43,.17,2.843),V(.66,.134,2.47),V(.284,.104,2.114),V(-.226,.131,1.931),V(-.743,.19,2.24),V(-1.86,.29,3.16)},u);
    // Tie the virtual camera to the main camera. Keep the bridge beyond
    // the threshold at full scale to preserve parallax as the train passes.
    omen::auxiliary(s,eye,-Z,.929,1.104);
    s.w.custom[20].w=strength;
    omen::otherSky(s,V(.127,.127,-1),.173,.79);
    auto count=s.b.items.size();
    keeper(s,lift,.217+.21*turn,turn,nod,2,true);
    s.lamp(head+V(-.317,.313,.213),0xff9643,.269,.127,1.63);
    s.lamp(head+V(.31,.269,-.177),0x86e2ff,.163,.107,1.67);
    s.lamp(head+V(-.141,.017,-.339),0xffb159,.086,.127,1.36);
    s.b.add(du::pagoda(5,1),T(13,-6,-31)*Ry(.616),2.063);
    s.b.add(du::hall(1,3,true),T(-12,-11,-27)*Ry(.03)*S(1.61),1.641);
    s.b.add(du::cloudTemples(1),T(-14,36,-6)*Ry(.147)*S(.413),1.391);
    du::lightBridge(s.b,V(-19,6,-17),V(17,7,-19),6.711,41,.617,0,8);
    s.b.box(V(0,-16,-28),V(90,13,46),du::brickwork);
    s.b.box(V(0,-.36,1.36),V(14,.71,4.3),du::bluestone);
    du::rails(s.b,T(0,.013,.14)*S(.71),16,1,true);
    for(int k:{-1,1}){
        s.b.add(du::pagoda(4,0),T(k*36,-1,-97)*Ry(.311)*S(2.34),1.57);

    }
    Random rng(866);
    for(int j=0;j<291;j++){
        float height=frac(rng.f()+s.local*rng.range(.014,.061));
        auto p=V(rng.range(-19,19),height*41-9,rng.range(-33,-1));
        float w=rng.range(.026,.163);
        s.b.put(pin,T(p)*Ry(j)*Rz(.31*sin(j+s.local))*S(w*.57,w*1.3,w*.57),fire(j%3?0xff752f:0xffcc76,rng.range(3.61,8.17)));
    }
    omen::channel(s,count,4);
}
}
namespace film {
namespace confluence {
inline void reflected(Show&s){
    float u=s.u,q=drift(u),t=s.t-360,b=s.beat;
    float train=express(t),blink=throb(b,{14.5,16,18.09,19.71},.14,.081);
    float sign=fade(q,.019,.269,.843,.98);
    auto pane=V(train-10.14-.49+.36,39.86,4.312);
    auto eye=pane+path({V(1.731,-.23,1.27),V(.557,-.137,1.311),V(.14,.057,1.17),
        V(.073,.067,.961),V(-.073,.067,.914),V(-.216,.126,1.19),V(-.554,.244,1.57),V(-1.763,.177,1.763)},q);
    auto target=pane+path({V(-.171,-.117,0),V(.014,-.086,0),V(.023,-.026,0),V(-.013,-.014,0),V(-.021,.003,0),V(-.17,.13,0)},q);
    s.look(eye,target,77.17-24.31*sign,-7.241+12.41*q,len(target-eye),.00131);
    lighting(s,blink,.97,false);
    s.w.custom[4].y=.164;
    s.w.fog=Q(.00316,7.13,.437,39);
    s.w.sun=vec4(norm(V(-.41,.397,-.37)),.031);
    s.w.key=Q(.616,1.16,1.531,.916);
    s.w.bloom=Q(.319,.081,.349,.127);
    s.shadow(pane,5.71,27);
    lookingBack(s,q,.031+.969*sign);
    match(s,t,blink*.23,1);
    for(int k:{-1,1}){
        float j=.94f*cos(3.14f*t+k);
        glow(s,pane+V(k*(.981+.21*sin(t*8.1)),.661+j*.117,.116),.471,0x72cfff,.36);
    }
    rainIn(s,2371,-1.61,.23,.47,4.167);
    vibration(s,.271+.24*blink,1.416);
    s.shutter=.317;
    s.near=.016;
}
}
}
