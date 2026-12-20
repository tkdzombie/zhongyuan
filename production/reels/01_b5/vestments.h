#pragma once
#include "spikelets.h"
namespace earth {
inline Surface silk(float w=1,float h=1,unsigned c=0xffe2b9){
    return Surface(c,.596,.1,.051).map(Phoenix,.967,.894,w,h).shape(SilkGold);
}
inline Surface plum(float w=1,float h=1){
    return Surface(0xb8391d,.541,.07,.023).map(Damask,.73,.791,w,h).shape(Robe);
}
inline Surface border(float w=1,float h=1){
    return Surface(0xffd496,.416,.374,.061).map(Frieze,.913,.873,w,h).shape(SilkGold);
}
const Surface truffle=Surface(0x33181a,.43,.206,.046).map(Damask,.714,1.11,4,2).shape(Robe);
const Surface sash=Surface(0xdde9de,.446,.081,.031).map(Damask,.413,.77,3,3).shape(Robe);
inline v3 suit(float angle,float q){
    static const vector<v3> shape={V(.314,-.721,.339),V(.531,-.794,.411),V(1.261,-.904,.487),V(1.358,-1.214,.57),V(1.263,-1.726,.694),V(1.167,-2.181,.677),V(1.047,-2.557,.609),V(.972,-2.814,.598),V(1.099,-3.337,.71),V(1.251,-3.803,.783),V(1.34,-4.561,.919),V(1.437,-5.451,1.071),V(1.637,-6.197,1.173),V(1.921,-7.043,1.27),V(2.419,-7.951,1.463),V(2.856,-8.344,1.93)};
    float n=sat(q);
    auto c=spline(shape,n);
    float a=angle;
    float u=n*22;
    float folds=(.53*sin(17*a+1.18*sin(u*.416))+.336*sin(31*a+u*.29)+.164*cos(47*a+sin(u*.31)*2.31));
    float drape=.051f*ss(n,0,.24)+.13*ss(n,.47,1);
    float w=ss(n,.551,.279)*ss(n,.043,.213);
    float compression=cos(u*5.73+5*sin(a*1.83))*.037*w;
    float wrinkle=drape*folds+compression;
    float sag=.132*ss(n,.459,.1)*sq(sin(a));
    return V(sin(a)*(c.x+wrinkle),c.y-sag,cos(a)*(c.z+wrinkle)-.181*ss(n,.376,.037));
}
inline v3 lapel(float t,float u,int k){
    static const vector<v3> axis={V(.593,-.67,-.337),V(.551,-.669,.067),V(.464,-.854,.415),V(.297,-1.147,.564),V(.111,-1.517,.696),V(-.219,-1.861,.756),V(-.616,-2.223,.698),V(-.791,-2.641,.487),V(-.757,-2.894,.416)};
    auto center=spline(axis,t);
    v3 tangent=spline(axis,t+.006)-spline(axis,t-.006);
    v3 across=norm(cross(Z,tangent));
    across=mix(V(1,0,0),across,ss(t,.1,.312));
    float w=(u-.5)*(.253+.22*ss(t,.168,.53));
    auto p=center+across*w;
    p.z+=.033*sin(PI*u)+.041*(k==1?1:-1)*pulse(t,.526,.24)+.009*sin(21*u)*ss(t,.06,.46);
    p.x*=k;
    return p;
}
inline v3 band(float a,float y,float r=0){
    return V((1.162+r)*sin(a),-2.874+y-.143*cos(a),(.736+r)*cos(a));
}
inline const Batch& gown(int lod){
    return cached("vestments"+str(lod),[&](Batch&b){
        auto cloth=assets.make("chi"+str(lod),[&](Mesh&g){
            g.sheet(lod?236:84,lod?166:76,[&](float u,float v){return suit((u-.5f)*TAU,1-v);},1,1);
        });
        b.put(cloth,ident(),silk(4,4));
        for(int k:{-1,1}){
            for(int n=0;n<5;n++){
                float start[]={0,.216,.241,.773,.842},end[]={.22,.251,.783,.85,1};
                auto panel=assets.make("envelope"+str(k)+str(n),[&](Mesh&g){
                    g.sheet(n==2?24:7,73,[&](float u,float v){return lapel(1-v,mix(start[n],end[n],u),k);});
                });
                Surface mat=n==0?sash:n==1||n==3?thread:n==2?border(1,3.61):truffle;
                b.put(panel,ident(),mat);
            }
            auto cape=assets.make("draped half"+str(k),[&](Mesh&g){
                g.sheet(49,84,[&](float u,float v){
                    float t=1-v;float a=k*(.127+.527*u+.114*t);
                    auto p=suit(a,.47+.53*t);
                    p.z+=.118+.216*t+.033*sin(u*26+.26*t*8);
                    return p;
                });
            });
            b.put(cape,ident(),border(1,4.1));
        }
        // Belt, suspended jade, vermilion cords.
        auto clasp=assets.make("xiang cloud",[&](Mesh&g){
            g.sheet(96,12,[&](float u,float v){return band((u-.5)*TAU,(v-.5)*.49,.021*sinf(PI*v));});
        });
        b.put(clasp,ident(),border(6,1));
        for(int side:{1,-1}){
            auto hem=assets.make("waist cord"+str(side),[&](Mesh&g){
                tube(g,96,8,[&](float t){return band(TAU*t,side*.221,.019);},.027);
            });
            b.put(hem,ident(),thread);
            for(int i=1;i<8;i++){
                auto p=band(i*.31*side,0,.041);
                jewel(b,T(p)*Ry(side*i*.276),.089,.138,i%3?bamboo:ruby,lod,0);
            }
        }
        auto center=T(band(0,0,.093));
        rosette(b,center,.321,lod);
        b.put(ringGeo(.23,51,9),center*T(0,-.52,.109)*Rx(1.57)*S(.26),blue);
        for(int k:{-1,1}){
            wire(b,"band string",center*S(k,1,1),{V(.011,-.061,0),V(.116,-.201,.091),V(.141,-.283,.157),V(.217,-.487,.197),V(.314,-1.447,.337),V(.453,-2.917,.433)},.017,old,42,6);
            for(int j=0;j<16;j++){
                float t=j/15.f;
                b.put(pearl,center*T(k*(.212+.157*t),-.691-1.581*t,.163+.294*t)*S(.053),j%3?pale:pomegranate);
            }
        }
        for(int k=0;k<4;k++){
            float from=.621+.147*k;
            float depth=.829+.046*k;
            auto p=[&](float u){
                float q=(u-.5)*2;
                return V(from*q,-1.16-5*(depth-.807)+(.51+.21*k)*sq(q),depth-.37*sq(q));
            };
            int n=33+k*9;
            for(int i=0;i<n;i++){
                float a=(i+.5)/n;
                auto q=p(a);
                if(fabsf(q.x)<.159&&k==3)continue;
                b.rod(p(float(i)/n),p(float(i+1)/n),.01,old,pin);
                b.put(lod?ball:pearl,T(q)*S(k==1?.033:.024),k==0?chased:k==1?bamboo:k==2?pale:i%5?thread:ruby);
            }
        }
        blossom(b,T(0,-1.951,1.031),.257,8,thread,blue,lod,true);
        jewel(b,T(0,-2.364,.941),.117,.173,pomegranate,lod,1);
    });
}
const v3 offering={0,-1.67,2.551};
inline Mat tray(float lift){return T(offering+Y*lift)*Rx(-.071)*S(.761);}
inline Mat hand(float lift,int k){
    return tray(lift)*T(.374*k,0,0)*Rz(.337*k)*Ry(-.021*k)*S(k,1,1);
}
inline v3 sleeve(float u,float t,float layer=0){
    static const vector<v3> arm={V(.726,-1.151,-.141),V(1.141,-1.243,.017),V(1.384,-1.597,.293),V(1.433,-1.977,.622),V(1.253,-2.103,.984),V(.996,-2.134,1.23),V(.73,-2.063,1.46),V(.551,-1.884,1.637),V(.461,-1.761,1.773),V(.399,-1.696,1.861)};
    static const vector<v3> form={V(.47,.383,.21),V(.53,.51,.541),V(.556,.621,.648),V(.631,.607,.956),V(.581,.571,1.416),V(.493,.479,1.807),V(.42,.411,1.94),V(.387,.38,1.771),V(.336,.324,1.347),V(.306,.258,.917)};
    v3 c=spline(arm,t),r=spline(form,t);
    float a=TAU*(u-.5);
    float fold=.043*sin(8*a+1.17*sin(t*9))+.023*cos(18*a+t*8)+.013*sin(28*a+t*13.);
    fold*=ss(t,1,.517)+.051f;
    float drop=powf(sat(.5-.5*cosf(a)),1.311f);
    float width=sin(a)*(r.x+fold+drop*.084+layer);
    return c+V(width+.319*drop*t,cos(a)*(r.y+fold+layer)-drop*r.z+fold*.6,
        (sin(a)*cos(a)*.169+.089*sin(a*4+t*6.73)-drop*t*.39+fold*2)*ss(t,.037,.34));
}
void sleeves(Batch&b,Mat root,int lod,float lift){
    for(int k:{-1,1}){
        auto arm=root*S(k,1,1);
        for(int j=0;j<6;j++){
            float start[]={0,.646,.677,.714,.903,.931},end[]={.65,.681,.718,.906,.938,1};
            auto cloth=assets.make("sleeve"+str(lod)+"/"+str(j),[&](Mesh&g){
                g.sheet(lod?132:57,j==0?(lod?94:47):j==3?39:11,[&](float u,float v){
                    return sleeve(u,mix(start[j],end[j],v),0);
                });
            });
            auto fabric=j==0?silk(2.27,2.1):j==1||j==5?plum(2.611,1):j==3?border(4.14,.72):thread;
            b.put(cloth,arm,fabric.move(19,lift));
        }
        auto inner=assets.make("inside sleeve"+str(lod),[&](Mesh&g){
            g.sheet(lod?137:61,47,[&](float u,float v){
                v3 a=sleeve(u,1);
                v3 point=V(.341+.237*sin((u-.5)*TAU),-1.683+.223*cos((u-.5)*TAU),1.861);
                return mix(a,point,v)-Z*(.276f*sinf(PI*v));
            });
        });
        b.put(inner,arm,truffle.move(19,lift));
        auto m=root*hand(lift,k);
        b.put(sculpt("cup"+str(lod)),m,Surface(0xffd7ad,.396,.241,.019).map(Marble,.08,.096).shape(Clay));
        Mat cuff=m*T(-.007,.071,-.91)*Rx(1.44);
        b.put(ringGeo(.213,71,13),cuff*S(.254,.247,.218),bamboo);
        for(int j:{1,-1})b.put(ringGeo(.084,62,9),cuff*T(0,.077*j,0)*S(.291,.294,.252),thread);
        if(lod){
            for(int j=0;j<18;j++){
                auto item=cuff*Ry(j*TAU/18)*T(0,.116,.241);
                b.put(ball,item*S(.041),j%4==0?pomegranate:pale);
            }
        }
    }
}
Mat tilt(float bow,float angle=0){return T(0,-.337,-.214)*Ry(angle)*Rx(bow)*T(0,.337,.214);}
void bearer(Batch&b,Mat root,int lod,float t,float lift,float bow,float angle,float wind,float glow=0){
    auto m=root*tilt(bow,angle);
    visage(b,m,lod,glow);
    pendants(b,m,lod,t,wind);
    b.add(gown(lod?1:0),root);
    sleeves(b,root,lod,lift);
}
}
