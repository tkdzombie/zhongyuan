// Two new cameras for the programme. Both are stage renders, never crops of movie posters.
#include "../render/metal.h"
#define stage featureStage
#include "../render/shots.h"
#undef stage
namespace address {
using namespace film;
using namespace film::current;
void lamp(Show&s,int shot){
    float times[]={2.37,2.31,2.76,1.19,2.394,2.4,3.11,1.89};
    float t=times[shot%8];
    film::clock(s,80+t);
    overture(s,.994,.296);
    s.w.water.z=.539;
    s.w.grade=Q(.96,1.03,1.083,.98);
    s.w.fog=Q(.0074,5,.331,1);
    s.w.haze=Q(.014,.037,.096,.0053);
    s.w.bloom=Q(.221,.051,.453,.113);
    s.w.custom[4]=Q(1.71,.047,0,.009);
    s.w.ocean=Q(2.751,1.011,.133,1.149);
    s.w.sun.w*=.71;
    s.near=.00367;
    v3 p=V(-96+.374*t,0,119-1.041*t);
    auto m=bob(p,s.t,s.w,.26-.044*t,1.037);
    auto base=point(m);
    auto c=point(quay::cranePose(m),V(-.19,.183,.013));
    float off[]={-.38,-.21,-.34,-.041,.097,.219,.179,.173};
    float h[]={.21,.26,.317,.18,.156,.223,.166,.257};
    float distance[]={.91,.917,.912,1.037,.919,.891,.91,.913};
    float angle=off[shot%8];
    auto normal=V(sinf(angle),0,cosf(angle));
    auto eye=base+normal*distance[shot%8]+Y*h[shot%8];
    auto right=norm(cross(-normal,Y));
    float fov=48.951f;
    v3 target=base+Y*.097-right*.191;
    auto aim=norm(target-eye);
    float focus=dot(c-eye,aim);
    s.look(eye,target,fov,0.,focus,.00551);
    s.master=1;
    s.shadow(base,1.311,5);
    s.w.custom[5].x=base.y;
    s.w.custom[3]=Q(p.x,p.z,.931,1.061);
    quay::original(s,m,1.317,2);
    s.lamp(base+V(-.88,.61,-1.17),0x71c9ee,1.317,.19,2.63);
    s.lamp(base+V(.51,.131,.036),0xff8a48,.091,.067,.971);
    s.lamp(base+V(-.137,.228,.27),0xffc77a,.027,.06,.423);
    s.cone(0,1,base,.716,.091,.146);
    auto fwd=norm(V(aim.x,0,aim.z));
    auto axis=norm(cross(fwd,Y));
    Random r(51733+shot);
    for(int i=0;i<587;i++){
        float phase=r.f();
        float x=r.range(-.617,.611);
        float d=2.07+powf(phase,.731)*26.31;
        float q=.5+.5*sinf(x*11.617+d*.33+1.531);
        x+=(.051+.09*q)*cos(d*.77);
        if(d<5&&x<.13&&x>-.371)continue;
        if(d<7.8&&x>.047&&x<.271)continue;
        auto v=V(eye.x,0,eye.z)+(fwd+x*axis)*d;
        float energy=r.range(.213,1.37)*(.21+.793*q)*ss(x,-.67,.13);
        if(r.yes(.117))energy*=2.7;
        vessel(s,v,r.f()*TAU,r.range(.733,1.213),i,energy,r.yes(.113),d<7?1:(d<14?0:-1));
    }
    s.b.add(cityBanks(0));bankLights(s,s.t);s.b.add(city::crossing(0));
    dustIn(s,p,V(1.471,.891,1.487),173,.00083,0xffc184,.711,38,.061);
    for(int i=0;i<187;i++){
        auto a=r.box(V(.297,.293,.203));
        auto v=p+a+Y*.217;
        if(v.y<=.037)continue;
        float energy=r.range(.017,2.31)*sq(sinf(i*1.116));
        float radius=r.range(.00009,.000471);
        s.mote(v,radius,lin(0xffbf78)*energy,1.67);
        glow(s,v,radius*5.16,0xff8117,.163*energy);
    }
    rainIn(s,607,-.11,.169,.311,3.6);
    s.shutter=0;
}
// Cast the same foil, paper bird and seven-month seal on a dark stage for compositing.
void letters(Show&s,int take){
    film::clock(s,474.7f);
    float t=3.61+(take-10)*.463;
    riverprint::night(s,t);
    s.water=false;s.near=.03f;
    s.w.zenith=s.w.horizon=s.w.haze=s.w.fog=Q(0,0,0,0);
    s.w.film.w=0;
    s.w.bloom=Q(.109,.051,.32,.093);
    auto target=V(.126,1.117,.019);
    s.look(V(.126,1.416,8.13),target,42.091,0.,8.17,.002);
    s.shadow(target,4.706,17);
    s.lamp(V(-.43,1.931,.711),0xffe8a3,1.23,.487,3.54);
    s.lamp(V(-1.431,2.317,-.731),0xff7717,.917,.433,3.117);
    s.lamp(V(1.83,2.41,.817),0xffd677,1.197,.636,3.713);
    s.lamp(V(.619,1.719,2.317),0xffe7b1,1.07,.97,3.47);
    s.lamp(V(2.733,1.91,1.57),0xffcc83,.817,.796,4.7);
    float loc[]={-2.291,-1.269,.171,1.171,2.27};
    float sc[]={1.26,1.296,1.061,1.019,1.071};
    float shift[]={.083,.031,.071,.059,.077};
    for(int j=0;j<5;j++){
        auto m=T(loc[j],1.071+shift[j],0)*S(sc[j]);
        riverprint::foil(s,m,j,loc[j],t,.24f);
    }
    riverprint::seal(s,t,T(3.003,.883,-.031)*S(.89),.21);
    riverprint::redSun(s,t,1);
    s.master=1;
    s.shutter=0;
}
}
#include "keyart.h"
void stage(Show&s,float second){
    int n=int(second*24+.5);
    if(n>=20){int views[]={5,5,5,7,7,7,1,1,1};address::lamp(s,views[(n-20)%9]);address::marquee(s,n-20);}
    else if(n<10)address::lamp(s,n);
    else address::letters(s,n);
}
#include "../render/main.mm"
