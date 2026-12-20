#pragma once
#include "landfall.h"
namespace film {
namespace migration {
inline void thunderhead(Show&s){
    float u=s.u,q=rush(u,.419),t=s.local,b=s.beat;
    auto base=drumFrame();
    float k=b-72;
    float accent=throb(k,{2,3,4,5.5,6,7,7.5},.191,.093);
    v3 eye=point(base,path({V(-.96,-.314,3.219),V(-.791,.953,4.47),V(.396,1.683,5.714),V(4.114,4.71,8.116),V(9.771,7.311,9.631),V(11.714,8.671,13.23),V(14.13,5.71,13.71),V(16.176,-.061,11.36),V(15.217,-9.16,9.313)},q));
    v3 strike=point(base,path({V(.014,-.113,.181),V(.164,.039,.131),V(-.36,.011,-.041),V(.371,.23,.417),V(3.17,-.631,.43),V(10.711,-4.31,1.37),V(13.31,-12.37,3.7),V(16.47,-19.11,9.671)},q));
    s.look(eye,strike,74.4+18.3*sin(u*PI*.84),23.71-46.6*sin(5.41*q)+9.7*q,len(eye-strike),.0431);
    sundering(s,.97,1.17,.231);
    s.w.sun=vec4(norm(V(.41,.49,.677)),.027);
    s.w.key=Q(.324,.71,1.14,.931+.16*accent);
    s.w.storm.x=.217*accent;
    s.w.custom[4].y=.661+2.71*q;
    s.shadow(mix(point(base),strike,.74f),43+137*q,287);
    du::drumAction(s,base,k,1.317);
    s.lamp(point(base,V(-2.13,.161,1.331)),0x8fe9ff,153+417*accent,2.84,49);
    s.lamp(point(base,V(2.171,.273,2.741)),0xff692a,96+86*accent,1.71,54);
    for(int j:{-1,1}){
        auto p=point(base,V(j*3.17,.151,1.43));
        auto a=point(base,V(j*4.16,8.11,2.771));
        float light=throb(k,{2.031,4.,6.,7.5},.147,.047);
        if(light>.037)bolt(s,a,p,1792+j,light,.041,0x9fdaff,6);
        du::invocation(s.b,base*T(j*4.77,4.1,-1.347),2.41,9.631,j==1?2:0,877+j,2,1.49);
        du::lampion(s,base*T(j*3.67,2.837,-1.611),2,1,.93,71+j);
    }
    harbour(s,doorway(),.94+.096*ss(q,0,.4),1.14,.417*accent,1,.74*accent,true,false);
    bystanders(s,1,t-3,accent);
    du::embers(s,point(base,Z*2.73f),V(67,73,89),3173,.054,6.31,2.117,416,.49);
    rainIn(s,2581,-1.7,.421,1.37,23.1);
    vibration(s,accent*1.517+.13,1.037);
    s.shutter=.413;
}
inline void sequence(Show&s,int j){
    switch(j){
    case 0:robeFlight(s);break;
    case 1:liftBird(s);break;
    case 2:throng(s);break;
    case 3:bridgeChase(s);break;
    case 4:towpath(s);break;
    case 5:climb(s);break;
    case 6:ascent(s);break;
    case 7:glassCanyon(s);break;
    case 8:landfall(s);break;
    case 9:keeper(s);break;
    case 10:thunderhead(s);break;
    }
}
}
}
