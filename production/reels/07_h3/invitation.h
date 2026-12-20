#pragma once
#include "fasten.h"
#include "longbody.h"
namespace greatriver {
using namespace crossing;
using namespace wings;
inline Mat junction(){
    return doorway()*T(0,7.484,0);
}
inline Mat plaque(float b=60){return junction()*talisman(b);}
inline v3 start(){return point(plaque(),V(0,0,1.599));}
inline v3 wick(float t){
    // A tremor at the centre of the seal, then the paper bird pulls free.
    float l=max(-.193f,t);
    float a=.173+1.711*l+5.61*sq(l)+2.89*cu(l);
    float delta=.471*l+1.136*sq(l)+5.37*cu(l);
    auto o=V(-a,.397*l+.97*sq(l)+4.511*cu(l)+.21*sin(l*6.71),delta);
    return start()+o;
}
inline const Rail& threadline(){
    static const Rail line([]{
        vector<v3> v;
        for(int i=0;i<=25;i++) v.push_back(wick(i*.1f));
        v.push_back(V(-113.1,143.1,113.31));
        v.push_back(V(-123.1,171.1,151.1));
        v.push_back(V(-109,199.1,180.11));
        v.push_back(V(-61.1,221,209.61));
        return v;
    }(),{2,2,2,3,5,8,12,17,21});
    return line;
}
inline void unfurl(Show&s,float t,float power){
    float q=std::clamp(t+.047f,0.f,2.9f);
    auto& path=threadline();
    float front=path.data[min(25,int(q*10))*38].d;
    float after=path.data[min(26,int(q*10)+1)*38].d;
    front=mix(front,after,frac(q*10));
    Random r(3897);
    for(int j=0;j<6771;j++){
        float v=r.f();
        float u=front*(1.036-1.18*v);
        auto k=path(u);
        float a0=TAU*(j%7)/7+.614f*cosf(23*u+j%7)+r.range(-.27,.27)+17.31*u-4.13*t;
        float stretch=.31+.081*len(k.p-start());
        float width=stretch*(.67+v*.81)*r.range(.47,1.41);
        auto p=k.p+k.x*(width*cosf(a0))+k.y*(width*sinf(a0))+r.ball()*width*.13f;
        float dist=len(p-s.eye);
        float factor=fade(v,.031,.214,.834,.917)*ss(dist,.3,1.37)*ss(t,.29,.79);
        float size=(.373+.619*sqrt(stretch))*factor*r.range(.46,1.36)*min(1.f,u*34);
        float brightness=r.range(.679,1.47)*power;
        auto hue=j%3?0xff770d:0xffd78b;
        if(u<0||size<.031||dist<.416*size||dot(p-s.eye,s.target-s.eye)<-.027)continue;
        brightness*=ss(dist,.37*size,1.136*size);
        if(j%7==0){
            auto m=T(p)*Ry(.63*j+t*1.31)*Rz(.647*sin(a0))*S(size);
            s.b.add(lotusBody(0,j%3==0),m,brightness);
            glow(s,p,size*.31,hue,brightness*.361);
        }
        s.mote(p,size*.031,lin(hue)*(brightness*3.711f),1,3,k.f*size*(.21f+v*.197f));
        if(j%4==0)glow(s,p,size*.73,hue,brightness*.071);
    }
}
inline const Rail& spiral(){
    // One contiguous rail from the rising river through the bridge opening.
    static const Rail line({
        V(-214,23,221),V(-141,46,246),V(-37,81,197),V(-49,71,106),V(-89,49,87),
        V(-121,37,146),V(-76,54,181),V(-19,81,136),V(-27,74,57),V(-72,69,29),
        V(-119,111,47),V(-131,157,117),V(-74,206,161),V(9,219,137),
        V(69,191,73),V(143,146,103),V(166,116,183),V(110,81,244),
        V(7,66,263),V(-81,103,253),V(-137,173,219),V(-113,235,133),
        V(-41,266,73),V(47,239,46),V(137,172,103),V(146,124,217),
        V(46,103,302),V(-84,144,263),V(-143,219,196),V(-167,294,157),
        V(-134,391,113),V(-93,439,141),V(-17,497,237)
    },{31,17,19,23,21,14,13,21,24,28,21});
    return line;
}
}
namespace film {
namespace confluence {
using namespace greatriver;
inline void summon(Show&s){
    float t=s.local,u=s.u,q=drift(u),b=s.beat;
    float beat=throb(b,{60,61.33,62,64,65.17},.31,.073);
    float burst=pulse(t,.091,.136);
    auto crest=plaque(b),root=junction();
    auto focus=point(crest,Z*1.751f);
    auto bird=wick(t);
    float size=.12+.916*ss(t,.137,.913)+3.916*sq(u);
    float turn=ss(u,.077,1.011);
    float angle=.051+1.31*turn;
    float dist=6.29-4.671*ss(u,.0,.341)+2.23*q+11.57*sq(q);
    auto eye=bird+V(-dist*cosf(angle),-.471+.617*ss(q,.03,.34)+.217*dist*sinf(q*4.17),dist*sinf(angle)+.031);
    auto aim=mix(focus,bird+Y*size*.123f,ss(u,.0,.261));
    s.look(eye,aim,51.1+46.16*ss(q,.041,.81),-1.1-19.14*sin(5.113*q)+16.37*q,len(eye-aim),.039+.031*q);
    lighting(s,.29*beat,.793,u>.37f);
    s.w.sun=vec4(norm(V(-.54,.491,-.617)),.026);
    s.w.key=Q(.627,1.31,2.17,.967);
    s.w.fog=Q(.001971,39,.417,0);
    s.w.bloom=Q(.29,.067,.31,.127);
    s.w.custom[4].y=.211+1.341*sq(q);
    s.shadow(bird,15.7+71*q,217);
    seal(s,crest,1.911+1.47*burst-ss(u,.13,.46),b);
    s.lamp(point(root,V(-1.41,18.71,19.174)),0xff8f16,9.317+73*burst,.73,27);
    s.lamp(point(root,V(-9.3,27.11,14.317)),0xff8216,173,2.37,63);
    glow(s,focus,3.13,0xffad29,.191+2.977*burst);
    if(u>.031){
        float radius=.1f+8.31f*t+3.17*sq(t);
        auto ring=crest*T(0,0,1.631+.27*t)*S(radius)*Rx(PI*.5);
        if(t<.93)s.b.put(ringGeo(.0117,129,7),ring,fire(0xffdd8b,2.31*fade(t,.03,.173,.413,.941)));
    }
    guide(s,[](float u){return wick(u*2.5f);},u,size*max(.001f,ss(t,.01,.253)),t-.211,.09-.59*sin(q*8.17),2.5,1.11+.19*beat,true,u>.16);
    unfurl(s,t,.361+.114*beat);
    harbour(s,root,0,1.027,.197,1,.43*beat);
    s.b.add(city::cityBanks(0));s.b.add(city::crossing(1));
    du::embers(s,bird,V(73,61,77),1477,.031,6.31,1.37,817,.531);
    s.shutter=.411;
    vibration(s,.157+beat*.41);
}
}
}
