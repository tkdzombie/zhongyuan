#pragma once
#include "byrail.h"
namespace again {
constexpr float arrival=13.333333f,grainRelease=13.871f,grainReturn=14.1666667f;
inline v3 backToRice(float t){
    auto end=bowl1+V(.01437,.09316,.0061);
    if(t<arrival){
        auto q=sat((t-10.f)/(arrival-10));
        return path({V(-.111,1.211,-.947),V(-.177,1.166,-.781),V(-.154,1.137,-.627),V(-.067,1.128,-.531),
            V(.034,1.086,-.471),V(.137,1.043,-.393),V(.196,1.014,-.294),V(.191,.987,-.191),
            V(.137,.963,-.129),V(.083,.936,-.117),V(.056,.893,-.144),V(.046,.858,-.161),end},q);
    }
    float d=t-arrival;
    auto land=[&](float a,float duration,float speed){
        float x=d-a;
        return x<0||x>duration?0.f:x*(1-x/duration)*speed;
    };
    float h=land(0,.147,.063)+land(.147,.064,.021);
    return end+V(-.0041*ss(d,0,.269),h-.00176*ss(d,0,.089),-.0011*ss(d,.031,.447));
}
inline float beakAngle(float t){
    return .743+.08*cos(7.291*t)+.033*cos(1.721*t);
}
inline float landingWing(float t){
    float w=ss(t,12.441,13.317);
    float n=max(.0f,t-arrival);
    return mix(wingBeat(t),.86f,w)+.233*exp(-4.37*n)*sin(21.3*n)+w*(.041*sin(3.713*n)+.027*sin(2.63*n));
}
inline Mat nesting(float t){
    // Tangent is unwrapped across the turn to the left. The shoulder crease
    // relaxes as the paper settles onto the surface of the rice.
    float q=sat((t-10.f)/(arrival-10));
    float n=max(0.f,t-arrival);
    auto angle=path({V(2.71,-.13,.09),V(3.033,-.181,.041),V(3.39,-.119,-.177),V(3.83,-.047,-.233),V(3.673,-.203,-.371),V(2.931,-.201,-.337),V(2.34,-.273,-.147),V(1.921,-.119,.214),V(1.563,-.046,.143),V(1.216,-.197,.076),V(1.151,-.013,-.041)},q);
    angle+=V(-.127*ss(n,0,.269)+.011*sin(n*2.13),-.157*expf(-3.4*n)*sinf(15.37*n)-.156*pulse(t,grainRelease,.174),.079*expf(-3.1*n)*sinf(14.81*n));
    return T(backToRice(t))*Ry(angle.x)*Rx(angle.y)*Rz(angle.z)*S(.1164);
}
inline v3 ruby(float t){
    auto wing=nesting(t)*S(-1,1,1)*T(.076,.074,0)*Rz(landingWing(t))*T(-.076,-.074,0);
    return point(wing,V(.3919,.0318,-.004));
}
inline v3 pearlAtBill(float t){
    return point(nesting(t),V(-.003,.317,-.539));
}
inline v3 seed(float t){
    if(t<=grainRelease)return pearlAtBill(t);
    float d=t-grainRelease;
    auto a=pearlAtBill(grainRelease);
    auto finish=bowl1+V(-.0367,.0821,-.0177);
    float travel=grainReturn-grainRelease;
    if(d<=travel){
        float u=d/travel;
        auto p=mix(a,finish,u);
        p.y=mix(a.y,finish.y,u*u);
        return p;
    }
    d-=travel;
    float t0=0;
    float bump=0;
    for(int i=0;i<3;i++){
        float span=.119f*pow(.516,i);
        float v=(d-t0)/span;
        bump+=.0041*pow(.271,i)*sat(4*v*(1.-v));
        t0+=span;
    }
    return finish+V(-.00517*ss(d,0,.214),-.0037*ss(d,0,.197)+bump,.0034*ss(d,.013,.21));
}
inline void answer(Show&s,float t){
    if(t<9.98)return;
    auto root=nesting(t);
    auto breath=landingWing(t);
    float weight=ss(t,10.731,13.471);
    size_t begin=s.b.items.size();
    crane(s.b,root,breath,.043*(1-weight)*cos(7.821*t),true,1,.069);
    size_t end=s.b.items.size();
    for(int h=begin;h<end;h++){
        auto& el=s.b.items[h];el.ob.data.z=-1;
        auto& ob=el.ob;
        auto m=basis(ob.bx.xyz,ob.by.xyz,ob.bz.xyz,ob.origin.xyz);
        auto mesh=assets.all[el.mesh];
        // Shadow-casting rolled edges on the paper; the tiny relief matters
        // at the closest lens distance.
        auto e=assets.make("rice paper fold "+str(el.mesh),[&](Mesh&g){
            for(int j=0;j<mesh->idx.size();j+=3)for(int k=0;k<3;k++){
                auto a=mesh->v[mesh->idx[j+k]].pos.xyz;
                auto b=mesh->v[mesh->idx[j+(k+1)%3]].pos.xyz;
                if(len(a-b)<.037)continue;
                tube(g,11,5,[&](float y){return mix(a,b,y);},.00078);
            }
        });
        s.b.put(e,m,Surface(0xefdabc,.683,.013,.073).map(Paper,.71,.417));
    }
    auto p=seed(t);
    float u=ss(t,grainRelease-.17,grainReturn+.083);
    float a=.066+2.97*ss(t,grainRelease-.09,grainReturn+.193);
    float energy=fade(t,10.13,12.11,grainRelease,grainReturn+.271)+.43*film::hit(t,grainReturn,.149,.073);
    auto grain=T(p)*Ry(.91+1.47*a)*Rx(.136+.719*a)*Rz(1.641+.24*a)*S(.00163,.00397,.00169);
    s.b.put(riceGrain(2),grain,Surface(0xffecb4,.213,.01,.079+energy*1.94).map(Marble,.163,.127).shape(Rice));
    glow(s,p,.0107,0xffb43b,.37*energy);
    s.lamp(p+Y*.0024f,0xff9f26,.00019*energy,.011,.097);
    auto c=point(root);
    for(int j=0;j<81;j++){
        Random r(1713*j+611);
        float dt=t-grainReturn-r.range(-.021,.061);
        if(dt<=.0001||dt>.87)continue;
        float y0=r.range(.031,.161);
        auto x=seed(grainReturn)+V(r.range(-.133,.096)*dt,y0*dt-.137*dt*dt,r.range(-.041,.076)*dt);
        s.mote(x,r.range(.000139,.000479),lin(0xffd781)*fade(dt,.0,.063,.246,.846)*1.93f);
    }
}
inline void keepsake(Show&s,float t){
    // Same seven coral petals, jade centre and gilded stem as the pin in
    // the low silver bun at the mirror.
    auto m=T(-.327,.7536,-.071)*Ry(-.089)*Rz(.027)*Rx(1.395);
    auto wire=Surface(0xeeb165,.196,.811).map(BronzeOx,.217,.341);
    auto coral=Surface(0xd34223,.318,.137).map(Marble,.31,.47);
    auto& b=s.b;
    b.put(roundPost,m*Rz(1.571)*S(.00261,.221,.00261),wire);
    b.put(ball,m*T(-.11,0,0)*S(.00264),wire);
    auto rose=m*T(.107,0,-.001);
    b.put(sph,rose*S(.0071),jade);
    for(int k=0;k<7;k++){
        auto a=rose*Rz(TAU*k/7)*T(.01,0,0);
        b.put(ball,a*S(.008,.0051,.0041),coral);
        b.put(ringGeo(.123,71,11),a*Rx(PI*.5)*S(.0081,.0041,.0051),wire);
    }
    b.put(sph,rose*T(0,0,-.0061)*S(.0047),wire);
    for(int j=0;j<5;j++)b.put(ringGeo(.151,31,7),m*T(.073+j*.0041,0,0)*Rz(1.57)*S(.00311),j%3?coral:wire);
}
}
namespace film {
namespace dawn {
inline void landing(Show&s){
    float t=s.t-440,b=s.beat,q=drift(s.u);
    auto p=backToRice(t);
    auto a=ruby(t);
    auto framing=mix(p+Y*.021f,p+V(-.009,.025,.0),ss(t,12.436,13.33));
    auto aim=mix(framing,seed(t),.516*pulse(t,14.21,.311));
    auto o=path({V(.169,.037,.713),V(.297,.087,.713),V(.157,.083,.611),V(.087,.091,.537),
        V(.019,.107,.474),V(-.073,.093,.414),V(-.119,.076,.373),V(-.153,.071,.343),V(-.153,.057,.314),V(-.139,.053,.289),
        V(-.133,.044,.257),V(-.129,.047,.247),V(-.144,.056,.279)},q);
    auto eye=p+o+V(-.009,.006,.061)*ss(t,12.016,13.281);
    auto focal=mix(mix(p,a,ss(t,11.361,12.731)),seed(t),ss(t,13.331,13.891));
    focal=mix(focal,a,ss(t,14.34,14.961));
    float len0=49.17-7.61*ss(q,.27,.691)+1.331*ss(q,.841,1);
    s.look(eye,aim,len0,-2.91*sin(4.13*q)+1.94,len(eye-focal),.00371-.00289*ss(q,.39,.73));
    lay(s,t,2,false,0);
    keepsake(s,t);
    answer(s,t);
    s.shadow(p,.437+1.37*ss(q,.711,.14),17);
    s.w.custom[4]=Q(1.717,.047+.081*ss(q,.71,.0),0,.0067);
    s.w.fog=Q(.0631,1.41,.214,0);
    s.w.key.w=.839;
    s.lamp(p+V(.047,.091,-.174),0xffb25b,.041,.076,.431);
    s.w.wind.w=3.71;
    s.lamp(p+V(.116,.137,.163),0xffcab2,.021,.113,.791);
    s.shutter=.441;
    microSway(s,.16,.819);
}
inline void paired(Show&s){
    float t=s.t-440,q=drift(s.u);
    auto p=backToRice(t);
    auto a=crop(bowl2);
    auto eye=path({V(-.29,.947,.066),V(-.391,1.126,.134),V(-.447,1.391,.26),V(-.314,1.657,.443),
        V(-.091,1.923,.497),V(.187,2.111,.331),V(.393,2.211,.171),V(.541,2.19,.061)},q);
    auto aim=mix(p+Y*.014f,V(.017,.781,.011),ss(q,.141,.834));
    auto f=mix(p,a,ss(q,.29,.884));
    s.look(eye,aim,47.9+23.13*ss(q,.117,.717),-2.7+7.11*sin(q*4.71),len(f-eye),.0041+.011*sin(PI*q));
    lay(s,t,2,false,ss(q,.09,.761)*.469);
    keepsake(s,t);
    answer(s,t);
    s.w.steamPower.x*=1.31;s.w.steamPower.y*=.061;
    s.shadow(aim,1.937,19);
    s.w.custom[4]=Q(2.117,.117,0,.0081);
    s.w.fog=Q(.0347,1.417,.21,0);
    s.w.key.w=.913;
    microSway(s,.241,.63);
}
}
}
