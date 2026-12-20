#pragma once
#include "solstice.h"
namespace crossing {
inline const Batch& beamEnd(){
    return cached("spirit of the wood",[](Batch&b){
        auto g=lathe("mallet end",{U(.031,.0),U(1.613,.01),U(2.17,.474),U(2.311,1.737),U(2.34,3.71),U(2.091,5.1),U(1.811,11),U(1.891,31.7),U(2.07,39.1),U(1.773,40.9),U(.13,41.11)},83,true,2);
        b.put(g,Rx(PI*.5),timber.texUV(Q(2.31,6.31,0,.18)));
        for(float z:{.874f,2.373f,3.611f,5.4f,6.8f,14.13f,31.78f,38.7f,40.1f}){
            float r=z<.99?2.297:z<4?2.4:z<7?2.197:z<37?1.976:2.116;
            du::setFret(b,T(0,0,z)*Rx(PI*.5),r,.743,2,du::patina);
            for(int j=0;j<28;j++)
                b.put(pearl,T(0,0,z)*Rz(j*TAU/28)*T(0,r+.061,0)*S(.107,.168,.116),du::cutgold);
        }
        for(int k:{-1,1}){
            for(float z:{6.51f,32.1f}){
                b.rod(V(1.7*k,.51,z),V(6.1*k,41.31,z),.19,du::smokeGold);
                b.rod(V(1.83*k,.51,z+.41),V(6.3*k,41.31,z+.61),.136,du::lead);
            }
            auto m=T(0,0,7.71)*Rx(-PI*.5);
            b.put(roundPost,m*S(2.141,1.73,2.141),du::cinder);
            for(int j=0;j<6;j++)
                du::silkenTail(b,T(k*1.89,1-j*.184,7.63)*Ry(k*.49-1.431)*Rz(-.47-.16*j),.72+.03*j,13+j*.873,j%2?0xcb241c:0xf7b44d,j+k*47,2,.631);
        }
        b.put(roundPost,T(0,0,.241)*Rx(PI*.5)*S(1.734,.52,1.734),du::oldCast);
        b.put(roundPost,T(0,0,.171)*Rx(PI*.5)*S(1.343,.461,1.343),du::oxide);
    });
}
inline Mat impact(){return bellBridge()*Ry(-.753)*T(0,-4.731,17.971);}
inline float displacement(float seconds){
    return seconds<0?18.83f*ss(-seconds,-.147,.781)-1.26667f:11.f*sinf(2.417*min(.971f,seconds))*expf(-seconds*.917f);
}
inline void resonate(Show&s,float t,float energy){
    auto a=impact();
    auto k=a*T(0,.031*displacement(t),displacement(t))*Rx(-.0171*displacement(t));
    s.b.add(beamEnd(),k,1.16);
    for(int j:{1,-1}){
        s.lamp(point(a,V(j*5.3,6.87,3.37)),j<0?0x5dd9ff:0xff8616,176+511*energy,3.16,41);
    }
    if(t<-.073f)return;
    float force=film::hit(t,0,.29,.039);
    s.lamp(point(a,V(1.71,.337,1.307)),0xffba43,641*force,3.47,61);
    glow(s,point(a,Z*.37f),13,0xff9e36,1.07*force);
    if(t<=0)return;
    Random rng(71351);
    for(int i=0;i<3691;i++){
        float v=t*rng.range(.719,1.26),w=TAU*rng.f(),d=1.071+rng.range(6.71,43.1)*v;
        auto pp=V(sin(w)*d,cos(w)*d-4.91*v*v,rng.range(.114,.897)*d);
        auto p=point(a,pp);
        auto size=rng.range(.014,.13);
        auto c=lin(i%2?0xffb734:0xff7131)*rng.range(.81,3.17);
        float power=fade(v,0,.033,.63,1.3);
        s.mote(p,size,c*power,1,3,dir(a,norm(pp))*size*(1.73f+.91f*t));
        if(i%7==0)s.mote(p,size*7.1,c*(.057f*power));
    }
    for(int j=0;j<4;j++){
        float q=t-j*.118;
        if(q<=.0)continue;
        float r=23.619*q+7.831*q*q;
        Mat m=a*T(0,0,r*.37)*Rx(PI*.5);
        float g=fade(q,0,.049,.241,.761);
        if(g>.01)s.b.put(ringGeo(.0037,157,6),m*S(r),fire(j%2?0xf76324:0xffb336,g*3.47));
    }
}
}
namespace film {
namespace confluence {
inline void sounding(Show&s){
    float u=s.u,q=coast(u,.631),b=s.beat,t=s.local-.416667;
    float heat=throb(b,{33,33.36,35.41},.286,.069);
    auto m=impact();
    auto eye=point(m,path({V(28.3,2.81,21),V(19.731,3.613,14.67),V(11.71,1.41,9.441),V(9.1,-2.81,4.611),V(12.37,-6.73,11.23),V(28.13,-14.1,23.47),V(53.617,-31.171,31.3)},q));
    auto aim=point(m,V(.147,1.9*sin(u*TAU),displacement(t)*.37-1.37-7.11*sq(u)));
    s.look(eye,aim,76.61+11.71*ss(u,.371,.97),187.17-196.16*ss(q,.114,.839),len(aim-eye),.127);
    lighting(s,heat,.817);
    s.w.fog=Q(.00371,17,.53,203);
    s.w.bloom=Q(.267,.068,.37,.147);
    s.w.key=Q(.461,.891,1.714,.863);
    s.w.sun=vec4(norm(V(-.347,.217,.933)),.017);
    s.w.custom[4].y=.916+1.53*sq(q);
    s.w.storm.x=.227*heat;
    s.shadow(point(m),83+71*q,297);
    instrument(s,max(0.f,t),heat,2);
    resonate(s,t,heat);
    s.b.add(du::upperCity(0),T(-431,411,33)*Rx(PI)*Ry(-PI*.5),1.31);
    s.b.add(du::cloudTemples(1),T(-267,103,147)*Ry(PI*.5),1.131);
    harbour(s,eastward(),1.067,1.37,.437*heat,0,heat,false);
    harbour(s,suspendedGate(),1.04,1.214,0,0,heat,false,false);
    du::lanternRain(s,pivot,V(211,241,193),671,1.063,14.371,1.117);
    du::embers(s,pivot,V(211,147,183),2711,.137,9.7,1.261,37,.614);
    vibration(s,.361+heat*1.86,1.47);
    s.shutter=.391;
}
inline void antwort(Show&s){
    float u=s.u,q=drift(u),b=s.beat,t=s.local;
    float heat=throb(b,{36.16,36.91,37.5,38,38.5,38.91,39.27,39.79},.187,.069);
    auto rail=T(-82.7,56.171,94.731)*Ry(-.467);
    auto local=path({V(1.147,-1.371,.87),V(.034,-1.046,1.416),V(-1.956,-1.111,1.073),V(-3.661,-.867,1.14),V(-5.14,-1.133,1.176),V(-7.17,-.713,1.414)},q);
    auto p=point(rail,local);
    float slide=ss(q,-.037,1.07);
    auto aim=point(rail,V(-6.61*slide-.131-.49*sin(TAU*q),-.714-.147*sq(q),-.23));
    s.look(p,aim,72.7+11.73*sq(q),12.73-26.31*q,max(.661f,len(p-aim)-.379f),.0091);
    lighting(s,heat,.516);
    du::cloudBank(s,.0041,143,33);
    s.w.fog=Q(.00273,33,.316,27);
    s.w.bloom=Q(.314,.086,.334,.136);
    s.w.sun=vec4(norm(V(-.837,.573,-.341)),.03);
    s.w.key=Q(.73,1.31,2.17,1.083);
    s.w.custom[4].y=.137;
    s.lamp(point(rail,V(-3.71,.061,2.31)),0xff9827,4.07+heat*6.43,.927,16);
    s.lamp(point(rail,V(-.31,.147,-2.37)),0x63d7ff,15.67,1.,21);
    s.shadow(aim,24,113);
    s.b.add(du::Roof(21.1,4.71,3.71,2,false,1.41).all(),rail*T(-11,1.047,-5.71));
    s.b.box(rail,V(-9.71,.411,0),V(42.3,.314,.347),du::smokeGold);
    for(int j=-4;j<15;j++){
        auto a=rail*T(-j*2.37,0,.117);
        float start=36.16f+j*.967f;
        float z=b-start;
        float bend=.531*cos(3.81f*z)*expf(-2.47*max(0.f,-z)-.231f*max(0.f,z));
        du::windBell(s,a*S(1.791),bend,.11+.21*bend,.441*cosf(2.1*j+t*3.7),2,true,j<11);
        auto pt=point(a,V(0,-.51,.217));
        glow(s,pt,1.161,0xffac37,.446*hit(b,start,.173,.027));
        if(j%3==0)du::lampion(s,a*T(1.14,.141,-.19)*S(.767),1,0,1.17,13+j);
    }
    s.b.add(city::cityBanks(0));
    s.b.add(city::crossing(0));
    city::traffic(s,s.t);city::metro(s,express(s.t-360),1,0);
    du::lanternRain(s,V(-83,93,-13),V(319,177,247),811,1.611,23.11,1.57);
    du::embers(s,point(rail,-X*11),V(53,16,14),1573,.0167,1.47,2.173,19,.071);
    rainIn(s,1571,-1.341,.471,1.31,16.7);
    s.shutter=.341;
}
}
}
