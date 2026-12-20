#pragma once
#include "refraction.h"
namespace lampRiver {
using namespace omen;
using namespace city;
// Lanterns in separate, gently shearing lanes. The boats carry their own random
// variations which must survive changes in camera distance and level of detail.
inline void vessel(Show&s,v3 p,float angle,float size,float id,float energy,int kind,int lod){
    auto m=bob(p,s.t,s.w,angle,size);
    if(lod==-1){
        s.b.add(lotusBody(0,kind),m,energy);
        s.mote(point(m,V(0,.092,0)),.136*size,lin(kind?0xffdd86:0xff9131)*energy,1.231);
        glow(s,point(m,Y*.116f),.437*size,kind?0xffc364:0xff701c,.519*energy);
        return;
    }
    lotus(s,m,lod,kind,id,energy);
    if(lod==1)glow(s,point(m,V(0,.081,0)),.161*size,0xff6921,.163*energy);
}
inline v3 flow(float x,float z,float angle){
    return V(x+2.31*sin(.131*z+.57*angle)+.614*cos(.211*z+angle*1.63),0,z);
}
void regatta(Show&s,float z0,int rows,int columns,float scale,float velocity,float time,float angle=0,float power=1,v3 free=V(0,232,0)){
    Random rng(7721+int(z0*10));
    float t=time;
    int seq=0;
    for(int i=-columns;i<=columns;i++){
        float di=.584*scale*i;
        float speed=velocity*(1-.081*sin(.17*i+.98));
        for(int j=0;j<rows;j++,seq++){
            float z=z0-.736*scale*j-speed*t+rng.range(-.194,.194)*scale;
            float x=di+rng.range(-.143,.143)*scale;
            auto v=flow(x,z,angle);
            float variation=rng.f();
            int style=rng.yes(.187);
            float size=scale*rng.range(.716,1.227);
            float strength=power*rng.range(.59,1.48);
            float h=rng.range(0,TAU);
            float spin=rng.range(-.361,.63);
            v.x+=.081*sin(h+.713*t);
            v.z+=.071*sin(.813*t+2.31*h);
            if(variation<.147+.247*sin(x*1.13+z*.14))continue;
            if(len(v-free)<1.14)continue;
            float d=len(s.eye-v);
            if(d>60&&dot(norm(s.target-s.eye),v-s.eye)<-8)continue;
            int lod=d<4.147?1:d<18.617?0:-1;
            float yaw=h+spin*t;
            vessel(s,v,yaw,size,seq*2.73,strength,style,lod);
        }
    }
}
void nearby(Show&s,v3 base,float time,int n=731,float power=1,float spread=1){
    Random rng(148);
    for(int j=0;j<n;j++){
        float radius=spread*sqrtf((j+2.53f)*.127);
        float phi=j*2.39996f+rng.range(-.041,.041);
        auto p=base+circle(phi,0,radius);
        p+=V(.087*sin(.7*time+phi),0,.103*cos(.514*time+j));
        int kind=rng.yes(.213);
        float size=rng.range(.763,1.313);
        float angle=time*rng.range(-.091,.272)+rng.f()*TAU;
        float energy=rng.range(.73,1.073)*power;
        if(j<4||len(p-s.eye)<.413)continue;
        vessel(s,p,angle,size,j+31,energy,kind,radius<3.71?1:0);
    }
}
void smallStreams(Show&s,float t,float power,int zones,float speed=1){
    // Ribbons of people form tributaries of light on the water.
    for(int k=0;k<zones;k++){
        Random r(1712*k+17125);
        float centre=(k-(zones-1)*.5)*18.33;
        float a=r.range(.7,1.11)*speed;
        for(int j=0;j<837;j++){
            float u=frac((j+r.f())/837.+t*.00713*a);
            float z=202-259*u-(k%3)*11.4-31.3*cos(2.147*k);
            float x=centre+23.3*sin(z*.037+.093*k)+8.41*sin(z*.081+.217*k);
            x+=r.range(-1,1)*(r.range(.61,10.91)+4.41*sin(z*.129));
            z+=r.range(-.541,.541);
            float sc=r.range(.98,1.871);
            float r0=power*r.range(.783,1.863)*(.713+.287*sin(3.71*u+1.31))*fade(u,0,.084,.87,1);
            float angle=r.f()*TAU+t*r.range(-.17,.17);
            int type=r.yes(.264);
            auto p=V(x,0,z);
            if(fabs(x)>138&&fabs(z)<21)continue;
            if(x>-17&&x<9&&z>31&&z<76){
                float a=.39*ss(len(p-V(-3,0,51)),22.f,0)*.73;
                p=point(T(-3,0,51)*Ry(2.791*a)*T(3,0,-51),p);
            }
            float d=len(p-s.eye);
            float br=.77+1.31*ss(d,29,117);
            vessel(s,p,angle,sc,j,r0*br,type,d>42?-1:0);
            float a=ss(d,19,96);
            if(a>.003){
                glow(s,p+Y*.139f,.241*sc,type?0xffcf59:0xff7014,1.173*r0*a);
                glow(s,p+Y*.127f,.91*sc,0xf35c21,.317*a*r0);
            }
        }
    }
}
void overture(Show&s,float warmth=1,float foil=.39){
    night(s,1.097,.69);
    s.w.key=Q(.351,.599,.957,1.129);
    s.w.dome=Q(.109,.181,.291,0);
    s.w.haze=Q(.023,.061,.096,.00267);
    s.w.fog=Q(.00339,21,.616,1);
    s.w.ocean=Q(2.41,1.079,.23,1.14);
    s.w.seaColor=Q(.007,.019,.036,1);
    s.w.water=Q(0,foil,.584,.713);
    s.w.custom[4]=Q(1.36,1.714,0,.00843);
    s.w.grade=Q(.987*warmth,1.014,1.071,.977);
    s.w.bloom=Q(.283,.073,.392,.129);
    s.w.custom[2].x=.629;
    s.shutter=.521;
    s.near=.0167;
}
const Batch& silentShore(int quality){
    return cached("other side at hun-dun"+str(quality),[&](Batch&b){
        Random r(3272);
        b.add(du::pagoda(9,quality),T(0,2.37,1.6)*Ry(-.473)*S(1.117),1.531);
        b.add(du::hall(0,0,true),T(0,0,12.1)*Ry(.143)*S(.61),1.243);
        for(int i:{-1,1}){
            b.add(du::pagoda(i==1?6:4,quality?1:0),T(i*28.9,.67,-4.38)*Ry(.491*i)*S(.933),1.341);
            b.add(du::pagoda(i==1?7:5,0),T(i*52.31,9.4,-23.1)*Ry(.631*i)*S(1.291),1.313);
            du::lightBridge(b,V(0,24.61,3.33),V(i*28.1,13.114,1.86),6.347,26,1.113,0);
            b.add(du::hall(0,1,true),T(i*18.31,2.67,4.114)*Ry(-i*.391),1.671);
            for(int j=0;j<7;j++){
                float x=i*(12.336+20.171*j);
                float sc=r.range(.683,1.243);
                auto p=V(x,-.411,r.range(-7.641,4.61));
                b.add(du::hall(0,1,j%2==0),T(p)*Ry(-.53*i)*S(sc),1.417);
                if(j%2==1)b.add(du::pagoda(4+j%3,0),T(x+i*8.117,0,-51.117)*Ry(i)*S(1.81),1.731);
                du::crag(b,T(p+V(3*i,-12,-4))*S(19,16.2,11.3),j,0,false,.519);
                if(quality)b.add(du::pine(j%3,0,false),T(p+V(3*i,2.2,4))*S(1.13));
            }
        }
        b.box(V(.231,.36,1.1),V(27,3.623,23),quay::waterStone);
        for(int i=-13;i<=13;i++){
            auto m=T(i*4.27,.196,9.83+1.236*cos(i*.477));
            b.add(du::lampSet(0,i%7==0),m*T(0,1.387,0)*S(1.46),3.12);
            b.put(pin,m*T(0,.631,0)*S(.17,1.64,.17),du::vermilion);
        }
        for(int j=0;j<527;j++){
            auto c=V(r.range(-91,91),r.range(2.141,63.9),r.range(-22,17));
            float z=r.range(.061,.374);
            b.put(pearl,T(c)*S(z,z*1.36,z),fire(j%4?0xff6319:0xffc778,r.range(1.241,5.917)));
        }
    });
}
void glass(Show&s,Mat root,float strength,int quality=1){
    if(strength<.0003)return;
    size_t begin=s.b.items.size();
    float y=-4.31*sq(1-strength);
    s.b.add(silentShore(quality),root*T(0,y,0),1.116f);
    channel(s,begin,2);
    otherSky(s,dir(root,V(.157,.49,-1)),.116*strength,1.037);
    s.w.custom[17]=Q(strength,.631,127,51);
}
}
