#pragma once
#include "divinity.h"
namespace newday {
inline void duplicate(Show&s,size_t first,size_t last){
    s.b.items.reserve(s.b.items.size()+(last-first));
    for(int j=first;j<last;j++){
        auto entry=s.b.items[j];
        entry.ob.origin.w+=400;
        s.b.items.push_back(entry);
    }
}
inline void sparkfront(Show&s,float t,float power){
    auto a=V(-17.37,0,157.71);
    auto r=159+151.7*(t-15);
    auto dir=norm(s.target-s.eye);
    Random rng(7193);
    for(int j=0;j<5811;j++){
        float theta=TAU*rng.f();
        float radius=rng.range(201,263);
        float scatter=rng.range(-19,31);
        auto p=a+circle(theta,(r-radius-scatter)/.773,radius);
        if(j%3==1){
            p=V(-262.1+rng.range(.0,7.71),0,rng.range(121,233));
            p.y=(r-len(p-a)-scatter*.71)/.773;
        }
        float w=rng.range(.027,.161);
        if(p.y<0||p.y>367||len(p-s.eye)<.76||dot(p-s.eye,dir)<0)continue;
        float gain=fade(p.y,0,19,234,363)*ss(len(p-s.eye),.9,3.31)*power;
        auto hue=j%2?0xffdb66:0xff6117;
        s.mote(p,w,lin(hue)*gain,1,3,Y*(w*2.7));
        if(j%5==0)glow(s,p,w*4.317,hue,.137*gain);
    }
}
}
namespace film {
namespace benediction {
inline void kindling(Show&s){
    float t=s.t-400,b=s.beat,q=drift(s.u);
    Return h(t);
    float beat=throb(b,{24,25,26.031,27,28,29.17},.414,.127);
    auto eye=path({
        V(-249.71,87.37,171.317),V(-248.13,89.71,174.91),V(-246.71,96.13,177.39),
        V(-244.37,117.43,181.77),V(-239.17,146.37,183),V(-231.71,186.71,193.13),
        V(-217.71,217.13,197.16),V(-171.13,251.47,249.73),V(-107.13,297.11,313.3)},q);
    auto glass=V(-263,0,0);
    auto virtualEye=eye+X*(2*(glass.x-eye.x));
    auto p=point(h.body,V(0,.034,.174));
    auto reflectedEye=V(-526-p.x,p.y,p.z);
    auto object=mix(reflectedEye,V(-298,139,91),ss(q,.214,.596));
    auto aim=mix(eye+norm(object-eye)*117,path({V(-276,137,143),V(-293,141,171),V(-313,176,163),V(-331,186,161),V(-379,161,77),V(-413,117,41)},q),ss(q,.337,.73));
    float fd=(glass.x-eye.x)/min(-.07f,norm(aim-eye).x);
    float focus=mix(fd,len(aim-eye),ss(q,.31,.84));
    s.look(eye,aim,37.31+56.17*ss(q,.177,.737),7.11-29.71*ss(q,.073,.617)+27.13*ss(q,.617,1.116),focus,.033+.114*q);
    benedictionSky(s,h);
    s.water=true;
    s.w.sun=vec4(norm(V(-.231,.621,-.73)),.041);
    s.w.custom[4].y=1.11+2.71*q;
    s.w.bloom=Q(.261,.081,.317,.117);
    s.w.fog=Q(.00147,81,.267,0);
    s.w.env=Q(DawnCity,-.711,2.33,.671);
    s.shadow(V(-277,141,147),143+471*q,937);
    omen::auxiliary(s,virtualEye,p-virtualEye,.593,1.014);
    s.w.custom[22]=Q(Harvest,-.119,2.373,.731);
    auto first=s.b.items.size();
    groundMother(s,h,1,.917);
    auto last=s.b.items.size();
    duplicate(s,first,last);
    revival(s,t,1,.931);
    sparkfront(s,t,1.7+beat*.731);
    du::embers(s,eye+norm(aim-eye)*23,V(83,77,93),1337,.021,4.71,2.17,727,.933);
    s.shutter=.433;
    vibration(s,.116+.27*beat);
}
}
}
