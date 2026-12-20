#pragma once
#include "tenthousand.h"
namespace newday {
// A second co-located frustum actually looks through the windows into the
// first two carriages. Keep that interior sealed off from the shadow atlas.
inline void sleepers(Show&s,float x,float q,bool suburb=false){
    auto reveal=suburb?ss(q,.164,.32):fade(q,.317,.441,.747,.874);
    if(reveal<.003)return;
    auto& b=s.b;
    const Mat route=T(0,-2.277,-32.1)*Ry(-.194);
    const auto m=suburb?route*T(x-10.14,0,0):T(x-10.14,37.345,2.72);
    auto steel=Surface(0x4c6871,.29,.53,.167);
    auto grip=Surface(0xe69214,.44,.16,.27);
    auto screen=fire(0xb1e2f9,1.73);
    auto glow=fire(0xe8ffff,4.07);
    auto vinyl=Surface(0x59919e,.326,.22,.119);
    auto cuff=Surface(0x596970,.47,.29,.21);
    // Replace the door inserts for the close pass only.
    for(auto &item:b.items){
        auto &ob=item.ob;
        bool door=suburb?fabs(ob.origin.y-.253)<.002 && abs(len(ob.bx.xyz)-.63)<.01:
            fabs(ob.origin.z-4.374)<.003 && fabs(ob.origin.y-39.875)<.002;
        if(door && int(ob.origin.w)==Emitter){
            ob.origin.w=TrainGlass;
            ob.data=Q(.497,.497,1,1);
            ob.tint.xyz=lin(0x072032);
            ob.param=Q(.176,.33,1.63,0);
        }
    }
    auto begin=b.items.size();
    auto axis=norm(s.target-s.eye);
    axis=norm(V(axis.x*.841,.079,min(-.318f,axis.z)));
    omen::auxiliary(s,s.eye,axis,1.617,1.017);
    if(suburb){
        omen::auxiliary(s,s.eye,dir(route,-Z),1.619,.923);
        s.w.custom[29].x=reveal;
        s.w.custom[29].y=-711;
    }else s.w.custom[29]=Q(reveal,x,0,0);
    b.box(m,V(-9.37,3.497,0),V(36.74,.063,2.78),fire(0x9bc1c9,.977));
    b.box(m,V(-9.37,2.18,-1.414),V(36.74,2.69,.084),fire(0x668389,.764));
    b.box(m,V(-9.37,.938,0),V(36.74,.047,2.78),vinyl);
    b.box(m,V(8.766,2.32,0),V(.131,2.85,2.78),fire(0x809491,.67));
    for(int j=-29;j<=8;j++){
        b.box(m,V(j+.477,2.41,-1.359),V(.872,1.341,.06),j%5?fire(0x8db3bc,.771):fire(0xffc783,.861));
        b.box(m,V(j+.477,3.04,-1.287),V(.912,.076,.04),j%3?steel:grip);
        for(int k:{-1,1}){
            b.box(m,V(j+.474,3.413,k*.817),V(.947,.034,.173),glow);
            if(j%3==1)b.rod(point(m,V(j,1.017,k*.464)),point(m,V(j,3.391,k*.464)),.018,steel);
            b.box(m,V(j+.491,1.391,k*1.164),V(1,.117,.463),vinyl);
            b.box(m,V(j+.491,1.631,k*1.32),V(1,.49,.083),cuff);
        }
    }
    for(int k:{-1,1}){
        b.rod(point(m,V(-27,3.171,k*.474)),point(m,V(8.73,3.171,k*.474)),.019,steel);
        for(int i=-34;i<20;i++){
            auto r=m*T(i*.437,3.171,k*.474)*Rx(.079*sin(3.11*q+i*.157));
            b.box(r,V(0,-.076,0),V(.041,.171,.022),cuff);
            for(int a:{-1,1})b.rod(point(r,V(0,-.134,0)),point(r,V(.063*a,-.242,0)),.011,grip,pin);
            b.box(r,V(0,-.239,0),V(.137,.022,.023),grip);
        }
    }
    for(int j=-18;j<10;j++){
        Random rng(91731+j*779);
        if(j==5||j==-3)continue;
        bool lady=j%3!=1;
        bool phone=j%4==1||j%4==0;
        bool sundown=(j==7);
        float z=(j%3==2)?.719:rng.range(-.571,.487);
        float yaw=j%2?1.137:-1.731;
        if(j==7)yaw=-1.27;
        float f=rng.range(.983,1.076);
        auto root=m*T(.813*j+.171,.97,z)*Ry(yaw)*S(f);
        folk::Actor a{lady?folk::Visitor:folk::Courier,!suburb&&j>=3&&j<=8?2:1,171+j};
        a.lean=.031+phone*.071+.017*cos(s.t*2.34+j);
        a.yaw=sundown?1.11*ss(q,.477,.719):rng.range(-.273,.197);
        a.nod=phone?.49:(sundown?-.133:.121);
        if(phone){
            a.reach[0]=V(-.031,1.296,.374);a.reach[1]=V(.076,1.267,.327);
            auto pos=root*T(-.017,1.349,.364)*Rx(-.619);
            b.put(bevelBox(.113,2),pos*S(.084,.153,.015),folk::cowl);
            b.box(pos,V(0,0,-.009),V(.073,.138,.004),screen);
        }
        folk::walk(s,root,a);
    }
    for(int j=-13;j<=7;j+=4)s.lamp(point(m,V(j,3.34,.381)),0xb9ecff,1.04,.811,4.37);
    if(suburb){
        Batch span;
        span.items.assign(b.items.begin()+begin,b.items.end());
        for(int j=1;j<=2;j++)b.add(span,T(dir(route,-39.7f*j*X)));
    }
    omen::channel(s,begin,4);
}
}
