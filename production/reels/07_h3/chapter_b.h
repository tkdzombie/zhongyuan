#pragma once
#include "riverhands.h"
namespace film {
namespace mountain {
using namespace quay;
void firstLights(Show&s,float span,int detail,int count=360){
    Random rnd(21081);
    for(int i=0;i<count;i++){
        float z=rnd.range(.42,span)+.193*sin(s.t*.49+i*2);
        float x=rnd.range(-22.971,22.913)-.436*z+.391*cos(s.t*.29+i*4);
        float k=rnd.range(.811,1.36);
        int style=rnd.yes(.317);
        float energy=rnd.range(.73,1.77);
        if(x> -1.861 && x<2.8&&z<5.7)continue;
        v3 p=world(x,0,z);
        int q=detail&&len(p-s.eye)<5.7?1:0;
        lotus(s,bob(p,s.t,s.w,.1*i+s.t*.07,k),q,style,i,energy);
    }
}
void alight(Show&s){
    float u=s.u,t=s.local,v=drift(u);
    auto eye=world(path({V(-20.131,35.731,-1.43),V(-11.217,21.714,-12.636),V(-2.329,12.941,-15.393),V(1.141,7.916,-9.147),V(.913,4.21,-5.197),V(-.21,2.79,-2.879)},coast(u,.476)));
    auto focal=world(path({V(3.11,3.116,-5.37),V(1.472,2.481,-.41),V(.743,1.78,1.62),V(-.041,1.93,1.816),V(-.137,1.97,-.142)},v));
    s.look(eye,focal,78.71-12.73*v,-21.17*sq(1-u)+7.31*sin(u*PI),len(eye-focal),.026);
    s.shadow(world(0,3.21,-4.81),42-29*v);
    s.w.fog=Q(.00391,13,.461,2);
    s.w.custom[4]=Q(1.711,1.113,0,.0071);
    s.w.key.w=1.094;
    s.w.haze.w=.0021;
    s.w.bloom.x=.351;
    s.w.water.y=.414;
    s.near=.023;
    onShore(s,1);
    firstLights(s,45,1,843);
    cruising(s,s.t-60,1);
    citySet(s,-8.35,s.t,true,0);
    rainIn(s,4186,-1.17,.89,1.31,14.71);
    s.shutter=.557;
}
void redUmbrella(Show&s){
    float u=s.u,t=s.local,q=drift(u);
    Mat m=origin()*inHand(s.t);
    auto light=point(m,Y*.132f);
    auto last=point(origin()*shade(s.t),V(-.34,-.424,-.568));
    auto eye=world(path({V(.111,2.66,-1.961),V(-.52,2.39,-1.57),V(-1.041,1.943,-1.13),V(-1.13,1.641,-.614),V(-1.217,1.383,-.186),V(-.934,1.334,.231)},q));
    v3 p=path({world(.037,2.16,-.604),last,world(-.43,1.847,-.361),world(-.381,1.534,-.067),light+V(.034,.031,.034),light},q);
    float f=mix(len(last-eye),len(eye-light),ss(q,.246,.737));
    s.look(eye,p,65.717-11.114*q,-2.71+5.13*sin(PI*u),f,.0169-.0091*u);
    s.shadow(world(-.1,1.351,-.04),3.71,7);
    s.w.water=Q(0,.343,.681,.73);
    s.w.fog=Q(.00631,11,.44,1);
    s.w.bloom=Q(.253,.073,.387,.081);
    s.w.custom[4]=Q(1.381,.149,0,.0191);
    s.w.key.w=1.014;
    s.near=.0071;
    onShore(s,2);
    firstLights(s,25,1,633);
    citySet(s,111,s.t,false,0);
    rainIn(s,3691,-.841,.683,.667,7.63);
    s.shutter=.488;
}
inline v3 held(float b){
    float a=ss(b,48.41,55.61);
    return V(-.531+.039*sin(b*.691),1.231-.466*a+.021*cos(b*2.713),.131+.128*a);
}
inline v3 floatOn(float b){
    float t=(b-57.74)*.625;
    return V(-.553+.326*t-.041*sin(t*3.678),0,.296+.437*t+.091*sin(t*1.641));
}
void cradled(Show&s,int j){
    bool take=j==7;
    float u=s.u,t=s.local,q=drift(u),b=s.beat;
    s.w.water=Q(0,.273,.616,.821);
    s.w.ocean=Q(2.331,1.08,.17,1.137);
    s.w.seaColor=Q(.009,.027,.045,1);
    s.w.fog=Q(.009,5,.441,2);
    s.w.haze=Q(.027,.061,.104,.0071);
    s.w.bloom=Q(.226,.047,.396,.083);
    s.w.custom[4]=Q(1.491,.0613,0,.0061);
    s.w.key.w=1.131;
    s.near=.0031;
    float fail=pulse(b,49.78,.57)+.461*pulse(b,50.63,.271);
    float release=ss(b,56.91,58.33);
    float letgo=ss(b,57.711,59.437);
    float wait=ss(b,58.471,60.61);
    float power=.857-.734*fail+.197*pulse(b,51.63,.427);
    float change=ss(b,53.81,57.78);
    auto waterPosition=world(floatOn(b));
    auto onWater=bob(waterPosition,s.t,s.w,PI*.5+.13+.089*(b-57.97)+.11*sin(b*.91),1.073);
    auto cradle=origin()*T(mix(held(b),V(-.55,swell(waterPosition,s.t,s.w),.296),change))*Ry(.21+.077*cos(b*2.47))*Rz(-.024*sin(b*1.71))*S(1.073);
    Mat m=cradle;
    for(int i=0;i<4;i++)m.columns[i]=cradle.columns[i]+(onWater.columns[i]-cradle.columns[i])*release;
    v3 c=point(m),flame=point(m,Y*.118f);
    auto bird=point(cranePose(m),V(-.26,.289,.023));
    if(take){
        auto eye=point(m,path({V(.46,.237,.231),V(.291,.237,.371),V(.163,.197,.291),V(.097,.189,.319),V(-.041,.269,.364),V(-.287,.273,.357)},q));
        auto target=mix(flame,bird,ss(q,.586,.929)*.771f)+V(.013,-.012,0);
        float focus=mix(len(eye-flame),len(eye-bird),ss(q,.57,.843));
        s.look(eye,target,44.73-9.13*sin(PI*u)+7.31*u,-1.37-5.47*sin(PI*u*1.61),focus,.00386);
    }else{
        auto rw=path({V(-.613,.121,.639),V(-.649,.13,.647),V(-.479,.141,.734),V(-.111,.169,.789),V(.283,.283,.974),V(.866,.214,1.237),V(1.219,.157,1.47)},q);
        auto eye=c+dir(origin(),rw);
        auto p=mix(c+Y*.043f,c+Y*.097f,ss(q,.121,.637));
        s.look(eye,p,52.714+6.16*ss(u,.513,1),-3.41+6.371*sin(PI*q),len(eye-p),.00681+.00791*q);
    }
    s.shadow(c,.811+1.47*wait,4.26);
    {
        auto handPos=point(simd_inverse(origin()),mix(c,point(cradle),ss(b,57.71,58.96)));
        returned(s,T(handPos)*Ry(.181+.044*cos(b*2.47)),letgo,wait);
    }
    original(s,m,power,2,true,min(1.f,fail));
    if(b>57.47){
        auto o=world(-.553,0,.36);
        s.w.custom[3]=Q(o.x,o.z,(b-57.47)/1.6,1.311*ss(b,57.47,57.93));
        s.w.custom[5].x=swell(c,s.t,s.w);
    }
    s.lamp(c+V(-.143,.214,.19),0xffab61,.018*power,.07,.941);
    s.lamp(c+V(.137,.067,.037),0xff7923,.011*power,.067,.73);
    s.lamp(c+V(.241,.473,-.157),0xffc07c,.077*power,.142,1.16);
    s.lamp(c+V(-.316,.671,-1.316),0x65bfff,.883,.17,2.611);
    s.lamp(c+V(.133,.377,.837),0x78cdfd,.173,.173,2.311);
    s.cone(0,3,c,.781,.026,.063);
    s.cone(1,5,c,1.041,.196,.157);
    s.b.add(terrace(1),origin());
    bulbs(s,0);
    mantle(s,1);
    firstLights(s,15,1,611);
    if(!take){
        s.b.add(cityBanks(0));
        bankLights(s,s.t);
    }
    if(!take&&b<60){
        Random r(1198);
        float t=(b-57.719)/1.6;
        for(int i=0;i<187;i++){
            float a=r.range(-1.61,1.71);
            float age=t-r.range(.001,.246);
            float y=age*r.range(.431,1.381)-4.905*age*age;
            if(y<0||age<0)continue;
            auto p=world(V(-.553,y,.363)+circle(a,0,.081+age*r.range(.053,.661)));
            float sz=r.range(.0007,.00331);
            s.b.put(pearl,T(p)*S(sz,1.29*sz,sz),bead);
        }
    }
    dustIn(s,c,V(1.76,.821,1.014),117,.00063,0xffc363,.413,412,.071);
    rainIn(s,831,-.61,.316,.457,3.83);
    s.shutter=.504;
}
void sequence(Show&s,int j){
    if(j<=4){
        cross(s,j);
        if(j==4||j<2){
            cruising(s,s.t-60,1.);
            onShore(s,0);
            firstLights(s,45,0,843);
        }
    }else{
        air(s,j);
        if(j==5)alight(s);
        if(j==6)redUmbrella(s);
        if(j>=7)cradled(s,j);
        microSway(s,j==5?.513:.241,.757);
    }
}
}
}
