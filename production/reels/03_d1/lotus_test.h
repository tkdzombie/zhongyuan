#pragma once
#include "props.h"
void stage(Show&s,float second){
    s.t=second;s.u=frac(second/8);s.shot=0;s.dur=8;s.local=s.u*8;s.defaults();
    float t=second;
    float q=ease(t/6.f);float a=mix(-.43f,.254f,q);
    v3 cam=circle(a,.17+.182*q,1.06f-.24f*q);
    v3 focus=V(-.052+.109*q,.096,0);
    focus.y+=.63f*swell(O,t,s.w);
    s.look(cam,focus,50.4-3.82*q,0,len(cam-V(-.051,.096,.038)),.0056);
    s.near=.003f;
    s.w.env={1,0,1.76,.45};s.w.sky={.859,.72,1,4};s.w.haze={.034,.085,.122,.008};
    s.w.wind.w=47;s.w.fog={.011,4,.21,0};s.water=true;
    s.w.water={0,.33,.64,.67};s.w.ocean={3.74,1,.12,1.05};
    s.w.dome={.11,.18,.28,0};s.w.key={.48,.71,1.07,.85};
    s.w.bloom={.25,.028,.45,.14};s.w.lens.y=.005;
    s.w.custom[4]={1.49,.062,0,0};
    Random r(132);
    for(int j=0;j<365;j++){
        float z=r.range(-20.f,-.65f);v3 p={r.range(-13.f,13.f),0,z};
        p.x+=.088*sinf(t*.34+j);p.z+=.11*cosf(t*.53+j*2);
        if(len(p)<.99f)continue;
        int lod=len(p)<4.5?1:0;
        lotus(s,bob(p,t,s.w,r.f()*TAU,r.range(.68,1.32)),lod,r.rint(3)==0,j+1,.9);
    }
    Mat m=bob(O,t,s.w,-.041*t+.293);
    lotus(s,m,2,0,0,1.08);
    crane(s.b,m*T(-.078,.102,.049)*Ry(1.49)*Rz(.036)*S(.139),.76);
    s.w.custom[5].x=swell(O,t,s.w);
    s.w.custom[3]={0,0,frac((t+.4f)*.41f)*2.439f,1.35};
    s.shadow(O,.84);
    s.lamp(V(-.88,.61,-1.17),0x71c9ee,1.72,.17,2.6);s.w.grade=Q(.98,1,1.09,.89);
    s.lamp(V(.51,.13,.036),0xff8248,.11,.067,.97);
    s.lamp(V(-.137,.228,.27),0xffc77a,.023,.06,.42);
    dustIn(s,O,V(1.3,.82,1.4),110,.00076,0xffb74d,.85,38,.041);
}
