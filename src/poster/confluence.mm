// Clean key art. Both cities, the crowned figure, the near river and the articulated dragon
// are visible from one horizontal lens, in a single shadow and water-reflection scene.
#include "../render/metal.h"
#define stage featureStage
#include "../render/shots.h"
#undef stage
#ifndef CIRCULAR_TAKE
#define PRINT_FLOCK
#endif
#define stage beaconStage
#include "beacon.h"
#undef stage
namespace meeting {
using namespace newday;
const Rail& way(){
    static const Rail r({
        V(387,367,-481),V(283,273,-345),V(67,194,-187),V(-121,123,-147),
        V(-217,137,-131),V(-209,193,-97),V(-119,177,-34),V(-47,113,-3),
        V(71,81,16),V(191,91,31),V(217,143,91),V(161,171,117),
        V(129,151,151),V(168,108,217),V(51,68,267),V(-41,60,247),V(-161,101,258),
        V(-136,125,321),V(-61,74,383),V(-16,71,476),V(37,23,511)
    },{11,17,21,23,19,21,24,37,21,13,11,19,11,9,9,13,16,16,11,7,9});
    return r;
}
void returnFlight(Show&s,int i){
    auto& r=way();
    float center=film::migration::knot(r,17);
    float lead=center+((i%2)*4.4+12.3)/r.length;
    float size=(i%2?25.36:24.87);
    longdeng::Dance d{r,size,lead,18.27f+.216f*i,greatriver::trimBank(r,lead)-.087f};
    d.count=177;d.wave=.59;d.spin=(i%2==0?-.107:-.091);
    auto m=d.cranium(-.097,.13,.039);
    d.play(s,m,2,1.213,.273,.371,0,.031,1,true);
    greatriver::sparks(s,d,d.time,.763,6523,true);
}
void courts(Show&s,int i){
    for(int j:{-1,1}){
        float x=j>0?284+(i%4)*7:327;
        float y=j>0?468+(i%4)*6:484;
        float size=j>0?.707:.641;
        auto r=T(x*j,y,j*17)*Ry(-j*(j>0?.536:.431))*Rz(PI+j*.016)*S(size)*T(0,0,467);
        s.b.add(du::imperial(1),r,2.11);
        s.lamp(point(r,V(0,221,-349)),0xff7827,9973*size*size,11,183);
        s.lamp(point(r,V(-59,171,-313)),0x56aaff,7397*size*size,9,167);
        s.lamp(point(r,V(0,281,-406)),0xff6113,8476*size*size,8,111);
        for(int k=0;k<8;k++){
            float z=-411-k*86;
            auto m=T(j*(317+39*k),756+5*k,z)*Ry(-j*.397)*Rz(PI)*S(3.3+1.7*rnd(k+j+14));
            s.b.add(du::pagoda(5+(k+1)%3,1),m,1.31);
        }
    }
}
void lotusPath(Show&s,int i){
    float dist=131;
    float x=0;
    float size=(i%2==0?73.1:67.37);
    auto m=T(x,.31,631-dist)*Ry(.073)*Rz(-.029)*S(size);
    quay::original(s,m,1.03,2,true);
    s.lamp(point(m,V(-.131,.214,.231)),0xb2dbff,sq(size)*.051,2.13,37.33);
    s.lamp(point(m,V(.117,.141,.113)),0xff5121,sq(size)*.0147,3.11,26.71);
    Random r(6150);
    for(int a=0;a<1513;a++){
        float d=r.range(75,585);
        float z=631-d,off=r.range(-.74,.74)*d;
        if(fabs(off)>196||len(V(off-x,0,d-dist))<22)continue;
        if(fabs(off/d-x/dist)<.067&&d<211)continue;
        float sc=powf(r.f(),2)*6.7+2.17;
        float power=r.range(.09,.78)*ss(d,643,260);
        auto loc=bob(V(off,.041,z),s.t,s.w,r.f()*TAU,sc);
        s.b.add(lotusBody(d<181?1:0,a%7==0),loc,power);
        s.b.put(pearl,loc*T(0,.071,0)*S(.009,.031,.009),fire(0xffec8f,8*power));
        glow(s,point(loc,Y*.083),sc*.186,0xff7117,power*.24);
    }
}
void stageWide(Show&s,int i){
    s.defaults();s.frame=i;s.act=12;s.shot=123;
    float t=12.811+(i%4)*.061;
    s.t=400.+t;s.local=t;s.beat=t*1.667;s.u=.83;
    Return h(t);
    h.lift-=.297;h.bow-=.046;
    h.hands=h.body*earth::tray(h.lift);
    h.gift=point(h.hands,V(.019*sin(t*1.37),.361+.053*cos(3.37*t),.073));
    benedictionSky(s,h);
    s.w.env=Q(CityNight,-.31,2.611,.69);
    s.w.haze=Q(.017,.061,.137,.000383);
    s.w.fog=Q(.00103,61,.137,0);
    s.w.film=Q(1.,.296,.711,.004);
    s.w.key=Q(1.813,1.937,2.416,.891);
    s.w.bloom=Q(.221,.057,.317,.067);
    s.w.seaColor=Q(.003,.011,.029,1);
    s.w.water=Q(0,.691,.917,.061);
    s.w.ocean=Q(1.091,.646,.971,.533);
    s.w.grade=Q(.941,1.007,1.117,1.107);
    du::cloudBank(s,(i<4?.00233:.00349),209.,36.31,V(.011,.104,.283),1.013);
    s.near=.13;
    float theta=i<4?.232:.223;
    auto eye=V(0,13.031,631);
    s.look(eye,eye+V(0,theta,-1)*877,i<4?71.7:72.731,0,627,.016);
    s.master=1;s.shadow(V(0,231,-41),947,2671);s.shutter=0;
    lotusPath(s,i);
    groundMother(s,h,1,1.217);
    for(int j:{-1,1}){
        float glowLevel=(i%4==1?.81:(i%4==2?1.46:(i%4==3?.41:.17)));
        s.lamp(V(313*j,273,-177),0x65ccff,glowLevel*268731,41,583);
        if((i%4==1&&j>0)||i%4==2)film::bolt(s,V(327*j,297,-117),V(181*j,137.,-121),752+j,glowLevel*.71,.201,0x81eeff,6);
    }
    courts(s,i);
    returnFlight(s,i);
    beacon::banks(s,10.73);
    beacon::freefall(s,t);
    du::lanternRain(s,V(0,73,131),V(571,137,711),773,1.321,3.83,1.063);
    du::embers(s,V(0,114,237),V(631,297,567),3483,.073,5.71,1.131,716,.47);
}
}
#ifndef CIRCULAR_TAKE
void stage(Show&s,float t){meeting::stageWide(s,int(t*24+.5));}
#include "../render/main.mm"
#endif
