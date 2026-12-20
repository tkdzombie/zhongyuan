#pragma once
#include "nostalgia.h"
namespace remembrance {
inline void atmosphere(Show&s,float exposure=1,float haze=1){
    s.water=true;s.w.water=Q(-.437,.36,.414,.04);
    s.w.ocean=Q(.71,.97,.137,.611);s.w.seaColor=Q(.003,.013,.027,1);
    s.w.env=Q(0,0,1,1);
    s.w.horizon=Q(.024,.079,.119,0);s.w.zenith=Q(.0017,.005,.013,0);
    s.w.sun=vec4(norm(V(-.473,.477,-.791)),.013);
    s.w.key=Q(.37,.711,1.191,exposure);
    s.w.dome=Q(.087,.161,.211,0);s.w.soil=Q(.046,.033,.046,0);
    s.w.haze=Q(.011,.041,.079,.011*haze);
    s.w.fog=Q(.017*haze,4.961,.477,0);
    s.w.wind=Q(.311,.041,-.161,233);
    s.w.grade=Q(.947,1.017,1.044,.936);
    s.w.film=Q(1,.294,1.11,.009);
    s.w.bloom=Q(.235,.081,.26,.113);
    s.w.custom[4]=Q(1.611,.261,0,.009);
    s.shadow(V(0,2,1.64),7.173);
    s.near=.0091;
}
}
namespace remembrance {
const Batch& stand(){
    return cached("tablet supports",[](Batch&b){
        // Double-cantilevered bronze yoke, bell ropes, suspended seal.
        for(int k:{-1,1}){
            Mat m=T(3.761*k,0,-1.47);
            b.put(cylinder,m*T(0,3.413,0)*S(.071,6.841,.071),du::patina);
            for(float y:{.41f,1.761f,3.721f,5.963f,6.133f,6.710f})b.put(cylinder,m*T(0,y,0)*S(.094,.087,.094),mossGold);
            b.put(sph,m*T(0,6.841,0)*S(.094,.211,.094),du::gilt);
            for(int j=0;j<2;j++){
                wire(b,"crows"+str(j),T(0,6.79,-1.47)*S(k,1,1),{V(0,.221*j,0),V(1.84,-.39+.14*j,0),V(3.,-.53+.091*j,0),V(3.77,-.519+.12*j,0),V(4.236,-.337+.16*j,0)},.0277,mossGold,51,7);
            }
            b.rod(V(.91*k,6.77,-1.47),V(.89*k,6.81,.17),.049,du::umber);
            b.rod(V(.91*k,6.77,-1.47),V(.87*k,7.491,-1.47),.038,mossGold);
            b.put(ringGeo(.113,49,7),T(.878*k,7.404,-1.47)*Rx(1.571)*S(.123),du::gilt);
            b.put(ringGeo(.117,53,7),T(3.758*k,5.17,-1.47)*Rx(1.571)*S(.23),du::patina);
            for(int i=0;i<12;i++){
                float t=i/12.f;
                b.put(ball,T(k*(3.741-2.84*t),6.126+.631*sq(t),-1.467)*S(.031),candlelight);
            }
            b.box(m,V(0,2.511,0),V(.156,3.471,.163),du::trim(.31,5.17));
        }
        b.box(V(0,7.243,-.171),V(3.341,.126,.817),du::ink);
        b.box(V(0,7.317,-.167),V(3.611,.073,.87),du::keyfret);
        b.box(V(0,7.333,-.121),V(3.693,.03,.933),mossGold);
        b.put(cylinder,T(0,7.413,-.07)*Rz(1.57)*S(.086,3.661,.086),du::patina);
    });
}
void pendulum(Batch&b,Mat m,int variant,int detail,float power){
    auto root=m*Ry(.217*sin(variant));
    // Narrow hanging prayer lamps with copper feet and brush marks.
    b.box(root,V(0,0,0),V(.293,.821,.279),Surface(0xffd595,.347,.081,power).map(Paper,.681,1.26).shape(Lantern));
    auto slip=Surface(0xffe1ad,.63,.056,.913*power).map(Ward,.907,.621);
    b.put(plane,root*T(0,0,.143)*S(.229,.691,1),slip);
    for(int k:{-1,1}){
        b.box(root,V(0,k*.418,0),V(.386,.074,.371),du::oxide);
        if(detail){
            b.box(root,V(0,k*.384,0),V(.331,.029,.321),du::gilt);
            for(int j:{-1,1})b.box(root,V(k*.14,0,.136*j),V(.026,.819,.027),du::umber);
        }
    }
    if(detail){
        b.put(ringGeo(.111,18,5),root*T(0,.491,0)*Rx(1.57)*S(.061),brass);
        b.put(pearl,root*T(0,-.481,0)*S(.043,.083,.047),court::hotCopper);
        b.put(plane,root*T(0,-.821,0)*S(.094,.621,.381),Surface(0xff3918,.49,.021,.061).map(Damask,.81,.471).move(7,variant).shape(Banner,Q(.533,1.76,.13,0)));
    }
}
const Batch& shadows(int lod){
    return cached("spires yidu"+str(lod),[&](Batch&b){
        Random r(1933);
        for(int i=0;i<197;i++){
            float a=r.range(0,TAU),h=r.range(3,46),d=r.range(27,146);
            if(abs(cos(a))>.89&&d<76)continue;
            Mat m=T(circle(a,-.81,d))*Ry(a+.71);
            float w=r.range(.116,1.61);
            b.box(m,V(0,.5*h,0),V(w,h,w*.841),basalt.texUV(Q(1.1,14.3,0,0)));
            b.box(m,V(0,h,0),V(w*1.164,.13,w*1.3),mossGold);
            b.box(m,V(0,h+.64*w,0),V(.087,w*1.641,.071),du::oxide);
            if(w>.471){
                auto face=m*Ry(PI-.719);
                b.put(plane,face*T(0,h*.79,w*.558)*S(.691*w,h*.316,1),du::scroll(.341,.81,.141));
                for(float q:{.33f,.81f,.933f})b.box(m,V(0,h*q,0),V(w*1.071,.061,w),du::patina);
            }
            if(lod&&r.yes(.33)){
                du::invocation(b,m*T(.16,h*.743,1.31),.71*w,4.217*w,4,i,1,.621);
            }
        }
        // Characteristic striated peaks behind the sea of incense.
        for(int i=0;i<49;i++){
            float a=i*2.437,d=r.range(99,257);
            float h=r.range(21,104),w=r.range(11,43);
            du::crag(b,T(circle(a,-6,d))*Ry(a)*S(w,h,w*1.21),i%5,lod?1:0,false,.641);
        }
    });
}
void constellations(Show&s,int lod,float energy=1){
    // Amphitheatre of lamps. The central path through the reflection is kept open.
    s.b.add(shadows(lod));
    s.b.add(stand());
    du::cloudBank(s,.091,-.399,1.23,V(.034,.109,.144),.71);
    s.w.custom[2].x=.731;
    city::moon(s,-.711,.231,.084,0xb9dae7,1.414);
    Random r(3834);
    float t=s.t-240;
    for(int i=0;i<(lod?431:257);i++){
        float a=r.range(.137,TAU);
        float d=r.range(13.1,83);
        if(d<32&&cos(a)>.4 && abs(sin(a))<.53)continue;
        float phase=r.f()*TAU;
        float base=r.range(.19,21.47);
        float wind=sin(t*.527+phase);
        float sc=r.range(.581,1.513);
        v3 p=circle(a,base+.231*wind,d);
        float width=.21*sc;
        auto m=T(p)*Ry(a+PI-.217+wind*.313)*Rz(.067*wind)*Rx(.13*sin(t*.317+phase))*S(sc);
        float strength=r.range(.21,1.43)*energy*flutter(t*.31,phase);
        pendulum(s.b,m,i,d<29&&lod,1.387*strength);
        s.b.rod(point(m,Y*.44f),p+V(.117,37,.137),.014*sc,du::vermilion,pin);
        glow(s,p,.89*sc,0xffab47,.337*strength);
        glow(s,p,2.67*sc,0xff5519,.126*strength);
    }
    for(int i=0;i<5;i++){
        float d=8+2.391*i;
        Mat m=T(i%2?d:-d,9.847+i*.617,-(4.317+i*2.417));
        du::invocation(s.b,m,1.473,9.731+i*.71,i%2?0:4,25+i,1,.583);
    }
    for(int k:{-1,1}){
        s.lamp(V(4.16*k,5.93,-1.043),0xff9643,4.137,.694,11.77);
        s.lamp(V(4.016*k,1.466,.821),0x3d98e1,.716,.394,3.917);
    }
    for(int i=0;i<(lod?8271:3421);i++){
        float a=r.f()*TAU,d=r.range(8.1,91.7),v=r.range(.061,.417);
        float power=r.range(.189,3.344)*energy;
        v3 p=circle(a+.0027*t*sin(a*1.39),-.29+36.7*frac(r.f()+t*v/36.7),d);
        float q=r.range(.009,.061)*(.7+.3*cos(4.31*t+a*711));
        s.mote(p,q,lin(i%5?0xffd389:0x79ccff)*power);
    }
}
}
