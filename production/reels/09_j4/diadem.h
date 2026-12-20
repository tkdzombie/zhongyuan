#pragma once
#include "grainmother.h"
namespace earth {
// Goldsmith's library. Each piece has a bezel and its own relief.
const Surface thread=Surface(0xffcd78,.258,.89,.018).map(Rust,.19,.154);
const Surface chased=Surface(0xffc15d,.319,.876,.017).map(BronzeOx,.349,.616,1,2);
const Surface old=Surface(0xdf8b31,.357,.81,.016).map(Rust,.466,.481);
const Surface onyx=Surface(0x24151a,.327,.33,.017).map(Flake,.173,.537);
const Surface blue=Surface(0x3ba6a2,.241,.36,.047).map(Marble,.413,.146);
const Surface kingfisher=Surface(0x1e6878,.29,.42,.037).map(BronzeOx,.389,.419);
const Surface pomegranate=Surface(0xd6250c,.181,.31,.057).map(Marble,.343,.127);
const Surface pale=Surface(0xf5deb3,.237,.151,.067).map(Marble,.193,.083).shape(Rice);
const Surface bamboo=Surface(0x8ebfb2,.21,.234,.065).map(Marble,.38,.231).shape(Rice);
const Surface charcoal=Surface(0x241316,.32,.29,.003).map(Teak,.449,.541,8,1);
const Surface ruby=Surface(0x8d170d,.398,.32,.036).map(Flake,.517,.53);
inline void curl(Batch&b,Mat m,float size,Surface mat,int variant,int lod){
    auto spiral=assets.make("chu"+str(variant)+"S"+str(lod),[&](Mesh&g){
        sweep(g,lod>1?44:lod?26:14,lod>1?8:5,[&](float u){
            float a=u*(variant==0?8.724f:6.981f)-1.72f;
            float r=.126+.879*sq(1-u);
            return V(sinf(a)*r,cosf(a)*r,.172*u+.081*sin(u*4.721));
        },[&](float u){return .064f-.033f*u+.038f*ss(u,.926,1);},true,2);
    });
    b.put(spiral,m*S(size),mat);
}
inline void jewel(Batch&b,Mat m,float r,float h,Surface gem,int lod,int fil=0){
    m=m*S(r,h,r);
    b.put(lod==2?ball:pearl,m*S(1,1,.48),old);
    if(lod||fil)b.put(ringGeo(.091,lod==2?32:16,lod==2?9:5),m*T(0,0,.214)*Rx(PI*.5)*S(.91),thread);
    b.put(lod==2?makeBall(29):pearl,m*T(0,0,.276)*S(.811,.811,.596),gem.shape(Corundum));
    if(lod>1&&fil){
        for(int j=0;j<16;j++)b.put(pearl,m*Rz(j*TAU/16)*T(0,.984,.147)*S(.087),j%2?old:thread);
    }
}
// Repousse leaves curl in three dimensions. A raised midrib and a rim catch grazing light.
inline v3 blade(float u,float v,int style){
    float w=powf(max(.00014f,sinf(PI*v)),.72f)*(style==1?.697f+v*.364f:1.f);
    float x=2*u-1;
    return V(.5*x*w+(style==1?.29*sq(v):.097*sinf(TAU*v)),v,
             -.127*sq(x)*w+.061*cosf(x*PI)*w+.18*sq(v)+.036*sin(v*TAU)+.023*sin(39*v-x*4)*w);
}
void petal(Batch&b,Mat m,float w,float h,Surface mat,int style,int lod){
    auto shape=assets.make("huaban"+str(lod)+str(style),[&](Mesh&g){
        g.sheet(lod==2?12:lod?6:2,lod==2?21:lod?11:6,[&](float u,float v){return blade(u,v,style);});
    });
    m=m*S(w,h,min(h,2.17f*w));
    b.put(shape,m,mat);
    if(lod){
        auto rib=assets.make("huayuan"+str(lod)+str(style),[&](Mesh&g){
            for(int j:{0,-1,1}){
                if(j&&lod==1)continue;
                tube(g,lod==2?17:9,5,[&](float t){return blade(.5+.49*j,t,style)+.009f*Z;},j==0?.021f:.027f);
            }
        });
        b.put(rib,m,thread);
    }
}
inline void blossom(Batch&b,Mat root,float size,int n,Surface a,Surface c,int lod,bool leaves){
    auto m=root*S(size);
    for(int j=0;j<n;j++){
        auto h=m*Rz((j+.38)*TAU/n);
        petal(b,h*Rx(.067),n<=6?.849:.457,1.14,a,0,lod);
        if(leaves)petal(b,h*Rz(PI/n)*T(0,.197,-.06)*Rx(-.043),.429,1.38,blue,1,lod?1:0);
        if(lod)b.put(pearl,h*T(0,.583,.226)*S(.113),j%3?thread:pale);
    }
    jewel(b,m*T(0,0,.241),.471,.471,c,lod,1);
}
inline void rosette(Batch&b,Mat root,float r,int lod){
    for(int k:{-1,1}){
        Mat q=root*S(k*r,r,r);
        for(int j=0;j<3;j++){
            curl(b,q*Rz(.841*j)*T(.67,.247,.016)*Rz(.309),.439,j==1?thread:chased,0,lod);
            petal(b,q*Rz(1.187+.79*j)*T(0,.247,0),.463,.813,kingfisher,0,lod);
        }
    }
    blossom(b,root*T(0,0,.113*r),.65*r,6,pomegranate,blue,lod,false);
}
inline void phoenix(Batch&b,Mat m,int lod){
    // Inward-facing bird, wire comb, long trailing tail feathers and cloisonne eyes.
    auto id="feng"+str(lod);
    const vector<v3> spine={V(-.69,.56,.011),V(-.543,.626,.051),V(-.384,.514,.059),V(-.431,.179,.046),V(-.296,-.037,.049),V(-.067,-.148,.114),V(.296,-.125,.067),V(.541,.026,-.02)};
    Geo bird=assets.make(id+"neck",[&](Mesh&g){
        sweep(g,lod==2?49:24,lod==2?15:8,[&](float t){return spline(spine,t);},[&](float t){return .031+.031*sinf(t*PI)+.054*pulse(t,.151,.083)+.124*pulse(t,.741,.177);},true,3);
    });
    b.put(bird,m,chased);
    wire(b,"fengline",m,{V(-.71,.561,.021),V(-.529,.564,.121),V(-.44,.471,.125),V(-.491,.161,.071),V(-.27,-.113,.147),V(.037,-.191,.236),V(.241,-.171,.164)},.016,thread,33,5);
    jewel(b,m*T(-.558,.637,.124),.044,.044,ruby,lod);
    b.put(ball,m*T(-.678,.599,.072)*Rz(1.177)*S(.042,.127,.036),old);
    for(int n=0;n<4;n++){
        Mat h=m*T(-.46,.62,.017-.009*n)*Rz(-1.31+.334*n);
        petal(b,h,.083,.527-.079*n,n==1?blue:thread,1,lod);
        b.put(pearl,h*T(.026,.59-.076*n,.062)*S(.04),pomegranate);
    }
    for(int j=0;j<8;j++){
        auto h=m*T(-.074+j*.041,-.081+.025*j,.038-.016*j)*Rz(-1.091+.138*j)*Rx(.017);
        float height=.647+.409*sinf((j+.69)*.353)+.136*(j%2);
        petal(b,h,.267-.008*j,height,j%3==1?blue:chased,1,lod);
        if(lod)jewel(b,h*T(.06,.863*height,.131),.044,.067,j%2?pomegranate:pale,1);
    }
    for(int j=0;j<5;j++){
        Mat h=m*T(.179,-.071,-.012)*Rz(-1.244-j*.221)*Rx(-.023*j);
        float f=1.517-.133*j;
        petal(b,h,.243,f,j%2?kingfisher:old,0,lod);
        curl(b,h*T(-.097,f,.163)*Rz(.73),.177,thread,j%2,lod);
        jewel(b,h*T(-.08,.746*f,.174),.051,.087,blue,lod);
    }
    for(int j=0;j<4;j++){
        Mat h=m*T(-.14,-.091,.191)*Rz(-.236*j);
        petal(b,h,.154,.38+j*.087,j%2==0?old:thread,1,lod);
    }
}
}

namespace earth {
inline Mat rim(float a,float v,float r=0){
    return T(0,.577+v,-.021)*Ry(a)*T(0,-.049*cosf(a*2.5)*expf(-a*a),.607+r);
}
const Batch& tiara(int lod){
    return cached("diadem"+str(lod),[&](Batch&b){
        auto brocade=Surface(0xffe0a4,.493,.364,.046).map(Phoenix,.953,.971,6,1);
        auto frame=lathe("fengguan body",{U(.437,.549),U(.551,.574),U(.596,.619),U(.602,.768),U(.611,.814),U(.559,.872),U(.461,.879)},96,true,3);
        b.put(frame,T(0,.013,-.029),brocade);
        b.put(sph,T(0,.931,-.179)*S(.549,.481,.517),charcoal);
        b.put(ball,T(0,1.24,-.204)*S(.341,.283,.313),onyx);
        b.put(ringGeo(.169,72,8),T(0,1.36,-.173)*S(.324),chased);
        b.put(ringGeo(.197,72,8),T(0,1.423,-.173)*S(.266),old);
        // A central peony, five curling prongs, a pearl and a vermilion crown bud.
        for(int j=-3;j<=3;j++){
            Mat m=T(0,1.068,.336)*Rz(.193*j)*Ry(.147*j);
            petal(b,m,.187,.671-.043*abs(j),j%2?blue:chased,0,lod);
            jewel(b,m*T(-.009,.662-.041*abs(j),.067),.038,.046,j%2?pale:pomegranate,lod);
        }
        blossom(b,T(0,1.123,.517)*Rx(-.17),.201,10,chased,ruby,lod,true);
        jewel(b,T(0,1.477,.427),.071,.092,pale,lod,1);
        for(int j:{-1,1}){
            Mat k=S(j,1,1);
            phoenix(b,k*T(.433,1.037,.507)*Ry(.467)*Rz(.073)*S(.462),lod);
            auto n=k*Ry(1.33)*T(0,1.048,.46)*Rz(.231)*S(.361);
            if(lod)phoenix(b,n,lod-1);

            blossom(b,k*T(.589,.753,.181)*Ry(1.06),.231,9,thread,pomegranate,lod,true);
            for(int i=0;i<6;i++){
                Mat h=k*T(.417,.79,.052)*Rz(-.473-.231*i)*Ry(.83);
                float l=.683+.165*cosf(i*.9);
                petal(b,h,.177,l,i%2?blue:chased,1,lod);
                jewel(b,h*T(.046,.87*l,.092),.037,.072,pale,lod);
            }
            for(int i=0;i<=5;i++)curl(b,k*rim(.296*i,.301,.013)*Rz(.316+i*.45),.106,chased,i%2,lod);
        }
        // Separate strings of seed pearls and twisted gold wire follow a curved brow line.
        for(int i=0;i<4;i++){
            auto h=assets.make("coronetric"+str(i),[&](Mesh&g){
                tube(g,139,8,[&](float t){return point(rim(TAU*(t-.5f),i<2?.017*i:.193+.027*(i-2),.01));},i==2?.017:.011);
            });
            b.put(h,ident(),i==1?old:thread);
        }
        for(int j=-51;j<52;j++){
            float angle=j*2*PI/104.f;
            auto m=rim(angle,.049,.019);
            if(lod||!(j%2))b.put(lod>1&&abs(j)<15?ball:pearl,m*S(.0149),pale);
            if(j%4==0&&abs(j)<=41){
                Mat q=rim(angle,.123,.023);
                if(j%8)b.put(pearl,q*S(.048,.062,.039),blue);
                else jewel(b,q,.039,.061,abs(j)%16==0?blue:pomegranate,lod);
                if(lod)for(int k:{-1,1})curl(b,q*S(k,1,1)*T(.054,0,.012)*Rz(1.03),.046,thread,0,lod-1);
            }
        }
        // Over the glabella: the maker's cinnabar mark.
        blossom(b,T(0,.674,.683),.108,7,thread,blue,lod,true);
        b.put(ball,T(0,.533,.579)*S(.015,.053,.015),chased);
        jewel(b,T(0,.492,.549),.024,.029,pomegranate,lod);
        for(int k:{-1,1}){
            Mat h=S(k,1,1);
            petal(b,h*T(.006,.403,.547)*Rz(-.491),.026,.056,ruby,0,2);
            jewel(b,h*T(.041,.436,.545),.005,.009,thread,1);
            for(int i=0;i<4;i++){
                float a=i*.16+.19;
                auto side=h*rim(a,-.006,-.036)*Rx(.392);
                b.put(ball,side*S(.012,.039,.017),i%2?blue:thread);
                b.put(pearl,side*T(0,-.037,0)*S(.013),pale);
            }
        }
        petal(b,T(0,.394,.548),.024,.071,pomegranate,0,2);
        jewel(b,T(0,.377,.545),.0067,.0099,ruby,1);
    });
}
const Batch& coiffure(int lod){
    return cached("hair sable"+str(lod),[&](Batch&b){
        Random rnd(32251);
        for(int k:{-1,1}){
            auto root=S(k,1,1);
            b.put(sph,root*T(.431,.339,.018)*Rz(-.239)*S(.231,.513,.413),onyx);
            b.put(sph,root*T(.419,-.003,-.153)*Rz(-.069)*S(.227,.563,.479),charcoal);
            b.put(ball,root*T(.293,-.3,-.437)*Rz(.314)*S(.283,.711,.307),onyx);
            if(lod){
                for(int section=0;section<3;section++){
                    auto lock=assets.make("shumian"+str(section)+"L"+str(lod),[&](Mesh&g){
                        Random r(2237+13*section);
                        int n=section==1?11:lod==2?72:28;
                        for(int j=0;j<n;j++){
                            float a=(j+r.f())/n,v=a-.47,t=r.range(.513,1.111);
                            if(section==1)a=r.f();
                            auto p=vector<v3>{V(.167+.24*a,.733,.561-.095*a),V(.289+.189*a,.531,.491-.113*a),V(.35+.223*a,.252,.391-.093*a),V(.423+.216*a,.034,.269-.143*a),V(.498+.143*a,-.121,.097-.131*a),V(.541+.108*a,-.127,-.087-.163*a),V(.483+.041*a,.117,-.393-.116*a),V(.184+.016*a,.371,-.533-.099*a)};
                            if(section==2)p={V(.278+.071*a,.567,.441),V(.391+.131*a,.061,.31-.043*a),V(.45+.096*a,-.209,.144-.071*a),V(.422+.126*a,-.434,.083-.121*a),V(.414+.054*a,-.591,-.141-.244*a),V(.419-.217*a,-.794,-.373-.127*a),V(.367-.117*a,-1.483,-.493-.327*a)};
                            float z=r.range(.13,14.7),len=(section==1?.00168f:.0136f)*t;
                            sweep(g,lod==2?42:21,section==1?4:6,[&](float u){
                                return spline(p,u)+.0071f*t*V(sin(u*17+z),cos(u*11+z),sin(u*7-z));
                            },[&](float u){return (.296+.743*sinf(PI*u))*len;});
                        }
                    });
                    b.put(lock,root,section==1?old:section?charcoal:onyx);
                }
            }
            // Ear pieces.
            jewel(b,root*T(.573,.081,.345)*Ry(.68),.063,.074,blue,lod);
            b.put(ringGeo(.101,46),root*T(.613,-.053,.311)*Ry(.49)*Rx(PI*.5)*S(.076),thread);
            blossom(b,root*T(.553,.339,.436)*Ry(.611),.144,7,chased,blue,lod,true);
            if(lod)rosette(b,root*T(.617,.162,.197)*Ry(1.106),.107,lod-1);
        }
    });
}
void visage(Batch&b,Mat m,int lod,float open=0){
    b.put(sculpt("matriarch"),m,porcelain.shape(SkinGold,Q(21,open,0,0)));
    b.add(coiffure(lod),m);
    b.add(tiara(lod),m);
}
}
