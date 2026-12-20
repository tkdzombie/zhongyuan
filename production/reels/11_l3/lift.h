#pragma once
#include "stroke.h"
#include "fireboats.h"
namespace tide {
using namespace crossing;
using namespace wings;
inline const v3 first=V(-27.37,0,174.357);
inline float rise(float age){
    float u=max(0.f,age);
    return .87*u*u+.391*cu(u);
}
inline v3 trajectory(v3 foot,float t,float pace,float ratio){
    float dt=max(0.f,t);
    float a=rise(dt)*pace;
    float w=.113*dt*dt*(.7+.371*pace);
    auto f=foot-first;
    auto h=point(Ry(w*.046),f);
    return first+h*mix(1.f,.781f,ss(dt,0,4.36))+V(.14*a*sin(dt+ratio),a,-a*.26*pace);
}
inline void source(Show&s,v3 loc,float angle,float size,float age,int style,int j,float gain,float pace,int lod){
    auto p=trajectory(loc,age,pace,angle);
    float d=len(p-s.eye);
    if(d<.153*size)return;
    auto dir=norm(s.target-s.eye);
    auto z=dot(dir,p-s.eye);
    if(z<-size)return;
    if(z>0&&z*2.11+size<d)return;
    float a=ss(age,.0,1.21);
    float yaw=angle+age*(.17+.51*pace);
    auto m=bob(p,s.t,s.w,yaw,size);
    m=m*Rx(a*.31*sin(1.78*age+angle))*Rz(.17*a*cos(1.74*age+angle));
    float fire=gain*(.913+.27*a);
    if(!lod||d>8.17*size){
        s.b.add(lotusBody(0,style),m,fire);
        auto pk=point(m,Y*.083f);
        glow(s,pk,.084*size,0xffbe4a,.947*fire);
        glow(s,pk,.37*size,style?0xffc857:0xff6113,.346*fire);
    }else lotus(s,m,lod,style,j*1.17,fire);
    // A bead that has just separated from the foot falls back under gravity.
    if(lod&&d<14&&age>0&&age<1.56){
        Random rng(55624+j);
        for(int i=0;i<13;i++){
            float az=rng.f()*TAU;
            float v=rng.range(.071,.97);
            float h=age-v;
            auto len=rng.range(.0017,.0067);
            if(h<0)continue;
            float height=(-4.905*h+2.17*v*pace)*h;
            auto init=trajectory(loc,v,pace,angle);
            auto pos=init+circle(az,height,.097*size+.093*h);
            if(pos.y<0)continue;
            s.b.put(pearl,T(pos)*Ry(az)*S(len,len*(1.31+3.47*h),len),Surface(i%2?0xfbd7a1:0x71d6fc,.123,.373,.373).shape(Rice));
        }
    }
    if(j%5==0&&age>0){
        auto k=Y*(.117f*age*size);
        s.mote(p-k,.011*size,lin(style?0xff8d29:0xff4c19)*fire,.87,3,k*1.41);
    }
}
inline void lotusRise(Show&s,float dt,float glow){
    Random r(16833);
    auto group=[&](int start,int n,float w,float gap,bool hero){
        for(int i=0;i<n;i++){
            float a=i*2.3999632+r.range(-.031,.031);
            float y=r.range(-.031,.031);
            float dr=w+gap*sqrtf(i+1.33f);
            float c=dr*.043+3.11;
            auto base=first+circle(a,0,dr)+V(.137*sin(c),0,.173*cos(c));
            auto style=r.yes(.233);
            float size=r.range(.81,1.497)*std::clamp(.86+dr*.069,.88,3.47);
            float vel=r.range(.641,2.17);
            float age=dt+.19*sin(2.47*a+dr*.311)-r.range(.073,.716)+r.range(-.117,.694)*ss(dr,3,27);
            float angle=r.f()*TAU;
            float light=glow*r.range(.517,1.44)*(1+.71*ss(dr,2,121));
            if(len(base-first)<.517||dr>(hero?15.3f:273.f))continue;
            int lod=hero?1:0;
            source(s,base,angle,size,age,style,i+start,light,vel,lod);
        }
    };
    group(31,1261,.136,.416,true);
    group(1267,4871,14.1,1.283,false);
    group(7231,6721,91.1,2.3,false);
}
inline void distant(Show&s,float gain){
    s.b.add(city::cityBanks(0));
    s.b.add(city::crossing(0));
    city::bankLights(s,s.t);
    city::traffic(s,s.t);
    s.b.add(du::wallBase(0),doorway(),gain);
    du::doors(s,doorway(),.913,1.231,.316,0,false);
}
inline const Rail& arch(int k){
    static const Rail a({
        V(-51,0,259),V(-7,14,219),V(41,39,171),V(137,74,161),V(179,163,101),
        V(143,234,-2.7),V(37,259,-69.31),V(-84,207,-53),V(-171,173,16),V(-156,126,78),
        V(-93,111,86),V(-39,89,47),V(-43,67,3),V(21,68,-6),V(107,93,44),V(147,167,-9)
    },{43,39,23,16,11,17,23,19,12,14,18,9,6,9,21,31});
    static const Rail b({
        V(-111,0,157),V(-173,74,151),V(-117,156,116),V(14,217,114),V(111,237,64),
        V(128,236,-71),V(72,197,-144),V(-76,147,-132),V(-161,121,-61),V(-156,87,-14),
        V(-114,64,-21),V(-41,67,-4),V(17,72,-1),V(67,81,7)
    },{37,34,17,14,17,16,11,13,17,13,17,9,4,11});
    return k>0?a:b;
}
inline void candleway(Show&s,const Rail&route,int seed,int count,float origin,float stretch,float span,float speed,float t,float size,float energy,float twist=9.73,bool wakes=true){
    Random rng(7193+seed);
    auto dir=norm(s.target-s.eye);
    for(int j=0;j<count;j++){
        float dr=rng.f();
        float lane=j%7;
        float v=speed*rng.range(.776,1.143);
        float u=origin+stretch*frac(dr+v*t);
        auto k=route(u);
        float ph=rng.range(0,TAU);
        float phi=lane*TAU/7+u*twist+t*.37+.453*cos(u*14+lane*1.11);
        float r=rng.range(.37,.737)+.22*cosf(phi*3+u*11.7);
        float rd=powf(rng.f(),.574)*.397;
        auto pt=k.p+(k.x*(r*cosf(phi)+rd*cosf(ph))+k.y*(r*sinf(phi)+rd*sinf(ph)))*k.w*span;
        float l=len(pt-s.eye);
        float sight=dot(dir,pt-s.eye);
        float wing=size*rng.range(.673,1.341);
        float f=rng.range(.693,1.76);
        bool amber=rng.yes(.34);
        auto c=lin(amber?0xffda68:0xff4813);
        if(l<wing*.434||sight<-wing||l>2.13*sight+wing)continue;
        float w=ss(l,wing*.53,wing*1.471)*wing*fade(u,origin,origin+.041f*stretch,origin+.914f*stretch,origin+stretch);
        if(w<.014)continue;
        float power=energy*f*(.89+.27*sin(t*2.19+ph));
        auto m=T(pt)*Ry(ph+t)*Rz(.214*sin(2.36*t+ph))*Rx(.279*cosf(t*2.1+phi))*S(w);
        if(l<w*5.3&&size<3.6&&j%2==0)lotus(s,m,1,amber,j*.39,power);
        else s.b.add(lotusBody(0,amber),m,power);
        s.mote(point(m,Y*.073f),w*.131,c*(1.173f*power));
        s.mote(pt,w*.461,c*(.291f*power));
        if(j%5==0)s.mote(pt,w*1.34,c*(.071f*power));
        if(wakes&&j%3==0){
            auto v=-k.f*(w*(.43f+.9f*dr));
            s.mote(pt+v*.43f,w*.028,c*(.47f*power),.879,3,v);
        }
    }
}
}
