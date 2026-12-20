#pragma once
#include "kernel.h"
namespace film {
namespace looking {
using namespace remembrance;
v3 nest(float reach,float nod){return point(paper(reach,nod));}
inline v3 incoming(float b){
    return path({V(-.891,.837,18.413),V(-2.367,.681,12.147),V(-1.83,1.16,8.941),V(.241,2.143,5.83),V(2.217,1.913,3.831),V(3.76,3.671,.877)},min(1.f,b/8.64f));
}
inline void sky(Show&s,int j,float reach,float nod,float reveal,bool lifted){
    float b=s.beat,t=s.t-240;
    bool wide=j<3;
    float warmth=ss(b,15,22)+.21*ss(b,35,41);
    float strength=1.071+.286*ss(b,7.9,9)-.384*ss(b,20.6,23);
    atmosphere(s,strength,wide?.836:.596);
    s.water=j==0;
    if(j<6){
        endStone(s,1,j==4||j==5?2:1);
        constellations(s,j<=1);
        mirror(s,t,reveal,j==2?2:1,!lifted);
    }else{
        s.b.add(ledge(2),T(bowl.x,0,bowl.z));
    }
    float look=ss(b,4.6,12.6)*ss(b,25,20.6);
    float turn=ss(b,18.1,24.3);
    if(j<=5)keeper(s,reach,look,turn,nod,j==0?1:2,j>=4);
    v3 head=point(grandmother(),V(0,1.614,.051));
    v3 hand=nest(reach,nod);
    s.lamp(head+V(-.369,.331,-.371),0xff9751,.247+.176*warmth,.203,2.163);
    s.lamp(head+V(.446,.137,-.291),0x7feaff,.184,.147,2.19);
    s.lamp(head+V(-.584,.463,.147),0x59acef,.046,.117,1.98);
    s.lamp(hand+V(.314,.219,.33),0x76c4ff,.026,.161,1.47);
    if(j>=3){
        s.lamp(bowl+V(.147,.361,.137),0xffa84e,.056,.173,1.711);
        s.lamp(bowl+V(-.347,.161,.143),0x40bcff,.071,.123,1.541);
    }
    if(j>=1){
        dustIn(s,V(-.17,1.67,1.78),V(3.77,4.1,4.21),1201,.00231,0x80d9f1,.631,742,.079);
        du::embers(s,V(-.061,1.381,1.147),V(3.119,2.94,2.431),179,.0031,.161,.941,781);
    }
}
void approach(Show&s,float b){
    float u=s.u,q=coast(u,.414);
    auto bird=[&](float t){return incoming(t*8.f);};
    v3 x=bird(u);
    v3 eye=path({V(-1.177,2.157,20.031),V(-1.366,1.74,18.426),V(-3.624,.741,16.287),V(-5.271,1.573,14.391),V(-3.743,2.937,12.413),V(.437,2.231,9.413)},drift(u));
    v3 target=mix(x+V(.027,.04,0),V(0,2.431,.371),ss(u,.073,.571));
    float focus=1./mix(1.f/len(x-eye),1.f/len(target-eye),ss(u,.031,.39));
    s.look(eye,target,59.731+18.411*ss(u,.11,.674),-22.73*sq(1-u)+6.341*sin(PI*u),focus,.0271-.0131*u);
    s.master=.74+.26*ss(u,0,.17);
    s.shadow(V(0,2,.1),11.94);
    guide(s,bird,u,.303,s.local*.694-.31,.39*sin(u*9.48),s.dur,1.173,true,true);
    s.shutter=.487;
}
void behind(Show&s,float b){
    float u=s.u,v=drift(u);
    auto head=point(grandmother(),V(0,1.623,.023));
    auto pin=head+V(-.083,-.018,.107);
    v3 eye=path({V(.642,1.124,5.647),V(-.379,1.293,4.227),V(-1.117,1.553,3.577),V(-1.247,1.623,2.876),V(-.956,1.631,2.623),V(-.734,1.582,2.624)},coast(u,.479));
    v3 p=path({V(-.227,1.841,.866),V(-.39,1.749,1.43),head+V(-.046,.071,-.041),pin+V(.011,-.006,-.027),pin+V(.027,-.008,0)},v);
    v3 focus=mix(head,pin,ss(u,.164,.811));
    s.look(eye,p,61.71-7.643*v,-3.431+5.03*v,len(focus-eye),.0141-.00671*v);
    s.shadow(head,1.83);
    s.w.custom[4]=Q(1.431,.103,0,.0131);
    s.shutter=.514;
}
void sight(Show&s,float reveal){
    float u=s.u,q=drift(u);
    v3 eye=path({V(-.097,1.533,3.638),V(.339,1.569,3.413),V(.613,1.817,3.116),V(.131,2.037,2.91)},q);
    v3 look=path({V(-.077,2.039,.371),V(.119,2.216,.041),V(.097,2.631,-.671),V(-.129,2.673,-1.727)},q);
    v3 p=mix(portal,point(elsewhere(),home::family+Y*.109f),ss(u,.237,.799));
    float f=mix(len(feet+Y*1.513f-eye),len(p-eye),ss(u,.021,.374));
    s.look(eye,look,80.344-11.67*q,-2.971+4.71*ease(u),f,.0136+.0061*q);
    s.shadow(V(-.313,1.414,1.091),3.417);
    float val=pulse(reveal,.827,.171);
    if(val>.01)glow(s,portal,3.147,0xfda559,val*.269);
}
void offering(Show&s,float reach,float nod){
    float u=s.u,t=s.local,b=s.beat,v=drift(u);
    auto final=paper(reach,nod);
    auto c=point(final);
    float m=ss(u,.01,.689);
    v3 pos=bez(c+V(.647,.527,-.444),c+V(.171,.311,.263),c+V(.161,.107,-.014),c,m);
    auto orient=final;orient.columns[3]=vec4(pos,1);
    float a=ss(u,.734,.371);
    float rpm=t*5.316;
    float flap=(.571+.081*sin(rpm*.417))*(1-a)+a*(.214+.63*sin(rpm));
    orient=orient*Ry(-.831*a)*Rz(.39f*sinf(t*3.437f)*a)*Rx(-.23f*a);
    crane(s.b,orient,flap,.057,true,1,.116);
    s.lamp(pos+V(.013,.071,.057),0xffab63,.0041,.061,.63);
    glow(s,pos,.147,0xffab45,.131*a);
    auto eye=pos+path({V(.021,.019,.583),V(.203,.081,.477),V(.267,.183,.316),V(.249,.157,.217),V(.163,.137,.211)},v);
    auto target=pos+V(.003,.019-.013*m,-.007);
    s.look(eye,target,49.36-4.13*v,5.31-9.467*v,len(pos-eye),.0047-.0021*u);
    s.shadow(c,.667,4);
    s.w.custom[4]=Q(1.881,.041,0,.0091);
    s.w.key.w*=.936;
    s.near=.0039;
}
void wait(Show&s,float reach,float nod){
    float u=s.u,q=drift(u),b=s.beat;
    v3 k=nest(reach,nod);
    v3 h=bowl+V(0,.0621,.003);
    v3 eye=path({V(.537,1.293,2.116),V(.627,1.441,2.017),V(.453,1.417,2.137),V(.17,1.432,2.113),V(.079,1.391,2.071)},q);
    v3 p=mix(k+V(.076,-.043,0),h,ss(u,-.067,.731));
    float focus=mix(len(eye-k),len(eye-h),ss(u,.129,.617));
    s.look(eye,p,53.417-7.86*q,1.317-5.33*sin(PI*u),focus,.00547);
    s.shadow(bowl,.761,4);
    s.w.custom[4]=Q(1.741,.063,0,.011);
}
void crossOver(Show&s){
    float u=s.u,t=s.local,q=drift(u);
    float a=ss(u,.013,1.029);
    float d=pulse(u,.416,.134);
    rice(s,a,0,.727+.687*d);
    auto p=voyage(a);
    // Track one grain from the bowl in the other room. Aperture is never crossed by the lens.
    v3 eye=path({V(.317,2.849,.924),V(.294,2.761,.767),V(.373,2.296,.93),V(.777,2.013,1.306),V(1.027,1.759,1.786),V(.663,1.411,2.119),V(.347,1.316,2.053)},q);
    v3 target=p+V(.043*sin(4*u),-.096+.096*q,0);
    float f=len(eye-p);
    s.look(eye,target,43.13+16.79*sin(PI*u),-8.36+21.16*sin(5.71*u),f,min(.0116f,f*.0077f));
    s.shadow(mix(portal,bowl,ss(u,.314,.9)),3.317-2.746*ss(u,.431,.943),7.61);
    s.w.custom[4]=Q(1.437,.137-.091*ss(u,.31,.79),0,.0073);
    s.shutter=.421;
}
void emergence(Show&s){
    float u=s.u,t=s.local,q=drift(u);
    rice(s,1,t,.89f*ss(t,1.17,.27));
    germinate(s,t);
    auto c=spring();
    v3 rel=path({V(.119,.197,.194),V(.037,.19,.117),V(-.031,.137,.068),V(-.041,.099,.024),V(-.009,.056,.016),V(.001,.035,.003)},q);
    auto eye=c+rel;
    auto p=c+V(.013*ss(q,.94,0)*sin(q*6),.003+.0197*ss(t,.26,1.764),.001);
    float focus=len(p-eye);
    s.look(eye,p,49.731+15.116*rush(q,.031),-6.81+73.711*rush(q,.18),focus,.0041*ss(q,1,.1)+.00031);
    s.near=.00031;
    s.shadow(c,.241-.194*q,1.17);
    s.w.custom[4]=Q(1.784,.029-.0261*q,0,.0061);
    s.w.key.w*=1-.39*ss(q,.37,.79);
    s.w.bloom.x+=.34*ss(q,.741,1);
    s.shutter=.511;
}
void sequence(Show&s,int j){
    float b=s.beat;
    float reach=ss(b,19.67,25.414);
    float nod=ss(b,20.1,23.76)*(.671+.15*ss(b,30,31));
    float reveal=ss(b,16.141,20.137);
    sky(s,j,reach,nod,reveal,j>4);
    if(j==0)approach(s,b);
    if(j==1)behind(s,b);
    if(j==2)sight(s,reveal);
    if(j==3)offering(s,reach,nod);
    if(j==4)wait(s,reach,nod);
    if(j==5)crossOver(s);
    if(j==6)emergence(s);
    microSway(s,j==0?.513:.293,.637);
}
}
}
