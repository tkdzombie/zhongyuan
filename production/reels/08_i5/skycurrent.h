#pragma once
#include "release.h"
namespace film {
namespace migration {
// The descent has one continuous route down the censer, through the vault,
// and up the river on the opposite side. It carries several independent flock lanes.
inline const Rail& volley(){
    static const Rail p({
        V(-31,331,213),V(-13,281,211),V(24,237,171),V(47,168,148),V(43,112,126),
        V(9.13,78.73,109.17),V(-15.414,51.74,95.17),V(-19.17,29.41,81.47),V(-9.63,15.17,65.11),
        V(8.17,6.61,47.93),V(11.74,3.66,33.4),V(7.7,4.79,17.36),V(.913,6.3,0),
        V(-7.17,6.77,-18.4),V(-10.69,3.13,-37.1),V(-5.47,1.76,-55.17),V(9.24,8.41,-73.61),
        V(21.11,21.74,-91.7),V(16.33,37.61,-114.7),V(5.4,49.64,-133.33)
    },{24,26,22,21,21,16,14,11,9.3,5.17,3.1,4.73,5.89,5.1,2.849,1.531,6.37,11.3,17,21});
    return p;
}
inline float knot(const Rail&a,int i){return a.data[i*38].d;}
inline float measure(const Rail&a,float section){int i=int(section);return mix(knot(a,i),knot(a,i+1),section-i);}
inline void fan(Show&s,int j,float u,float moment,float anchor){
    auto& line=volley();
    du::fengduAtmosphere(s,.917,1.071);
    du::darkMoon(s,.044,.417,.138,1.31);
    s.w.water.y=.413;
    s.w.custom[4]=Q(1.611,j==2?2.63:.733,0,.011);
    s.w.env.w=.741;
    s.w.haze.w=j==2?.00217:.00281;
    s.w.grade=Q(.973,1.023,1.079,.934);
    s.w.storm.x=.131*throb(s.beat,{18.1,20,24,26,28,31},.271);
    if(j==2){
        du::cloudBank(s,.021+ss(u,.221,0)*.036,217.61,27.41,V(.191,.277,.397),1.);
        s.w.fog=Q(.0031,34,.411,9.4);
        s.b.add(du::bridge(0));
        du::procession(s,s.t-214,0);
        wandering::cloudsOverTown(s,1,1.);
        wandering::flotilla(s,s.t-213,0);
        du::lanternRain(s,V(0,143,135),V(251,264,236),1137,.91,3.7,1.13);
    }else{
        s.w.fog=Q(.0033,24,.344,3.6);
        du::cloudBank(s,.0057,16.93,19.71,V(.031,.111,.153),.941);
        s.b.add(du::bridge(1));
        du::procession(s,s.t-214,0);
        du::bridgeGlow(s,1.49,true);
        wandering::cloudsOverTown(s,0,1.113);
        du::lanternRain(s,V(0,26,-44.367),V(171,34,197),364,.781,3.173,1.16);
        du::embers(s,V(-3.171,7.4,-16),V(51.7,21,117),3141,.033,2.13,1.273,591);
    }
    auto p=line(anchor);
    int n=j==2?4071:1477;
    Murmuration{n,337,.584,j==2?1.116f:.717f,j==2?.553f:.391f,9.137,6,.087,.27,j==2?.17f:1.681f}.build(s,line,moment,anchor+.057,1,.011,.431);
    Murmuration{j==2?811:323,962,.263,.646,.841,5.86,4,.124,.843,j==2?.17f:1.33f}.build(s,line,moment,anchor+.123,1,.01,.371);
    vapor(s,line,moment,6704,j==2?.084:.033,2.813,17271,.09,anchor+.18,.91,.43);
    wisps(s,line,"SpiralSouth",moment,5,j==2?.016:.007,1.64,191,.314);
    s.lamp(p.p+Y*1.143f,0xffb150,7.63,1.74,8.17);
}
inline void throng(Show&s){
    float u=s.u,b=s.beat,q=drift(u);
    auto& line=volley();
    float m=mix(knot(line,3)-.029f,knot(line,7)+.01f,q);
    v3 p=line(m).p;
    v3 eye=path({V(28.46,253.47,196.91),V(67.41,211.41,171.76),V(104.311,171.91,176.271),V(116.61,126.33,201.91),V(54,84.7,231.16),V(-5.9,58.61,211.64),V(-42.36,41.71,162.17)},q);
    auto target=mix(line(m+.041).p,V(-1.361,61.16,-81.73),ss(q,.21,1)*.431);
    auto ahead=line(m+.104).p;
    float roll=39.17*sq(1-q)-16.7*sin(PI*q)+7.131*sin(TAU*q);
    s.look(eye,target,77.47+8.61*q,roll,len(p-eye),.067);
    s.shadow(V(0,63,16),287.713);
    fan(s,2,u,s.t-328,m);
    s.shutter=.39;
    vibration(s,.386,.873);
}
inline void bridgeChase(Show&s){
    float u=s.u,b=s.beat,q=drift(u);
    auto& line=volley();
    float a=knot(line,8),z=knot(line,15);
    auto curve=[&](float v){return line(mix(a,z,v)).p;};
    float m=mix(a,z,q);
    auto k=line(m);
    v3 p=k.p;
    float roll=path({V(11.7,0,0),V(-21.3,0,0),V(-12.91,0,0),V(19.71,0,0),V(9.13,0,0),V(-26.93,0,0),V(-14.81,0,0),V(13.61,0,0)},q).x;
    v3 d=path({V(-6.31,2.77,16.631),V(-5.81,.197,13.467),V(-3.131,-.714,10.843),V(.371,-.341,8.167),V(2.163,.514,5.914),V(2.61,1.131,6.71),V(3.171,1.117,8.713),V(1.17,.711,6.791)},q);
    v3 eye=p+d;
    v3 target=p+k.f*(.047f+.117f*sq(sin(PI*q)))+Y*(.061f+1.21f*ss(q,.41,.0)+.364f*sin(q*7.37));
    s.look(eye,target,74.39+12.31*sin(PI*u),roll,len(eye-p),.016);
    s.shadow(mix(p,O,.33f),61.71);
    fan(s,3,u,s.t-328,m-.063f);
    s.shutter=.371;
    s.near=.133;
    guide(s,curve,q,1.317,s.local*1.07,-roll*.019,s.dur,1.47,true,true);
    vibration(s,.416+.311*throb(b,{24,26,28,31.4}),1.137);
}
}
}
