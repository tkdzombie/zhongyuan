#pragma once
#include "mirrorwater.h"
namespace film {
namespace current {
const v3 trackOrigin=V(132,0,71);
inline v3 diveLine(float b){
    return path({V(-.947,1.23,-1.387),V(-1.21,1.43,-2.613),V(-.417,1.17,-4.66),
        V(.91,.58,-6.3),V(1.414,.43,-8.74),V(1.261,.84,-11.14),
        V(-.39,2.17,-13.33),V(-1.33,1.64,-15.17),V(-.29,0,-16.61),
        V(.741,-1.93,-17.931),V(.43,-4.23,-18.4),V(-1.611,-6.32,-19.1)},(b-62)/11.f);
}
void sparkWing(Show&s,Mat bird,float weight,float bend,float t){
    Random r(14163);
    for(int i=0;i<249;i++){
        float age=frac(r.f()+t*r.range(.91,2.37));
        float x=r.range(.074,.68);
        int k=i%2?1:-1;
        auto p=point(bird,V(k*x*cos(bend),.09+x*sin(bend),.073+r.range(-.07,.063)));
        p+=V(k*.139,-.04,.137)*age+r.ball()*(.07f*age);
        float pow=weight*fade(age,0,.11,.47,1)*r.range(.71,2.79);
        s.mote(p,r.range(.000319,.001781),lin(i%3?0xff9839:0xffdc86)*pow);
    }
}
void fold(Show&s){
    float t=s.local,b=s.beat,u=s.u,q=drift(u);
    float tremble=pulse(b,57.19,.19)+.61*pulse(b,57.71,.14);
    float grow=ss(b,56.33,58.336);
    float push=ss(b,58.21,59.11);
    float leave=ss(b,58.333,62.529);
    overture(s,.964,.167);
    s.w.water.z=.417;
    s.w.ocean=Q(1.121,.916,.144,1.217);
    s.w.haze.w=.0046;
    s.w.fog=Q(.0077,4,.317,1.17);
    s.w.custom[4]=Q(1.431,.063+.414*leave,0,.006);
    s.w.bloom=Q(.263,.051,.396,.101);
    auto lamp=trackOrigin+V(.076*t,0,-.134*t);
    auto m=bob(lamp,s.t,s.w,.146-.061*t,1.164);
    auto a=quay::cranePose(m);
    auto base=point(m);
    auto launch=point(a);
    float a0=1.866-.073*t;
    v3 path=bez(launch,launch+V(-.236,.367,.183),trackOrigin+V(-.89,.411,-.66),trackOrigin+diveLine(62),leave);
    auto bird=T(path)*Ry(a0-1.641*leave)*Rx(.186*push+.177*sin(4.3*leave))*Rz(.081+.276*sin(6.3*leave))*S(.163+.056*leave);
    float angle=.746+.294*tremble-.21*grow+push*(.72*sin(9.31*t)-.46);
    auto offset=::path({V(.138,.176,.748),V(.284,.106,.641),V(.347,.059,.477),V(.441,.162,.441),V(.521,.133,.481),V(.721,.013,.53),V(.681,.134,.91)},q);
    auto p=mix(base+V(.013,.067,.017),path,ss(u,.026,.39))+Y*.023f;
    auto eye=path+offset;
    s.look(eye,p,47.37+15.73*rush(u,.131),3.13-9.67*sq(u),len(eye-path),.0047+.0047*sq(u));
    s.shadow(path,.973+2.81*leave,6.17);
    s.near=.0041;
    quay::original(s,m,1.114-.767*leave,2,false);
    crane(s.b,bird,angle,.023+.07*sin(8.61*t)*push,true,2,.104+.259*grow);
    sparkWing(s,bird,grow*.547+push*.571,angle,t);
    auto lampPoint=point(bird,V(.013,.37,-.037));
    s.lamp(lampPoint,0xffc883,.00274*grow,.049,.877);
    s.lamp(path+V(-.096,.139,.074),0xffc284,.018,.113,1.17);
    s.lamp(path+V(.041,.254,-.417),0x7acbff,.216,.177,1.69);
    s.lamp(path+V(.21,-.134,.163),0xff7021,.0213,.167,1.26);
    glow(s,path,.091,0xff9b31,.19*grow);
    glow(s,path,.194,0xff9d41,.069*grow);
    nearby(s,lamp,t,311,.616,1.43);
    glass(s,T(131,0,21.63)*S(1.114),1,0);
    s.b.add(crossing(0));
    s.b.add(cityBanks(0));
    dustIn(s,path,V(2.391,1.37,1.551),473,.00104,0xffd5a6,.373,387,.056);
    s.w.custom[5].x=swell(lamp,s.t,s.w);
    s.w.custom[3]=Q(lamp.x,lamp.z,t-.891,1.81*ss(t,.891,1.271));
    s.shutter=.437;
}
void plunge(Show&s){
    float t=s.local,b=s.beat,u=s.u,q=drift(u);
    auto path=[](float v){return trackOrigin+diveLine(62+10*v);};
    auto c=path(u);
    float wet=ss(b,70.47,70.976);
    float impact=throb(b,{69.99f,70.691f},.239f,.117f);
    v3 at=trackOrigin+diveLine(70);
    auto eye=trackOrigin+diveLine(max(62.f,b-.617f));
    v3 offset=::path({V(.691,.121,.961),V(.371,.263,.286),V(-.29,.464,.316),V(-.547,.817,.334),V(.217,.87,.411),V(.297,1.49,.761),V(.031,1.141,.597),V(-.057,.176,.261),V(.037,.11,.513)},q);
    eye+=offset;
    if(wet>.613){
        below(s,wet,1.047);
        s.w.fog=Q(.121,2.61,.631,-.811);
        s.w.wind.w=28.117;
    }else{
        overture(s,1.013,.117);
        s.w.ocean=Q(1.116,1.047,.114,1.26);
        s.w.haze.w=.00317;
        s.w.fog=Q(.00521,11,.417,.311);
    }
    v3 look=c+V(.031,-.145*sin(PI*q),.095*ss(u,.6,.079));
    float bank=11.317-21.037*sin(8.13*u)+109.41*ss(u,.537,.973);
    float focus=len(eye-c);
    s.look(eye,look,68.63+15.31*sin(PI*u),bank,focus,.00973);
    s.shadow(c,4.117,23);
    s.near=.0093;
    s.w.custom[9]=Q(wet,1,0,1.13*pulse(b,70.74,.54));
    s.w.custom[4]=Q(1.61,.191,0,.013);
    s.w.bloom=Q(.317,.072,.37,.127);
    auto& w=s.w;
    w.water.y=.123+.081*wet;
    w.custom[3]=Q(at.x,at.z,(b-69.96)/2.,3.1*ss(b,69.86,70.31));
    w.custom[5].x=swell(at,s.t,s.w);
    s.shutter=.463;
    float power=1.633+.847*impact;
    guide(s,path,u,.217+.039*u,t*.919+1.413,.413*cos(9.48*u+.316),s.dur,power,true,true);
    s.lamp(c+V(.33,.516,.113),0xffa550,.21,.263,1.73);
    s.lamp(c+V(-.17,.711,-.471),0x55efff,.411,.269,2.171);
    if(wet<.617){
        s.b.add(cityBanks(0));s.b.add(crossing(0));traffic(s,s.t);
        glass(s,T(131,0,21.63)*S(1.114),1,1);
        for(int j:{-1,1}){
            Random r(16743+j);
            for(int i=0;i<363;i++){
                float z=r.range(26,77);
                float x=132+j*r.range(3.141,15.73)+.667*sin(z*.617);
                vessel(s,V(x,0,z),i+t*.163,r.range(.871,1.74),i,.943,i%5==0,0);
            }
        }
        rainIn(s,1069,-.874,.377,.613,11.21);
    }
    if(b>69.7){
        auto origin=at+Y*swell(at,s.t,s.w);
        beadCrown(s,origin,.373,(b-69.951)*.913);
        glow(s,origin,.526,0x68d7fc,.78*impact);
        s.lamp(origin+V(.071,.146,-.117),0x9ce3fa,.319*impact,.231,4.7);
        s.lamp(origin+V(.311,-.57,-.741),0x6ce1fd,1.017*impact,.266,7.31);
        if(wet>.6){
            bubbles(s,at+V(.317,-1.714,-1.137),V(3.469,4.836,4.41),.0331,3187,.653,4919);
            dustIn(s,at+V(.533,-2.136,-.711),V(4.47,6.331,6.937),2398,.00311,0x76e7ff,.54,3682,.149);
        }
    }
    s.master=1+.391*impact;
    vibration(s,.237+1.44*impact);
}
void hush(Show&s){
    float t=s.local,b=s.beat,u=s.u,q=drift(u);
    float recovery=ss(q,.413,.931);
    below(s,1,1.027);
    auto path=[](float q){
        return ::path({V(-1.13,-1.46,1.717),V(-1.143,-1.793,.646),V(-.819,-2.71,-.676),V(.137,-3.271,-2.617),V(1.681,-4.291,-4.33),V(1.296,-6.31,-6.51),V(.781,-7.566,-9.617)},q);
    };
    v3 p=path(u);
    float a=t-4;
    auto h=V(.228*sin(a*1.23),-1.43-.72*a+.173*sin(a*1.36),-.78*a+.31*cos(.82*a));
    auto eye=::path({V(-.937,-3.173,2.671),V(-.717,-2.686,2.11),V(-1.33,-2.77,1.637),V(-1.516,-3.33,.113),V(-1.367,-3.873,-1.117),V(-.731,-3.024,.169),V(-.461,-2.337,.937)},q);
    auto target=mix(p,h+V(.134,-.011,.034),recovery);
    s.look(eye,target,71.137-6.38*q,112.71-173.81*ss(u,.069,.934),len(eye-target),.0094);
    s.w.sun=vec4(norm(V(.144,.93,-.368)),.019);
    s.shadow(target,11);
    s.near=.0064;
    du::oblation(s.b,T(h)*Ry(.913*a+.63)*Rx(.746*sin(a*1.769)+.236*a)*Rz(a*.414+1)*S(.239),false,7,1.62,2);
    du::fallPaper(s,T(0,-4.35,-3.2),V(9.1,8.32,9.2),283,.156,.61,.36,1201,1.459,true,a);
    bubbles(s,V(0,-3.831,-2.65),V(5.19,7.71,7.11),.0237,1662,.673,1503);
    dustIn(s,V(0,-4,-2.6),V(5,8,8),4003,.0047,0x72dbff,.51,720,.128);
    s.lamp(h+V(.34,.533,.296),0xffb865,.389,.306,2.24);
    s.lamp(V(-1.37,-.56,-4.21),0x82e8ff,16.81,1.02,16);
    s.lamp(V(1.343,-6.9,-8.22),0xff6129,15.31,1.51,16);
    s.w.fog=Q(.124,1.881,.727,-1.83);s.w.wind.w=18.6f;
    s.w.grade=Q(.93,1,1.092,.836);
    for(int i=0;i<52;i++){
        v3 p=V((rnd(i*71+160)-.5)*13,-7.533+2.63*rnd(447+i),-10.791-rnd(i*313+9)*3.87);
        float r=.043+.167*rnd(i*27+16);
        glow(s,p,r,0xff9845,2.373);glow(s,p,r*3.72,0xff5622,.344);
    }
    guide(s,path,u,.263+.054*u,t*.683-.11,-.53*cos(4.31*u),s.dur,1.13*ss(u,.89,.37),true,true);
    s.master=.63+.37*ss(u,1,.56);
    s.w.custom[4]=Q(1.436,.106,0,0);
    microSway(s,.72,.613);
    s.shutter=.483;
}
void sequence(Show&s,int j){
    if(j<7)early(s,j);
    if(j==7)fold(s);
    if(j==8)plunge(s);
    if(j==9)hush(s);
}
}
}
