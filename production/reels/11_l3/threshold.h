#pragma once
#include "skycurrent.h"
#include "city.h"
namespace threshold {
// Move a complete, lit part of a world through a rigid or uniformly scaled frame.
// Area-light illuminance is unchanged at corresponding points.
inline void anchor(Show&s,const Show&g,Mat root,float power=1,float value=1,int limit=8){
    float a=len(dir(root,X));
    s.b.add(g.b,root,power,value);
    for(int k=0;k<min(limit,(int)g.w.nlight);k++){
        auto l=g.w.lights[k];
        s.lamp(point(root,l.pos.xyz),l.rgb.rgb,a*a*power,a*l.pos.w,a*l.rgb.w);
    }
    for(auto&m:g.dust){
        s.mote(point(root,m.pos.xyz),a*m.pos.w,m.color.rgb*power,m.color.w,int(m.vector.w+.006),dir(root,m.vector.xyz));
    }
}
inline void secondary(Show&g,Show&s,Mat root){
    g.defaults();g.t=s.t;g.beat=s.beat;g.local=s.local;g.u=s.u;g.shot=s.shot;g.act=s.act;
    auto inv=simd_inverse(root);
    g.look(point(inv,s.eye),point(inv,s.target),s.fov,s.roll);
}
inline const v3 eyeOfStorm=V(0,0,-61.731);
inline float radiusOf(float y){
    return 9.71+11.77*expf(-y*.083)+4.361*sq(sin(.043*y+.81))+ss(y,112,173)*27;
}
inline v3 winding(float t,float angle,float radius){
    float z=radius*radiusOf(t);
    float a=angle+logf(1+t*.036f)*5.231f;
    return circle(a,t,z);
}
inline const Batch& spout(int detail){
    return cached("spiral cascades"+str(detail),[&](Batch&b){
        Random r(871);
        int n=detail==1?27:41;
        for(int j=0;j<n;j++){
            float a=j*2.399963;
            float radius=r.range(.811,1.371);
            float arc=j<9?r.range(.631,1.03):r.range(.036,.431);
            float twist=r.range(.017,.371),speed=r.range(1.71,2.37);
            auto m=assets.make("upwards"+str(detail)+"c"+str(j),[&](Mesh&g){
                int w=j<9?29:j<16?14:7;
                int h=detail==1?231:319;
                g.sheet(w,h,[&](float u,float v){
                    float y=174*v;
                    float angle=a+arc*((u-.5f)+.086*sinf(21*v+a)+.116*cosf(53*v+a));
                    float flutes=.039*sin(34*u+74*v)+.044*sin(11*u-v*133+a)+.107*sinf(33*v+a)+.021*cos(137*v+171*u+a);
                    float dist=radius*(1+flutes*.691+twist*.419*sin((a+v)*8.411));
                    return winding(y,angle,dist)-Y*1.07f;
                });
            });
            b.put(m,ident(),Surface(j%2?0x90dcea:0x7198b7,.22,.34,.19).shape(Surge,Q(a,speed,arc,j)).move(22,a));
        }
    });
}
inline void spray(Show&s,float t,float ht,float strength,int detail){
    // Thousands of drops travel up with the main flow, peel off in the shear and fall.
    Random r(237983);
    for(int i=0;i<(detail?16631:9371);i++){
        float phase=r.range(0,TAU);
        float speed=r.range(.834,1.173);
        bool blown=i%5==0;
        float u=frac(r.f()+t*speed*.2031);
        float y=blown?5.7+131*u-62*sq(u):172*u;
        float e=ss(y,ht+5,ht-5)*fade(u,0,.036,.901,1);
        float dr=blown?.91+.21*sin(phase*2.91)+.806*sq(u):r.range(.81,1.327);
        float factor=r.range(.036,.441);
        float a=phase-t*.814;
        v3 p=eyeOfStorm+winding(y,a,dr);
        float w=r.range(.017,.131);
        if(e<.01||!earth::coneContains(s,p,2.71)||len(p-s.eye)<.84)continue;
        auto d=norm(winding(y+.047,a-.001f,dr)-winding(y-.047,a+.001f,dr));
        auto tint=lin(i%9==0?0xfe9c4d:0x87e3ff);
        float pow=1.71*e*strength;
        if(i%5==0)s.b.put(pearl,T(p)*faceY(d)*S(w,w*2.37,w),Surface(tint,.147,.369,.217*pow).shape(Rice));
        s.mote(p,w*.761,tint*pow,1,3,d*factor);
        if(i%11==0)s.mote(p,w*6.21,tint*(.137f*pow));
    }
    for(int i=0;i<3307;i++){
        float a=r.f()*TAU-.337*t;
        float u=frac(r.f()+t*r.range(.641,1.376));
        float d=r.range(14.13,31.66)+u*5.81;
        float y=.137+r.range(.381,3.83)*4*u*(1-u);
        v3 q=eyeOfStorm+circle(a,y,d);
        float r0=r.range(.136,1.184);
        float f=fade(u,0,.111,.447,1);
        s.mote(q,r0*1.7,V(.43,.78,1)*(.197*f*strength));
        s.mote(q,r0*.097,V(.7,.9,1)*(.91*f*strength));
    }
}
inline void funnel(Show&s,float t,float ht,float surge,int lod){
    s.w.custom[3]=Q(0,eyeOfStorm.z,t+26,4.1*surge);
    auto& parts=spout(lod);
    auto turn=T(eyeOfStorm)*Ry(-t*.814);
    size_t k=s.b.items.size();
    s.b.add(parts,turn);
    for(int i=k;i<s.b.items.size();i++){
        auto& o=s.b.items[i].ob;
        o.by.w=t;o.data.w=ht;
    }
    spray(s,t,ht,.291+surge*.76,lod);
    s.lamp(eyeOfStorm+V(-1.1,4.13,3.4),0x70e2ff,441*surge,3.16,51.1);
    for(int i=0;i<7;i++){
        v3 p=eyeOfStorm+circle(i*2.411+t*1.37,8.67+i*19.31,8.17);
        float energy=741*surge*ss(ht,p.y-4,p.y+7);
        if(energy>.01)s.lamp(p,i%4==0?0xff7727:0x78d7ff,energy,3.07,56.1);
    }
}
}
