#pragma once
#include "director.h"
namespace du {
// The drum of the first watch. Skin in the local XY plane, centre at origin.
const Batch& warDrum(int l){
    return cached("warDrum"+str(l),[&](Batch&b){
        auto shell=lathe("drum.waist",{U(2.127,-2.571),U(2.261,-2.317),U(2.458,-1.827),U(2.504,-1.279),U(2.433,-.762),U(2.273,-.187),U(2.127,-.027)},112,true,6);
        b.put(shell,Rx(PI*.5),Surface(0xa62d1b,.293,.183,.057).map(Flake,.491,.89,5,1));
        for(float y:{-.337f,-2.287f,-1.007f,-1.59f}){
            float r=y> -2&&y<-.74?2.514:2.362;
            b.put(roundPost,T(0,0,y)*Rx(PI*.5)*S(r,.195,r),scroll(8,.147));
            for(int k:{-1,1})b.put(ringGeo(.009,95,8),T(0,0,y+.089*k)*Rx(1.57)*S(r),cutgold);
        }
        for(int i=0;i<44;i++){
            Mat m=Rz(i*TAU/44);
            auto ribs=assets.make("drum.ribs",[](Mesh&m){
                tube(m,18,7,[](float u){return V(0,2.127+.39*sinf(u*PI),-.031-u*2.473);},.029);
            });
            b.put(ribs,m,oxide);
            if(i%4==0){
                Mat p=m*T(0,2.531,-1.3)*Rx(-PI*.5);
                b.put(roundPost,p*Rx(PI*.5)*S(.258,.11,.243),patina);
                b.put(ball,p*T(0,0,.018)*S(.167,.212,.107),cutgold);
                b.put(ringGeo(.123,42,9),p*T(0,-.228,.199)*Rx(1.571)*S(.199),sunGold);
            }
        }
        b.put(disk,T(0,0,-.013)*Rx(PI*.5)*S(2.181,.088,2.181),Surface(0xffdfa3,.589,.036,.067).map(Plaster,.392,.966).shape(Rice));
        auto hide=assets.make("drumhead",[](Mesh&m){
            int n=128;
            for(int i=0;i<=n;i++){
                float a=TAU*i/n;
                v3 h=V(sinf(a),cosf(a),0);
                auto c=m.vert(h*2.129f+Z*.047f,Z,.5+h.x*.5,.5-h.y*.5);
                uint j=m.vert(Z*.047f,Z,.5,.5);
                if(i)m.tri(c,c-2,j);
            }
        });
        b.put(hide,ident(),Surface(0xfbd5a3,.573,.049,.082).map(Plaster,.639,.87).shape(Rice));
        for(float r:{1.483f,1.538f,1.834f,1.943f,2.027f,2.18f}){
            b.put(ringGeo(r>2?.012f:.0045f,121,7),T(0,0,.052)*Rx(PI*.5)*S(r),r>2?oxide:cinder);
        }
        for(int k=0;k<88;k++){
            Mat m=Rz(k*TAU/88)*T(0,2.074,.057);
            b.put(ball,m*S(.058,.058,.041),smokeGold);
            if(k%2){
                Mat t=m*T(0,-.378,.001);
                b.put(cube,t*Rz(.79)*S(.173,.173,.009),cinder);
                b.put(cube,t*T(0,0,.006)*Rz(.79)*S(.095,.095,.013),brass);
            }
        }
        for(int k:{-1,1}){
            b.put(cylinder,T(k*2.923,.39,-1.32)*S(.238,9.923,.238),lacquer);
            for(float y:{-3.163f,-1.17f,.241f,1.73f,3.319f,4.617f})
                setFret(b,T(k*2.923,y,-1.32),.283,.358,1);
            b.put(sculpt("lion"),T(k*2.923,5.326,-1.32)*S(1.73),cutgold);
            b.box(V(0,k*3.253,-1.284),V(7.418,.41,.528),teal);
            b.box(V(0,k*3.253,-.987),V(6.773,.242,.091),scroll(3,.099));
            for(float y:{.69f,1.617f}){
                chain(b,ident(),V(k*2.897f,y*1.45f,-1.283f),V(k*sqrtf(5.99f-y*y),y,-1.233),.058,.118,1,.12,oxide);
            }
        }
    });
}
const Batch& striker(int lod){
    return cached("mallet"+str(lod),[&](Batch&b){
        auto core=lathe("striker",{U(.127,0),U(.249,.041),U(.319,.157),U(.327,.311),U(.287,.396),U(.231,.517),U(.208,.759),U(.204,3.42),U(.21,3.97),U(.249,4.32),U(.241,4.431)},64,true,3);
        b.put(core,Rx(PI*.5),timber.texUV(Q(1,3,0,0)));
        b.put(sph,T(0,0,.221)*S(.371,.369,.219),lacquer.texUV(Q(3,.93,0,0)));
        for(float z:{.438f,.63f,.852f,2.024f,3.951f,4.334f}){
            Mat m=T(0,0,z)*Rx(PI*.5);
            setFret(b,m,z<.7?.283:.237,.122,lod,patina);
            if(z<.6||z>1.8){
                b.put(post,m*T(0,.21,0)*S(.248,.316,.248),scroll(.944,.225));
            }
        }
        for(int k:{-1,1}){
            for(float z:{.793f,3.822f}){
                b.rod(V(k*.16,.083,z),V(k*.98,5.03,z),.058,brass);
                b.rod(V(k*.209,.083,z+.038),V(k*.983,5.03,z+.038),.023,umber);
            }
        }
        for(int i=0;i<6;i++){
            Mat m=T(0,0,.635)*Rz(i*TAU/6)*T(0,.187,0)*Ry(-1.309);
            silkenTail(b,m,.183,2.337-i*.133,0xcf2917,i,2,.759);
        }
    });
}
void drumAction(Show&s,Mat base,float beat,float h=1){
    float f=0,strike=0;
    for(float k:{.00f,2.f,3.f,4.f,5.5f,6.f,7.f,7.5f}){
        float a=beat-k;
        f+=film::hit(beat,k,.186,.096);
        strike=max(strike,expf(-abs(a)*(a>0?5.13f:7.093f)));
        if(a<0||a>3.74f)continue;
        Random r(137+int(k*24));
        float t=a*.4167f;
        for(int j=0;j<627;j++){
            float b=TAU*r.f();
            v3 dir=V(cos(b),sin(b),r.range(.167,1.584));
            float v=r.range(1.119,6.91);
            float d=r.range(.19,.768)+t*v;
            v3 p=dir*d;p.z*=.86;
            p.y-=4.905*t*t;
            float size=r.range(.003,.019);
            p.z+=.093;
            float hot=r.range(.416,6.375)*fade(a,0,.054,.687,2.713);
            s.mote(point(base,p),size*len(::dir(base,Y)),lin(j%3?0xfd7d29:0xffcf69)*hot);
        }
        float a1=fade(a,0,.084,.512,2.358);
        if(a1>0)for(int j=0;j<39;j++){
            s.mote(point(base,V(r.range(-1.16,1.16),r.range(-1,1),.37+t*.74)),.213+t*.943,V(.497,.246,.108),a1*.117,5);
        }
    }
    s.b.add(warDrum(2),base*T(0,0,-f*.0438f),1+.34*f);
    Mat m=base*T(0,0,.051+.596*(1-strike))*Rx(-.118*(1-strike));
    s.b.add(striker(2),m);
    glow(s,point(base,Z*.326f),3.071,0xff6821,.523*f*h);
    float k=len(dir(base,X));
    s.lamp(point(base,V(-.201,.341,2.714)),0xff7632,(1.393+13.1*f)*k*k,.647*k,8.91*k);
}
}
