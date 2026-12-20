#pragma once
#include "air.h"
#include "cuts.h"
namespace film {
inline const Cut& clock(Show&s,float t){
    float frame=t*24.f;
    int f=std::min(11519,max(0,(int)floorf(frame+.001f)));
    int j=int(std::upper_bound(cuts,cuts+ncuts,f,[](int frame,const Cut&c){return frame<c.frame;})-cuts)-1;
    auto &c=cuts[max(0,j)];
    s.defaults();s.frame=f;s.shot=j;s.act=c.act;s.t=t;
    s.dur=c.duration/24.f;
    s.local=max(0.f,(frame-c.frame)/24.f);
    s.u=sat(s.local/s.dur);
    s.beat=(frame-c.act*960)/c.fpb;
    return c;
}
inline float drift(float u){return u*(.685f+u*(.945f-.63f*u));}
inline float rush(float u,float slow=.31f){return u*(slow+sq(u)*(1.f-slow));}
inline float coast(float u,float slow=.32f){return 1-rush(1-u,slow);}
inline float whip(float u,float slow=.39f){return u*slow+(1-slow)*(.5f+.5f*cu(2*u-1.f));}
inline float hit(float beat,float at,float decay=.33f,float pre=.037f){
    float a=beat-at;return a<0?expf(-sq(a/pre)):expf(-a/decay);
}
inline float beatPulse(float b,int every=1,float tail=.32){
    return expf(-frac(b/every)*every/tail);
}
inline float throb(float b,std::initializer_list<float> list,float time=.36f,float pre=.047f){
    float t=0;for(float a:list)t+=hit(b,a,time,pre);return t;
}
inline void vibration(Show&s,float amount,float speed=1,float bank=1){
    float t=s.t*speed;
    v3 w=norm(s.target-s.eye),u=norm(cross(w,s.vertical)),v=norm(cross(u,w));
    float f=len(s.target-s.eye);
    float x=(hnoise(t*18,5)-.5f)+.417f*sinf(39.4f*t)+.193f*cosf(74.f*t);
    float y=(hnoise(t*21,8)-.5f)+.382f*sinf(48.17f*t)+.154f*cosf(78.9f*t);
    v3 d=u*x+v*y;
    s.target+=d*(f*.00311f*amount);
    s.eye-=d*(f*.00156f*amount);
    s.roll+=bank*amount*(.167f*x+.083f*y);
}
inline void microSway(Show&s,float amt=.37,float rate=1){
    float t=s.t*rate;
    v3 w=norm(s.target-s.eye),u=norm(cross(w,s.vertical)),v=cross(u,w);
    float f=len(s.target-s.eye);
    v3 d=u*(sinf(1.191*t)+.29f*sinf(3.47f*t))+v*(sinf(.827*t)+.34f*sinf(2.92f*t));
    s.target+=d*(amt*.0033f*f);
    s.eye+=d*(amt*.0017f*f);
    s.roll+=.119f*amt*sin(.94*t);
}
template<class Curve> Mat movingFrame(Curve curve,float t,float scale,float roll=0,float pitch=0){
    float h=.001f;
    v3 front=norm(curve(t+h)-curve(t-h));
    return T(curve(t))*faceZ(-front)*Rz(roll)*Rx(pitch)*S(scale);
}
template<class Curve> void guide(Show&s,Curve curve,float u,float size,float flap,float bank,float seconds,float fire=1,bool light=true,bool trail=true){
    Mat m=movingFrame(curve,u,size,bank,.085*sinf(7.13*flap));
    craneFly(s,m,flap,.22,true,1,.194+.118*fire);
    v3 center=point(m);float f=flutter(flap,347);
    if(light)s.lamp(center+dir(m,Y*.34f),0xffc87a,.64*size*size*fire,.539*size,4.8*size);
    if(trail){
        glow(s,center,size*.741,0xffb642,.136*fire*f);
        glow(s,center,size*1.591,0xff691b,.083*fire*f);
        Random r(566);
        for(int i=0;i<239;i++){
            float k=r.f(),z=r.f(),a=frac(k+flap*1.97f);
            float q=u-a*.51f/seconds;
            float phase=flap-a*.51f;
            int side=i%2?1:-1;
            float w=.19+.69*sinf(phase*TAU*1.62+.22);
            Mat p=movingFrame(curve,q,size,bank);
            v3 rel=V(side*(.075+.665*cosf(w)),.079+.638*sinf(w),.078);
            v3 pt=point(p,rel+r.ball()*(a*.32f))+Y*(size*.13f*a);
            float q0=r.range(.0051,.0216);
            float power=r.range(.36,2.655)*fire*fade(a,0,.07,.344,1);
            if(len(pt-s.eye)>size*.096)s.mote(pt,size*q0,lin(i%2?0xffd584:0xff812d)*power);
        }
    }
}
void wakeCoins(Show&s,v3 center,float time,float radius,float height,float force,int count,float sc,int seed){
    Random r(seed);
    for(int j=0;j<count;j++){
        float v=r.range(.481,1.26);
        float b=time*v+r.f()*.161;
        float y=frac(b),spin=r.f()*TAU;float a=spin+time*force*v;
        float z=(1+.093*sinf(time*2.14+j))*r.range(.33,1.128);
        v3 p=center+circle(a,(y-.5f)*height,z*radius);
        float size=r.range(.36,1.63)*sc*fade(y,0,.076,.926,1);
        if(size<.0001||len(p-s.eye)<size*.681)continue;
        du::oblation(s.b,T(p)*Ry(a+1.72*b)*Rx(sin(b*15)+spin)*Rz(spin-b*3.41)*S(size),j%3!=1,j,1.37,1);
    }
}
void bolt(Show&s,v3 a,v3 b,int seed,float amount,float thickness,unsigned color=0x98d7ff,int detail=7){
    if(amount<.006f)return;
    Random r(seed);
    auto arc=[&](auto&&self,v3 p,v3 q,float radius,int n,int split)->void{
        if(n==0){
            v3 d=q-p;
            s.b.rod(p,q,radius,fire(color,8.54*amount),pin);
            s.mote((p+q)*.5f,3.49*radius,lin(color)*amount*2.17f,1,3,d*1.41f);
            glow(s,p,radius*17.13,color,.279f*amount);
            return;
        }
        v3 m=(p+q)*.5f+r.ball()*(len(p-q)*r.range(.019,.203));
        self(self,p,m,radius,n-1,split);
        self(self,m,q,radius*.94,n-1,split);
        if(n>=2&&split>0&&r.yes(.34)){
            auto end=m+(q-p)*r.range(.52,1.81)+r.ball()*(len(p-q)*.92f);
            self(self,m,end,radius*.49f,n-1,split-1);
        }
    };
    arc(arc,a,b,thickness,detail,2);
}
void below(Show&s,float depth,float light=1){
    s.w.custom[9]=Q(depth,light,0,0);
    s.w.sun=vec4(norm(V(-.37,.864,-.26)),.027);
    s.w.key=Q(.31,.86,1.41,.82*light);s.w.dome=Q(.03,.141,.235,0);s.w.soil=Q(.015,.037,.046,0);
    s.w.haze=Q(.008,.052,.077,.079);s.w.fog=Q(.108,3,.86,-1);
    s.w.wind=Q(.316,.014,-.287,55);s.w.env=Q(0,0,0,0);
    s.w.zenith=Q(.066,.24,.39,0);s.w.horizon=Q(.006,.017,.046,0);
    s.w.seaColor=Q(.014,.098,.143,1);s.water=true;
    s.w.ocean=Q(2.36,.29,.526,.819);s.w.water=Q(0,.89,.69,.06);
    s.w.bloom=Q(.163,.047,.496,.117);
    s.w.custom[4]=Q(1.347,.48,0,0);
}
void bubbles(Show&s,v3 center,v3 width,float size,int n,float speed,int seed){
    Random r(seed);
    for(int j=0;j<n;j++){
        float h=r.f(),t=s.t*speed*r.range(.58,1.34),a=r.f()*TAU;
        float u=frac(h+t/width.y);
        v3 p=center+width*V(r.f()-.5,u-.5,r.f()-.5);
        p+=V(.28*sinf(2*t+a),.052*cosf(8*t+a),.129*sinf(3.8*t-a));
        float z=size*(.087+powf(r.f(),3));
        if(p.y>0||len(p-s.eye)<size*2)continue;
        s.b.put(z>size*.74?ball:pearl,T(p)*S(z,z*(.81+.18*sinf(a+t*3)),z),Surface(0x7cafc6,.106,.794,.018).shape(Plume));
        glow(s,p+z*V(.24,.74,.48),z*.39f,0xacfaff,1.167f);
    }
}
}
