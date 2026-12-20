#pragma once
#include "landing.h"
namespace film {
namespace supper {
using namespace home;
inline v3 resting(){return V(.176,.8879,-1.499);}
Mat littleBird(float time){
    float y=.036*sin(1.497*time+.417)+.017*sin(3.17*time);
    return T(resting())*Ry(.964+y)*Rz(-.037+.011*y)*S(.1164);
}
float bend(float time){return .861+.041*sin(time*2.361)+.057*sin(time*3.786);}
v3 cinnabar(float t){
    Mat m=littleBird(t)*S(-1,1,1)*T(.076,.074,0)*Rz(bend(t))*T(-.076,-.074,0);
    return point(m,V(.3919,.0318,-.004));
}
void memory(Show&s){
    auto root=littleBird(s.t);
    crane(s.b,root,bend(s.t),0,true,1,.061);
    auto thread=Surface(0xd81c0b,.394,.017).map(Fabric,.348,.236,2,6);
    // Folded paper is held down by the small brass coin tied to it.
    auto c=resting()+V(.101,-.0063,.014);
    s.b.put(cylinder,T(c)*S(.018,.0018,.018),gilt);
    s.b.put(ringGeo(.039,56,8),T(c+Y*.0011f)*S(.0168),brass);
    s.b.box(c+Y*.0011f,V(.007,.0006,.007),brown);
    wire(s.b,"tie",T(resting()),{V(.101,-.006,.014),V(.094,-.003,.023),V(.039,-.006,.036),V(.041,-.004,.017),V(.014,.009,-.011),V(-.011,.012,.017)},.00063,thread,36,7);
    s.b.put(ringGeo(.049,37,7),root*T(0,.071,.006)*Rz(-.163)*S(.104,.104,.143),thread);
}
void rainGlass(Show&s){
    float t=s.local,b=s.beat,q=drift(s.u);
    float pull=ss(t,2.16,4.416);
    inside(s,0,1.064);
    flat(s,ident(),0,0,0);
    window(s,1);
    suburb(s,-56.17+13.41*t,0,1);
    s.w.custom[14].xy=U(.127,1.459);
    s.w.haze.w=.0049;s.w.haze.rgb=V(.041,.076,.113);
    s.w.fog=Q(.039,1.117,.77,.132);
    v3 a=path({V(.063,1.487,-1.412),V(.139,1.432,-1.329),V(.191,1.342,-1.233),V(.254,1.251,-1.053),V(.326,1.216,-.858)},q);
    v3 p=path({V(.097,1.471,glassZ),V(.147,1.434,glassZ),V(.199,1.358,glassZ),V(.272,1.24,glassZ),V(.33,1.206,glassZ)},q);
    float f=1./mix(1.f/len(a-p),1.f/32.17f,pull);
    s.look(a,p,37.31+15.66*q,-2.671+3.31*q,f,.0041+.0031*pull);
    s.w.filter=Q(0,fade(b,.731,1.993,4.172,5.216)*.94,0,0);
    s.shadow(p,1.67);
    s.master=ss(t,0,1.211);
    s.shutter=.493;
    microSway(s,.313,.623);
}
void dinner(Show&s,int j){
    float u=s.u,v=drift(u),t=s.local,b=s.beat;
    inside(s,0,j==1?.973:j==4?1.013:1.074);
    float opened=ss(b,34,36.47);
    flat(s,ident(),j==1||j==4?0:1,opened);
    size_t start=s.b.items.size();
    suburb(s,j==1?46.3+14.1*t:287,0,0);
    for(size_t h=start;h<s.b.items.size();h++)s.b.items[h].ob.param.z*=.489f;
    window(s,.791,opened);
    spread(s,ident(),j==1?2:1,j==1?t:10,true,true,true);
    if(j>=2)memory(s);
    if(j==1){
        // 120 fps equivalent slow motion. Pendulum track on the far side of the rice.
        float q=drift(u);
        v3 eye=path({V(.197,.179,.311),V(.174,.148,.248),V(.089,.136,.213),V(-.011,.121,.191),V(-.091,.129,.194)},q)+bowl1;
        v3 grain=point(T(bowl1)*lastGrain());
        v3 p=path({V(-.019,.117,.019),V(-.011,.099,.004),V(.001,.096,.011),V(.004,.091,.014),V(.011,.094,.011)},q)+bowl1;
        float focus=mix(len(p-eye)-.009f,len(grain-eye),ss(q,.27,.621));
        s.look(eye,p,42.137-9.71*sin(PI*q*.813),-4.23+6.41*q,focus,.0021+.00081*sq(1-q));
        s.near=.003;
        s.w.custom[4]=Q(2.16,.017,0,.0081);
        s.lamp(bowl1+V(.114,.187,-.093),0x9de3ff,.0341,.061,1.161);
        s.lamp(bowl1+V(-.331,.307,-.237),0xffbc65,.11,.137,1.71);
        s.shadow(crop(),.293,4.1);
        s.shutter=.441;
    }else if(j==2){
        // Let the room and the unoccupied place emerge from the shallow focus.
        v3 eye=path({V(-.126,.964,.943),V(.237,.981,1.34),V(.434,1.224,1.72),V(.54,1.451,2.017)},v);
        v3 subject=path({V(.046,.832,-.209),V(.031,.876,-.431),V(-.01,.954,-.531),V(-.174,.99,-.163)},v);
        v3 focus=mix(crop(),V(.033,.877,-.843),ss(u,.131,.596));
        s.look(eye,subject,53.67+17.361*ease(u),2.07-2.31*v,len(focus-eye),.0177-.0041*v);
        s.shadow(V(0,.86,-.113),2.71);
        dustIn(s,V(0,1.341,-.413),V(2.11,1.4,2.64),631,.00121,0xffdbab,.97,182,.047);
    }else if(j==3){
        v3 eye=point(deskNote(),path({V(.164,.276,.341),V(.076,.367,.133),V(.033,.387,.09),V(.016,.387,.067),V(-.031,.419,.093)},v));
        v3 subject=point(deskNote(),path({V(.057,.04,-.085),V(.027,.002,-.017),V(.006,.001,.002),V(-.009,.001,.001),V(-.017,.004,-.006)},v));
        float f=len(subject-eye);
        s.look(eye,subject,55.167-5.311*v,-5.39+7.72*v,f+.021*(1-ss(u,0,.241)),.0031+.003*(1-v));
        s.shadow(letter,.549,4.37);
        s.w.custom[4]=Q(1.641,.063,0,.0091);
        s.w.steamPower*=.613;
        dustIn(s,letter,V(.81,.39,.64),71,.00091,0xffcf79,.59,371,.021);
    }else{
        Mat n=negative();
        v3 eye=point(n,path({V(.161,.037,.596),V(.081,.043,.434),V(-.031,.074,.319),V(-.051,.041,.276),V(-.031,-.017,.216),V(.017,-.039,.147)},v));
        v3 subject=point(n,path({V(.031,-.024,.011),V(.011,.019,0),V(-.007,.027,0),V(-.003,.023,0),V(.003,-.021,0),V(.013,-.0451,0)},v));
        float f=len(eye-subject);
        s.look(eye,subject,54.14-16.641*v,1.39-4.161*v,f-.061*(1-ss(u,.03,.197)),.0026+.0052*(1-v));
        s.near=.003;
        s.shadow(family,.521,4.137);
        s.w.custom[4]=Q(1.473,.064,0,.0043);
        s.lamp(point(n,V(.309,.061,.374)),0x9dd8ff,.079,.19,.861);
        s.w.steamPower*=.36;
        dustIn(s,family,V(.53,.83,.67),136,.00094,0xffd78e,.62,117,.026);
    }
    microSway(s,.416,.66);
}
void mark(Show&s){
    float t=s.local,b=s.beat,v=drift(s.u);
    float open=.483+.517*ss(v,.264,.911);
    inside(s,0,1.197);
    flat(s,ident(),1,open,0);
    window(s,.781,open);
    suburb(s,316,0);
    memory(s);
    auto p=cinnabar(s.t);
    auto c=resting();
    auto eye=c+path({V(-.091,.019,.132),V(-.132,.028,.171),V(-.219,.053,.19),V(-.31,.096,.221),V(-.331,.161,.317)},v);
    auto target=mix(p,c+V(.009,.023,0),ss(v,.04,.713));
    float f=mix(len(eye-p),len(eye-c)-.017f,ss(v,.13,.61));
    s.look(eye,target,31.61+11.617*v,-8.713+12.23*v,f,.00226+.00483*v);
    s.near=.002;
    s.lamp(c+V(.081,.083,.131),0xff8c36,.0259,.084,.761);
    s.lamp(c+V(-.166,.137,.364),0xffc576,.057,.091,1.46);
    s.shadow(c,.412,2.38);
    s.w.custom[4]=Q(1.617,.061,0,.0036);
    s.w.wind.w=4.16;
    dustIn(s,c+Y*.083f,V(.61,.41,.37),132,.00081,0xffb763,.511,218,.033);
    microSway(s,.287,.734);
}
void outward(Show&s){
    float u=s.u,v=drift(u),t=s.local;
    inside(s,0,1.091);
    flat(s,ident(),1,1,0);
    s.b.add(block());
    window(s,.91,1);
    spread(s,ident(),1,10,true,true,true);
    memory(s);
    // The camera clears the open frame, a stack of similar windows, then an elevated track.
    float power=ss(u,.38,1);
    float q=rush(u,.0913);
    v3 c=V(.131,1.263,-1.339);
    v3 p=V(.231,1.023,.017);
    float r=44.617*q;
    v3 eye=c+V(-.193*r+.17*sin(q*8),.033*r-2.183*ss(q,.55,1)+.186*sin(v*PI),-r);
    v3 target=mix(p,V(1.26,1.716,-1.971),ss(u,.39,.987));
    target=mix(target,eye+V(1.117,.36,9.71),ss(q,.71,1));
    s.look(eye,target,62.171+19.781*ease(v),.917-11.417*power+2.637*sin(5.161*u),len(target-eye),.0131+.034*power);
    s.shadow(V(.07,1.17,-.871),2.91+31.61*ease(v));
    s.w.custom[4]=Q(1.571,.127+2.713*ease(v),0,0);
    s.w.haze=Q(.019,.041,.079,.0117);
    s.w.fog=Q(.0134,13.1,.471,-4.176);
    s.w.wind.w=63;
    s.lamp(V(.216,1.743,-.941),0xffa04b,1.036,.391,3.77);
    s.lamp(V(1.31,2.78,-4.17),0x4786eb,4.21,.673,14.717);
    s.lamp(V(-2.19,-5.9,-5.117),0xff6124,23.147,1.31,19.419);
    s.lamp(V(3.1,-.11,-3.637),0xff8b4a,2.342,.961,5.93);
    s.lamp(V(-10.31,12.61,-3.217),0x72d4ff,22.931,2.31,26.7);
    rainOutside(s,1.49,18279);
    if(q>.171){
        float x=-23.17+27.3*(t-4.127);
        auto a=T(0,-2.277,-32.1)*Ry(-.194);
        for(int j=0;j<6;j++){
            auto m=a*T(x-10.14-j*19.85,0,0);
            if(j==5)m=m*Ry(PI);
            s.b.add(city::carriage(j==0?1:j==5?2:0,1),m,1.517);
        }
        s.b.box(a,V(0,-.461,0),V(221,.817,4.81),sill);
        s.b.box(a,V(0,5.47,0),V(270,.044,.043),iron);
        s.lamp(point(a,V(x,2.117,0)),0x73d8ff,26.78,1.771,26.31);
    }
    s.shutter=.493+.121*power;
    vibration(s,.116+.41*power,.87);
}
void sequence(Show&s,int j){
    if(j==0)rainGlass(s);
    else if(j<=4)dinner(s,j);
    else if(j==5)mark(s);
    else outward(s);
}
}
}
