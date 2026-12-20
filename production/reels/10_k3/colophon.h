#pragma once
#include "mantlepiece.h"
namespace riverprint {
using namespace home;
inline const v3 pivot=V(-.483,1.061,.13);
inline void night(Show&s,float t){
    s.water=true;
    s.near=.011;
    s.w.sun=vec4(norm(V(-.837,.431,.371)),.097);
    s.w.key=Q(2.341,1.57,.827,1.093);
    s.w.dome=Q(.147,.227,.317,0);
    s.w.soil=Q(.137,.047,.013,0);
    s.w.env=Q(Outside,0,1,1);
    s.w.horizon=Q(.0094,.031,.046,0);
    s.w.zenith=Q(.0017,.0071,.013,0);
    s.w.haze=Q(.011,.037,.047,.0173);
    s.w.fog=Q(.037,1.37,.087,0);
    s.w.wind=Q(.173,.121,-.073,31.37);
    s.w.seaColor=Q(.0013,.0037,.007,0);
    s.w.ocean=Q(.96,.541,1.071,.891);
    s.w.water=Q(.271,.419,.557,0);
    s.w.grade=Q(1.023,1,.984,1.173);
    s.w.bloom=Q(.257,.063,.311,.093);
    s.w.film=Q(1,.27,.971,.0051);
    s.w.custom[4]=Q(1.147,.163,0,.016);
    du::cloudBank(s,.0891,.437,.483,V(.036,.071,.087),1.371);
}
inline void nightRays(Show&s,float t,float strength){
    // Small lights in the fog, well behind the cast type.
    s.lamp(V(-3.71,.373,-4.719),0x73b0dd,1.217*strength,1.17,9.41);
    s.lamp(V(4.13,.41,-4.113),0xff5d17,1.341*strength,1.41,9.41);
    Random rng(997);
    for(int k=0;k<97;k++){
        auto p=V(rng.range(-6.7,6.7),rng.range(.03,1.417),rng.range(-15.31,-4.73));
        p.y+=.173*sin(t*.431+k);
        float z=rng.range(.41,1.673);
        auto col=V(.047,.137,.147)*rng.range(.63,1.117);
        s.mote(p+X*(.341*t),z,col,.131*strength,5);
    }
    for(int i=0;i<1731;i++){
        v3 a=rng.box(V(10.71,3.71,4.13))+V(.04,1.41,-1.191);
        float power=rng.range(.011,.477)*(.031+sq(sinf(1.61*t+i)));
        a+=V(.11*t+.271*cos(.797*t+i),.091*t+.116*sin(.941*t+i),.071*cos(t*1.71+i));
        float size=rng.range(.00073,.00371);
        auto alpha=power*ss(len(a-s.eye),.43,1.471)*ss(a.y,0,.111)*strength;
        s.mote(a,size,lin(i%5?0xff9b28:0x51dcff)*alpha);
    }
}
inline void foil(Show&s,Mat m,int j,float x,float t,float strike){
    auto g=sculpt("film"+str(j));
    float sweep=-3.73+1.231*t+.147*t*t;
    float turn=ss(t,.471,2.817);
    float rise=fade(t,.397,2.33,7.67,9.16);
    s.b.put(g,m,Surface(0xf4bb46,.34,.81,.014).shape(GoldLeaf,Q(sweep,j,(.219+1.136*rise+.141*strike),1)));
    // A sparse glow along the leaf edges, and dust swept from the actual
    // surface of each letter by a moving strip light.
    Random r(13163+j*113);
    int n=1631;
    for(int k=0;k<n;k++){
        int id=r.rint(g->v.size());
        auto& v=g->v[id];
        v3 p=point(m,v.pos.xyz);
        auto axis=dir(m,v.normal.xyz);
        if(v.pos.z<.029&&axis.z<.053)continue;
        float age=t-(1.97+.264*p.x+.231*(p.y-1.)+r.range(-.319,.731));
        float sx=r.range(.00073,.00267);
        float peak=r.range(.33,2.83);
        auto col=lin(k%3?0xffad37:0xffed93);
        float a=fade(age,-.031,.096,.531,2.13);
        if(a<.001)continue;
        auto d=V(r.range(.113,.737),r.range(.117,.537),r.range(.073,.243));
        auto off=d*age+V(.033*cos(7.41*t+k),.133*sin(1.77*t+k),.046*sin(3.71*t+k))*age;
        p+=off+axis*.00137f;
        float q=ss(len(p-s.eye),.076,.33);
        s.mote(p,sx,col*(a*peak*q),1,3,d*(.0171+.0171*a));
        if(k%11==1)glow(s,p,sx*6.17,0xff7917,.131*a*q);
    }
}
inline void seal(Show&s,float t,Mat m,float warm){
    auto plaque=Surface(0xc73218,.43,.073,.173).map(Flake,.391,.691).shape(Rice);
    auto gilding=Surface(0xffdc95,.38,.51,.41+.137*warm).map(Rust,.214,.371);
    auto& b=s.b;
    b.put(bevelBox(.089,5),m*S(.211,.531,.031),plaque);
    for(int i:{-1,1}){
        b.box(m,V(.087*i,0,.016),V(.004,.489,.009),gilding);
        b.box(m,V(.0,.241*i,.016),V(.174,.004,.009),gilding);
    }
    for(int i=0;i<3;i++){
        auto p=V(i==1?.011:0,.009+(1-i)*.153,.016);
        b.put(sculpt("sill"+str(i)),m*T(p)*S(.167,.173,.111),gilding);
    }
}
inline void redSun(Show&s,float t,float q){
    auto m=T(pivot)*Ry(-.43*(1-q))*Rx(.017+.081*(1-q));
    Surface lacquer=Surface(0xda1e0b,.311,.193,.267).map(Flake,.316,.613).shape(Rice);
    s.b.put(roundPost,m*Rx(.5*PI)*S(.103,.023,.103),lacquer);
    s.b.put(sph,m*T(0,0,.007)*S(.104,.104,.017),lacquer);
    s.b.put(ringGeo(.019,133,12),m*Rx(.5*PI)*S(.108),gilt);
    auto craneM=m*T(-.003,-.017,.061)*Ry(1.19+.234*ss(t,.03,2.1))*Rz(-.119)*S(.104);
    crane(s.b,craneM,.746+.071*sin(t*4.13),-.019,true,1,.137);
    s.lamp(point(m,V(-.131,.071,.137)),0xffc169,.011,.071,.417);
    auto p=point(m,V(-.036,-.023,.167));
    s.lamp(p,0xff5e13,.0097,.051,.237);
}
inline void titles(Show&s){
    float t=s.local,u=s.u;
    night(s,t);
    float q=.893*ss(t,.117,3.137)+.107*(1-powf(1-u,2));
    float z=.494+6.811*q+.691*u;
    float strike=film::throb(s.beat,{39,42.19},.713,.317);
    auto target=mix(pivot+Y*.014+Z*.047,V(.104,.831,.039),ss(q,.013,.811));
    target.y+=.031*u;
    auto eye=target+V((-.86*sin(q*3.71)-.194)*(1.-q)+.137*(1-u),.037-.073*sin(PI*q)+.331*q,z);
    float fov=44.3+9.11*sinf(q*PI)+6.17*q;
    float fd=len(eye-target);
    s.look(eye,target,fov,5.71*(1.-ss(q,.13,.771)),fd,.00471+.0271*sin(PI*q)+.021*u);
    s.shadow(target,.721+4.431*q,17);
    s.w.custom[4].y=.044+.117*q;
    s.w.custom[3]=Q(-.437,.114,max(.001f,t-2.47f),fade(t,2.47,2.87,5.3,7.33)*.671);
    float push=ss(t,.611,2.61);
    float sweep=-3.73+1.231*t+.147*t*t;
    s.lamp(V(sweep,1.937,.711),0xffcb71,1.41,.47,3.41);
    s.lamp(V(-1.431,2.317,-.731),0xff7917,.917,.433,3.117);
    s.lamp(V(1.83,2.413,-.917),0xffd777,1.197,.63,3.71);
    s.lamp(V(.619,1.719,2.317),0xffe7b1,.937,.917,3.47);
    nightRays(s,t,.741*q);
    s.lamp(V(2.733,1.91,1.57),0xffcc83,.817,.796,4.7);
    Random stars(9713);
    for(int j=0;j<177;j++){
        float z=stars.range(-7.9,-1.73);
        float x=stars.range(-11,11);
        auto p=V(x,.32+.033*cos(t+j),z);
        float size=stars.range(.057,.173);
        float v=stars.range(.19,1.171)*(.31+.369*sq(sin(j*.716+t*1.16)));
        v*=.13+.87*ss(fabs(x),1.47,3.61);
        v*=ss(t,.717,2.871);
        lotus(s,bob(p,s.t,s.w,.173*t+j,size),0,j%4?0:1,j,v);
    }
    for(int j=0;j<51;j++){
        float side=j%2?1:-1;
        auto p=V(side*stars.range(3.33,5.717),.31,stars.range(-4.71,1.337));
        float size=stars.range(.13,.473);
        auto z=bob(p,s.t,s.w,.173*t+j,size);
        lotus(s,z,1,j%3?0:1,j,.371*ss(t,1.71,3.71));
    }

    float loc[]={-2.291,-1.269,.171,1.171,2.27};
    float sc[]={1.26,1.296,1.061,1.019,1.071};
    float shift[]={.083,.031,.071,.059,.077};
    for(int j=0;j<5;j++){
        float wait=.143f*j;
        float done=ss(t,.17+wait,2.931+wait);
        float x=loc[j];
        float d=1.-done;
        auto m=T(x,1.071+shift[j]+.041*d*sinf(x*11.3),-.617*d-.117*abs(x)*d)*Ry(d*x*.253)*Rx(.171*d-.041*d*j)*S(sc[j]);
        foil(s,m,j,x,t,strike);
    }
    seal(s,t,T(3.003,.883,-.031-.93*(1-push))*Ry(.516*(1-push))*S(.89),strike);
    redSun(s,t,q);
    s.master=ss(t,0,.47);
    s.shutter=.51;
}
}
