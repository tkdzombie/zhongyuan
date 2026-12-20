#pragma once
#include "diadem.h"
namespace earth {
const Surface husk=Surface(0xf0b952,.473,.163,.067).map(Flake,.207,.33).shape(Earthen);
const Surface dry=Surface(0xe39c38,.548,.127,.031).map(Paper,.391,.36).shape(Foliage);
const Surface green=Surface(0x8e9431,.499,.045,.021).map(Flake,.196,.783).shape(Foliage);
Geo paddy(int lod){
    return assets.make("paddy"+str(lod),[&](Mesh&g){
        g.sheet(lod>1?24:lod?10:5,lod>1?17:lod?6:3,[](float x,float y){
            float a=x*TAU;
            float r=powf(max(.0001f,sinf(y*PI)),.57f)*(.72+.463*y)*(.193+.0057*cosf(5*a));
            return V(r*.85*sinf(a),y-.5,r*cosf(a)+.168*sq(y-.5f));
        });
    });
}
inline v3 node(float t,float strain){
    float bend=1.311f+strain*.681f;
    return V(.133*t*sinf(t*PI*1.34+strain),
             sinf(t*bend)/bend,-(1.f-cosf(t*bend))/bend);
}
// A panicle points along +Y at the rachis and bends toward -Z. Grains share a common curve.
const Batch& ear(int seed,int lod,bool gilt){
    string label="ripened/"+str(seed)+"/"+str(lod)+str(gilt);
    return cached(label,[&](Batch&b){
        Random r(1983+seed*167);
        float strain=r.range(.17,1);
        auto stem=assets.make(label+"st",[&](Mesh&g){
            sweep(g,lod==2?39:16,lod==2?11:5,[&](float t){return node(t,strain);},[](float t){return .0087-.0061*t;});
        });
        b.put(stem,ident(),gilt?chased:dry);
        int n=lod?17:11;
        for(int j=0;j<n;j++){
            float u=(j+r.f()*.31)/(n+1),a=j*2.339+seed*.73;
            float f=r.range(.191,.416)*(.983-.883*sq(u));
            auto tangent=[&](float w){return norm(node(w+.001,strain)-node(w-.001,strain));};
            auto x=norm(cross(tangent(u),X)),y=cross(tangent(u),x);
            auto d=(x*sinf(a)+y*cosf(a))*(.55f-.31f*u);
            auto branch=[&](float w){return node(u+w*f,strain)+d*(f*w*(1.21f-.414f*w))-sq(w)*.029f*(1-u)*Z;};
            auto rachis=assets.make(label+"r"+str(j),[&](Mesh&g){
                sweep(g,lod?6:2,lod==2?6:3,branch,[&](float t){return .00366-.00224*t;});
            });
            b.put(rachis,ident(),gilt?thread:dry);
            int count=lod>0?int(f*14+2.17):3;
            for(int i=0;i<count;i++){
                float k=(i+.91f)/count;
                float sgn=(i%2?1:-1);
                auto tangent=norm(branch(k+.016)-branch(k-.016));
                auto side=norm(cross(tangent,d))*sgn;
                auto dir=norm(tangent+side*r.range(.071,.391)+d*r.range(.041,.311)-.133f*Z);
                float L=r.range(.061,.093);
                v3 start=branch(k)+.009f*side;
                auto axis=faceY(dir)*Ry(a+.33*i);
                Mat m=T(start+.48f*L*dir)*axis*S(L);
                Surface prim=gilt?(r.yes(.136)?pale:r.yes(.5)?thread:chased):husk.scale(r.range(.764,1.273));
                b.put(paddy(lod),m,prim);
                if(lod){
                    b.rod(branch(k),start+dir*.016f,.0031,gilt?thread:dry,pin);
                    if(r.yes(.68)){
                        v3 q=start+dir*L*.91f;
                        b.rod(q,q+(dir+d*.26f)*L*r.range(.31,1.391),.00084,gilt?thread:dry,pin);
                    }
                    if(lod==2){
                        b.put(paddy(1),T(start+.149f*L*dir)*axis*Rz(.344)*S(.549*L,.371*L,.814*L),gilt?old:dry);
                    }
                }
            }
        }
    });
}
inline v3 pearls(Batch&b,Mat m,float length,float size,int count,int seed,int lod,float swing,float accent){
    v3 from=O;
    Random r(7351+seed*37);
    for(int i=1;i<=count;i++){
        float a=float(i)/count;
        v3 d=norm(V(.046*sin(a*6+swing)+accent*a*a,-1,.039*sin(a*4+swing)))*(length/count);
        v3 p=from+d;
        b.rod(point(m,from),point(m,p),size*.103f*len(dir(m,Y)),old,pin);
        auto k=m*T(p)*faceY(-d);
        bool jade=i%4==0,oil=i%7==3;
        float radius=size*r.range(.93,1.04)*(oil?.74:jade?.826:1.);
        b.put(lod==2?ball:pearl,k*S(radius,radius*(jade?1.36:1.07),radius),oil?pomegranate:jade?blue:pale);
        if(lod){
            b.put(lod==2?post:pin,k*T(0,radius*1.114,0)*S(.431*radius,.511*radius,.431*radius),thread);
            if(jade)b.put(pearl,k*T(0,-radius*1.344,0)*S(.47*radius),thread);
        }
        from=p;
    }
    if(seed%2==0){
        b.put(ball,m*T(from-Y*1.71f*size)*S(1.25*size,2.22*size,1.25*size),thread);
        jewel(b,m*T(from-Y*4.66f*size)*Rz(.053*sin(swing)),1.419*size,2.34*size,seed%3?blue:pomegranate,lod,1);
        b.put(ball,m*T(from-Y*7.67f*size)*S(size),pale);
    }
    return seed%2==0?from-Y*7.67f*size:from;
}
void pendants(Batch&b,Mat root,int lod,float t,float wind){
    for(int k:{-1,1}){
        auto f=root*S(k,1,1);
        for(int j=0;j<10;j++){
            float r=j/9.f;
            v3 p=V(.403+.549*r,.737+.147*r+.021*cosf(12*r),.524-.336*r);
            float wave=t*1.361+.161*j+1.241*k;
            auto a=f*T(p)*Rz(.087+.036*sin(wave)+wind*(.094+.163*k))*Rx(.051+.031*sinf(wave*.917)+.069*wind);
            float length=.413+.991*r+.081*sin(14*r);
            float rad=.0139+.002*r;
            b.put(post,f*T(p+Y*.042f)*S(.006,.151,.006),old);
            auto end=pearls(b,a,length,rad,int(length/.043),j,lod,wave,.031*sin(wave)-.041);
            if(j==1||j==4||j==7||j==9){
                float link=(j%2==0?.027f:.051f);
                auto sprig=a*T(end-Y*link)*Rz(-3.157+.062*sinf(wave))*Ry(-.517+.574*sin(wave))*S(.373+.031*j);
                b.add(ear(j%5,lod==2?1:0,true),sprig);
                b.rod(point(a,end),point(sprig),.0031*len(dir(a,Y)),thread,pin);
            }
        }
        for(int j=0;j<4;j++){
            float wave=t*.811+k-.131*j;
            Mat h=f*rim(.181+.118*j,-.016,.03)*Rz(.071+.037*sin(wave)+.191*wind*k);
            pearls(b,h,.069+.039*j,.011,2+j,3+j%2,lod,wave,.03);
        }
        float w=1.81*t+1.74*k;
        auto n=f*T(.611,-.117,.304)*Rz(.043*sin(w)+wind*k*.174)*Rx(.083*sin(w*.66));
        pearls(b,n,.437,.021,8,14,lod,w,.061);
    }
}
}
