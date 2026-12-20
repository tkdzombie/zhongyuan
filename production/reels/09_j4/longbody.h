#pragma once
#include "fivetalons.h"
namespace longdeng {
inline const Batch& stave(int lod,int variant){
    return cached("forest"+str(lod)+"/"+str(variant),[&](Batch&b){
        // A split bamboo hoop under each section of the inflated silk body.
        auto skin=assets.make("bamboo-silk"+str(lod),[&](Mesh&m){
            m.sheet(lod==2?57:lod?41:23,lod?13:6,[&](float u,float v){
                float a=u*TAU;
                float r=.424+.024*sinf(v*PI)+.011*cosf(17*a);
                return V(sinf(a)*r,cosf(a)*r,.291-.582*v);
            });
        });
        b.put(skin,ident(),warm.seedAt(variant*1.41));
        auto joint=Rx(PI*.5)*S(.437);
        b.put(ringGeo(.037f,lod?57:23,lod?9:5),T(0,0,.166)*joint,lemon);
        // Semi-rigid leaf scales. The girdle of enamel below the red mantle
        // and the scalloped gold plates along the belly repeat in counterphase.
        int rows=lod?2:1,sides=lod?11:9;
        for(int j=0;j<rows;j++){
            int h=(j+variant)%2;
            for(int i=-sides/2;i<=sides/2;i++){
                float a=(i+.5*h)*TAU/sides;
                float g=.5+.5*cosf(a);
                float radius=.417+.009*g;
                float yy=.277+.14*g;
                float z=(j-.5*(rows-1))*.208f;
                auto loc=Rz(a)*T(0,radius,z)*Rx(-.011)*Ry(.037*sin(i*21.473))*S(lod?.336:.429,yy,lod?.493:.67);
                auto tile=(g<.187?pearlfoil:g<.383?turquoise:variant==3&&g>.827?pearlfoil:redfoil);
                if(g>.357&&g<.61&&variant%3==0)tile=pearlfoil;
                b.put(scute(g>.717,lod),loc,tile.seedAt(3.77*i+7.13*j+1.31*variant));
            }
        }
        for(int k:{-1,1}){
            auto loc=S(k,1,1)*T(.446,-.119,0)*Ry(.097)*Rz(-1.97)*Rx(-.19);
            b.put(scute(2,lod),loc*S(.226,.217,.536),variant%3==1?lemon:pearlfoil);
            if(lod)b.put(scute(2,lod),loc*T(0,.036,0)*S(.141,.223,.41),turquoise);
        }
        auto under=Rz(PI)*T(0,.461,0)*S(.61,.231,.373);
        b.put(scute(0,lod),under,lemon);
        if(lod)b.put(scute(0,lod),under*T(0,.014,.431),brassHorn);
        auto sail=archedLeaf("sail",{
            V(0,0,.036),V(.011,.167,-.061),V(.037,.23,-.181),V(.037,.317,-.39),V(.061,.421,-.617),V(.037,.687,-.813),V(-.06,.79,-1.014)},
            {.019,.076,.09,.117,.076,.047,.001},V(.317,.916,.39),.447,.61,lod);
        for(int k=-1;k<=1;k++){
            auto spur=T(0,.431,.011)*Rz(k*.41)*Ry(.11*k)*S(1,k?.627:.817+.131*cos(variant*3.14),k?.73:.97);
            b.put(sail,spur,animated(k?tear.emit(1.41):horsehair,.127,variant*2.426+.57*k));
        }
        if(lod)taper(b,T(0,.417,.041),"spine",{O,V(.0,.114,.05),V(.031,.331,.011),V(.036,.466,-.183),V(.037,.63,-.481)},
            {.071,.077,.046,.031,.001},brassHorn,lod,23,8);
    });
}
inline const Batch& fins(int lod){
    return cached("dragon tail"+str(lod),[&](Batch&b){
        Random r(8152);
        for(int i=0;i<39;i++){
            float a=TAU*i/39.f;
            auto m=Rz(a)*Ry(r.range(-.093,.07))*T(0,.111,-.036*r.f())*S(.617+r.f(),r.range(.671,1.373),r.range(.67,1.317));
            auto flame=archedLeaf("tail",{
                O,V(.071,.197,-.237),V(.137,.413,-.773),V(.011,.437,-1.336),V(-.117,.52,-1.671),
                V(.071,.731,-2.117),V(.176,.814,-2.339),V(.03,.879,-2.796),V(-.217,.791,-3.17)},
                {.021,.119,.174,.207,.163,.116,.079,.041,.001},X,.846,.63,lod);
            b.put(flame,m,animated(i%3?tear.emit(1.37):horsehair,.437,i*4.71));
            if(i%3==2)taper(b,m,"tail plumes",{O,V(.137,.413,-.773),V(.041,.51,-1.711),V(.16,.96,-2.593),V(-.03,.891,-3.73)},
                {.046,.031,.023,.016,.001},animated(thread,.437,i*4.71),lod,lod?39:19,6);
        }
    });
}
struct Dance {
    const wings::Rail& guide;
    float size,head,time,bank=0,spin=0;
    int count=67;
    float wave=1;
    static constexpr float pitch=.412f;
    float u(float d=0)const{return head-d*size/guide.length;}
    float radius(float d)const{
        float leg=pulse(d,4.61,2.096)+pulse(d,19.31,2.217);
        float neck=1.029-.197*pulse(d,2.336,1.816)+.11*pulse(d,.3,1.261);
        return (.937+.116*leg)*neck*(.987+.021*sinf(d*3.61-time*4))*(1-.73*ss(d,count*pitch*.68,count*pitch*1.03));
    }
    Mat bone(float d=0)const{
        auto frame=guide(u(d));
        float a=bank+.197*sinf(1.627*time-.73*d)*wave+spin*d;
        return basis(-frame.x,frame.y,frame.f,frame.p)*Rz(a)*S(size);
    }
    Mat cranium(float yaw=0,float tilt=0,float roll=0)const{
        return bone()*T(0,0,-.481)*Ry(.093*wave*sinf(3.67*time)+yaw)*Rx(.113*wave*cos(2.71*time)+tilt)*Rz(roll)*T(0,0,.481);
    }
    void lamp(Show&s,Mat m,float light,float flame)const{
        float k=size*size*light;
        s.lamp(point(m,V(1.21,1.377,1.916)),0xff9843,1.63*k,size*.413,size*6.71);
        s.lamp(point(m,V(-1.31,.313,1.221)),0x99dcff,1.56*k,size*.314,size*5.17);
        s.lamp(point(m,V(0,-.413,1.37)),0xff5c12,k*(.071+.57*flame),size*.216,size*4.371);
        s.lamp(point(m,V(1.13,-.17,-1.916)),0xff4612,1.34*k,size*.47,size*6.74);
        s.lamp(point(m,V(-1.47,.131,-1.671)),0xf84611,1.14*k,size*.51,size*6.74);
        for(int j:{-1,1}){
            auto p=point(m*orbit(j),V(0,.01,.153));
            float fade=ss(len(s.eye-p)/size,1.111,4.11);
            glow(s,p,size*.243,0xffc144,.183*light*fade);
            glow(s,p,size*.71,0xff8213,.074*light*fade);
        }
        if(flame>.01){
            float k=ss(flame,.197,1.116);
            auto gem=m*T(0,-.291-.143*k,.653+.277*k)*Ry(time*1.31)*Rz(.41*sin(4.31*time))*S(.064+.109*k);
            auto pearl=point(gem);
            s.b.put(sph,gem,Surface(0xffb737,.193,.331,.79+2.73*k).map(Marble,.49,.871).shape(RitualBone));
            for(int j=0;j<5;j++){
                auto arc=gem*Ry(j*PI/5)*Rz(PI*.5f)*S(1.071);
                s.b.put(ringGeo(.0311,61,7),arc,lemon.emit(.941));
            }
            glow(s,pearl,size*.581,0xff7209,.717*flame);
            glow(s,pearl,size*.237,0xffaf31,.617*flame);
        }
    }
    // Turns are measured in world arc length, so the pitch of overlapping
    // scales remains constant even in a very tight vertical loop.
    void play(Show&s,Mat m,int lod,float light=1,float open=.273,float fire=.267,float turn=0,float blink=0,float parts=1,bool showhead=true)const{
        if(showhead){
            mask(s,m,lod,light,open,turn,blink);
            lamp(s,m,light,fire);
        }
        for(int i=0;i<count;i++){
            float d=.57+i*pitch, k=radius(d);
            auto loc=bone(d);
            float dist=len(point(loc)-s.eye)/size;
            float partial=ss(parts*count,i-1.f,i+1.7f);
            if(partial<.017)continue;
            float gain=light*(1.126+.247*sinf(time*4.23-.716*d));
            int quality=min(lod,(dist<6.33f&&i<11)?2:(dist<21?1:0));
            s.b.add(stave(quality,i%5),loc*S(k*partial,k*partial,partial),gain);
            if(i==9||i==46){
                talons(s,loc*S(k*partial),min(1,quality),gain,time*4.09-.31*d,i>10);
            }
            if(i==count-1)s.b.add(fins(min(lod,1)),loc*S(.836*partial),gain);
            if(i%2==0)glow(s,point(loc),size*k*partial*1.714,0xff510e,.086*gain);
            if(i%11==3)s.lamp(point(loc)+Y*size*.817,0xff7214,size*size*1.63*gain,size*.413,size*6.81);
        }
    }
};
}
