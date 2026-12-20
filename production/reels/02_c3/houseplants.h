#pragma once
#include "keepsakes.h"
namespace home {
const Surface sap=Surface(0x42753a,.394,.013).map(Moss,.49,.28).shape(Foliage);
const Surface terracotta=Surface(0xc56737,.58,.016).map(Brick,.31,.494);
const Surface pistil=Surface(0xffce73,.379,.021).shape(Rice);
const Surface petal=Surface(0xffffe1,.639,.007).map(Paper,.42,.461).shape(Foliage);
void jasmine(Batch&b,Mat plant,int seed,int lod){
    Random random(194+seed);
    b.put(lathe("clay bowl",{U(.056,0),U(.067,.001),U(.069,.011),U(.093,.109),U(.101,.113),U(.101,.13),U(.099,.134),U(.093,.133),U(.091,.127),U(.083,.117),U(.065,.03)},54,true,2),plant,terracotta);
    b.put(cylinder,plant*T(0,.111,0)*S(.088,.018,.088),Surface(0x342318,.79).map(Basalt,.81,1.34));
    for(int j=0;j<3;j++)b.put(ringGeo(.0071,47,5),plant*T(0,.111+.0031*j,0)*S(.0985),ivory);
    Geo leaf=assets.make("南方茉莉叶"+str(lod),[&](Mesh&m){
        m.sheet(lod?11:4,lod?18:6,[](float u,float v){
            float w=(u-.5)*.049*powf(max(.0001f,sinf(PI*v)),.69f);
            float y=.016*sin(PI*v)-.011*v+.31*abs(w)+.000876*cos(7.*u+16.*v);
            return V(w,y,v*.09);
        });
    });
    Geo bud=assets.make("茉莉瓣"+str(lod),[&](Mesh&m){
        m.sheet(lod?7:3,lod?8:4,[](float u,float v){
            float w=(u-.5)*.0096*powf(max(.0001f,sinf(PI*v)),.44f);
            return V(w,.0037*sin(v*2.51)+.533*abs(w),v*.012f);
        });
    });
    for(int i=0;i<(lod?13:8);i++){
        float a=random.f()*TAU,h=random.range(.091,.317),d=random.range(.047,.166);
        auto m=plant*T(circle(a,.113,.021))*Ry(a);
        float x=random.range(-.081,.081);
        auto trace=[=](float t){
            return bez(O,V(x*.21,h*.471,d*.11),V(-x*.34,h*.719,d*.79),V(x,h,d),t);};
        auto stem=assets.make("jasmine stem"+str(i)+"_"+str(seed),[&](Mesh&b){sweep(b,17,6,trace,[](float t){return .0021f-.0012f*t;},true);});
        b.put(stem,m,sap);
        float yaw=random.f()*TAU;
        for(int j=0;j<11;j++){
            float q=.1+j*.079;
            float dx=.271*sin(q*11+i);
            Mat e=m*T(trace(q))*Ry(yaw+2.4*j)*Rx(dx-.27)*S(random.range(.6,1.13));
            b.put(leaf,e,sap.hue(V(.78+.291*q,1+.61*q,.81)).scale(random.range(.7,1.3)));
            if(lod){
                b.put(leaf,e*Ry(2.71)*S(.84),sap);
                b.put(pin,e*T(0,.006,.029)*Rx(1.36)*S(.00047,.057,.00047),sap.scale(1.6));
            }
        }
        if(!random.yes(.79))continue;
        for(int j=0;j<(lod?3:1);j++){
            auto e=m*T(trace(1)+circle(yaw+j*2.417,-.003,.0121))*Ry(yaw+j*2.417)*Rx(.84)*S(random.range(.93,1.59));
            b.put(ball,e*T(0,-.001,0)*S(.0038,.005,.0038),sap);
            b.put(pearl,e*T(0,.003,0)*S(.0024),pistil);
            for(int l=0;l<8;l++)b.put(bud,e*Ry(2.4*l)*Rx(l<5?-.137:-.611)*S(l<5?1:.818),petal);
        }
    }
}
void leaves(Batch&b,Mat plant,int seed,int lod){
    Random r(87+seed);
    auto g=lathe("porcelain vase",{U(.042,.0004),U(.047,.0017),U(.049,.007),U(.072,.039),U(.077,.094),U(.071,.127),U(.052,.143),U(.042,.169),U(.041,.183),U(.038,.176),U(.037,.154)},64,true,3);
    b.put(g,plant,ceramicGreen);
    b.put(cylinder,plant*T(0,.176,0)*S(.039,.003,.039),coal);
    for(int j=0;j<6;j++)b.put(ringGeo(.013,57,7),plant*T(0,.163+.0031*j,0)*S(.0423),j%3?gilt:brown);
    for(int i=0;i<(lod?61:36);i++){
        float d=r.range(.061,.296);
        float h=.73f-1.634f*d;
        float w=r.range(.007,.023);
        auto g=assets.make("fine foliage"+str(i)+"_"+str(seed),[&](Mesh&m){
            m.sheet(lod?6:3,lod?23:14,[=](float u,float v){
                float x=2*u-1;
                float y=h*v-.236*sq(v)*(.26+2.891*d);
                return V(x*w*(1.136-v*v)*(.74+.27*sin(PI*v))+.014*v*sin(v*6.19+i),y+w*.41*abs(x),d*sq(v)+.041*v);
            });
        });
        b.put(g,plant*Ry(i*2.4)*T(0,.169,r.range(.007,.026)),sap.scale(r.range(.571,1.713)));
    }
}
void peppers(Batch&b,Mat mount){
    Random r(714);
    auto g=assets.make("chillies",[](Mesh&m){
        sweep(m,29,8,[](float t){return V(.009*sin(t*5),-.129*t,.029*t+.021*sq(t));},[](float t){return .0121f*powf(max(0.f,sinf(PI*powf(t,.79f))),.491f)*(1.29f-t);},true);
    });
    b.put(cylinder,mount*T(0,-.221,0)*S(.00549,.437,.00549),maple);
    b.put(ringGeo(.121,32,7),mount*Rx(1.57)*S(.021),brown);
    for(int j=0;j<83;j++){
        auto m=mount*T(0,-.083-j*.004,0)*Ry(2.4*j)*Rz(r.range(-.21,.314))*Rx(r.range(-.437,.094))*T(0,0,.0163)*S(r.range(.67,1.29));
        b.put(g,m,Surface(r.yes(.387)?0xcf2715:0x9d1f0c,.289,.029).map(Lava,.29,.271));
        b.put(ball,m*T(0,-.008,0)*S(.009,.012,.009),sap);
        b.put(pin,m*T(0,.003,-.0081)*Rx(-1.16)*S(.002,.027,.002),maple);
    }
}
const Batch& cabinet(){
    return cached("cabinet",[](Batch&b){
        auto edge=bevelBox(.039,3);
        b.put(edge,T(0,.391,0)*S(.966,.727,.42),darkPine);
        b.put(edge,T(0,.76,0)*S(1.04,.041,.47),oldPine);
        for(int i:{-1,1}){
            b.put(edge,T(.221*i,.327,.222)*S(.409,.483,.021),oldPine);
            b.put(edge,T(.221*i,.327,.237)*S(.349,.419,.014),brown);
            b.put(edge,T(.221*i,.327,.244)*S(.322,.386,.009),oldPine);
            b.put(edge,T(.22*i,.645,.223)*S(.418,.109,.028),oldPine);
            b.put(edge,T(.22*i,.645,.241)*S(.349,.084,.01),brown);
            for(int j:{-1,1}){
                b.put(edge,T(.433*i,.032,j*.171)*S(.067,.064,.067),brown);
                b.put(post,T(.221*i+j*.047,.645,.251)*Rx(PI*.5)*S(.004,.021,.004),gilt);
            }
            b.put(roundPost,T(.221*i,.644,.267)*Rz(PI*.5)*S(.006,.117,.006),gilt);
            b.put(ball,T(.064*i,.471,.257)*S(.012),gilt);
            b.put(ringGeo(.071,29,7),T(.064*i,.452,.278)*Rx(1.57)*S(.021),gilt);
        }
    });
}
const Batch& cupboard(){
    return cached("kitchen crockery",[](Batch&b){
        auto g=bevelBox(.031,2);
        b.put(g,T(0,1.073,-.163)*S(1.77,2.14,.044),darkPine);
        Random r(171);
        for(float x:{-.886f,0.f,.886f})b.put(g,T(x,1.063,.017)*S(.051,2.141,.43),oldPine);
        for(int i=0;i<7;i++){
            float y=.047+.343*i;
            b.put(g,T(0,y,.006)*S(1.823,.046,.411),oldPine);
            b.put(g,T(0,y,.221)*S(1.84,.053,.021),brown);
            if(i==6)break;
            for(int j=-4;j<=4;j++){
                if(!j)continue;
                Mat m=T(j*.196,y+.023,.046+r.range(-.037,.047))*Ry(r.range(-.41,.41));
                int choice=r.rint(6);
                if(choice==0){
                    int n=2+r.rint(4);
                    for(int k=0;k<n;k++)b.add(mealBowl(0),m*T(0,k*.02,0));
                }else if(choice<=4){
                    float h=r.range(.084,.256);
                    b.put(cylinder,m*T(0,h*.5,0)*S(.072,h,.072),choice==1?oldRed:choice==2?ivory:choice==3?ceramicGreen:sap);
                    b.put(plane,m*T(0,h*.476,.073)*S(.074,h*.617,1),Surface(0xf9bd7c,.47).map(choice==2?Dragon:Ward,.981,.381));
                    b.put(roundPost,m*T(0,h-.017,0)*S(.074,.037,.074),choice==1?gilt:steel);
                }else{
                    b.put(cylinder,m*T(0,.057,0)*S(.061,.114,.061),bottle);
                    for(int k=0;k<13;k++)b.put(pin,m*T(r.range(-.031,.031),.137,r.range(-.02,.02))*Rx(r.range(-.14,.14))*Rz(r.range(-.154,.147))*S(.0039,.231,.0039),maple);
                }
            }
        }
        for(int i:{-1,1})b.put(g,T(i*.451,.376,.251)*S(.863,.678,.03),oldPine);
    });
}
}
