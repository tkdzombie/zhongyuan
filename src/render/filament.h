#pragma once
#include "props.h"
namespace hair {
void silverThread(Batch&b){
    const Surface silk=Surface(0xb6aca1,.414,.248,.012).shape(Silverstrand);
    const Surface charcoal=Surface(0x645a51,.53,.193,.031).shape(Silverstrand);
    const Surface frost=Surface(0xe4d8c4,.327,.357,.035).shape(Silverstrand);
    // Combed to a low pin. Wisps are independent tapered tubes, not marks on the face.
    for(int group=0;group<5;group++){
        auto fibres=assets.make("silver hair"+str(group),[&](Mesh&m){
            Random r(6123+group*891);
            bool loose=group==4;
            int n=loose?131:278;
            for(int j=0;j<n;j++){
                int side=j%2?-1:1;
                float phase=r.f()*TAU;
                float h=r.range(-.447,1.564);
                float y=.011+.119*sin(h);
                float x=.088*cos(h);
                float dz=r.range(.009,.046);
                float sc=r.range(.961,1.13);
                float dest=r.range(-.034,.031);
                v3 a=V(side*x*sc,y,dz);
                v3 b=V(.094*side*cos(.947*h)*sc,.021+.123*sin(h),-.053);
                v3 c=V(.068*side*cos(h*.69)*sc,.009+.103*sin(h),-.120);
                v3 d=V(.021*side,.01+dest,-.138);
                if(loose){
                    b.x+=.0061*side;
                    c.x+=side*r.range(.007,.034);c.y-=r.range(.011,.051);
                    if(r.yes(.341)){
                        d.y-=r.range(.097,.157);d.x+=side*r.range(.026,.062);
                    }
                }
                float w=loose?r.range(.000077,.000191):r.range(.000264,.00072);
                sweep(m,loose?27:23,4,[&](float t){
                    float e=sin(PI*t)*(.0014+.0017*loose);
                    v3 p=bez(a,b,c,d,t);
                    float jitter=e*(.57*sin(11*t+phase)+.51*cos(19*t+phase+1.13));
                    p.y+=jitter;
                    p.z-=.009*sq(sinf(PI*t))+.34*jitter;
                    p.x+=e*sin(13*t+phase*1.7)+side*.004*sin(t*PI);
                    return p;
                },[&](float t){return w*(.33f+.67f*powf(max(0.f,sinf(t*PI)),.391f));});
            }
        });
        auto mat=group==0?charcoal:group==1?silk.scale(.47):group==2?silk:group==3?silk.scale(.731):frost;
        b.put(fibres,ident(),group==4?mat.move(14,.2):mat);
    }
    for(int l=0;l<3;l++){
        auto coil=assets.make("hair braid"+str(l),[&](Mesh&m){
            Random r(5173+l*97);
            for(int i=0;i<211;i++){
                float t0=r.f()*TAU,w=r.range(.000167,.000411);
                float id=float(i)/211,dr=r.range(.74,1.117);
                sweep(m,39,4,[&](float u){
                    float t=u*5.761+t0;
                    float v=.48+id*2.31;
                    float f=.0637+.0037*cos(13*t+v*7.117)+.0037*sin(8*t-v*12);
                    return V(dr*f*cos(t)*sin(v),dr*f*cos(v),dr*f*sin(t)*sin(v));
                },[&](float u){return w*(.61+.39*sin(PI*u));});
            }
        });
        b.put(coil,T(0,.008,-.108)*Ry(.227*l)*Rz(l*.231),l==2?silk:l==1?silk.scale(.4):frost);
    }
    for(int group=0;group<4;group++){
        auto fibres=assets.make("low and crown "+str(group),[&](Mesh&m){
            Random r(481+61*group);
            for(int i=0;i<219;i++){
                float x=r.range(-.081,.081);
                float z=r.range(.026,.064);
                float y=.141-sq(x/.086)*.044;
                float f=r.range(.981,1.044);
                float w=r.range(.00021,.00064);
                float jitter=r.f()*TAU;
                float pull=r.range(-.021,.021);
                bool lo=i%2;
                auto g=[&](float t){
                    if(!lo){
                        v3 p=bez(V(x,.021+y*.49,z),V(x*1.126+.004,y+.056,-.013),V(x*.913+.003,y+.013,-.12),V(x*.46,.031,-.141),t);
                        p.y+=.014*sinf(t*PI)+.0024*sinf(t*9+jitter);
                        p.z-=.012*sinf(t*PI)+.0013*cosf(t*11+jitter);
                        p.x+=.009*sinf(t*PI)+.003*cosf(t*7+jitter);
                        return p*f;
                    }
                    v3 p=bez(V(x*.794,-.091+abs(x)*.21,-.076),V(x*1.03,-.097+pull,-.117),V(x*.84,-.056,-.138),V(x*.366,.019,-.134),t);
                    p.z-=.003*cosf(t*9+jitter);
                    p.x+=.007*sin(t*PI)+.0036*sin(t*6+jitter);
                    return p;
                };
                sweep(m,22,4,g,[&](float u){return w*(.62+.38*sin(PI*u));});
            }
        });
        b.put(fibres,ident(),group==0?charcoal:group==1?silk:group==2?frost:silk.scale(.59));
    }
    auto hairpin=T(-.003,.039,-.141)*Rz(-.24)*Ry(.053);
    auto brassWire=Surface(0xd79f59,.219,.81).map(BronzeOx,.149,.24);
    const auto coral=Surface(0xd34223,.318,.137).map(Marble,.31,.47);
    b.put(cylinder,hairpin*Rz(1.571)*S(.00261,.221,.00261),brassWire);
    auto m=hairpin*T(.107,0,-.001);
    b.put(ball,m*S(.0071),jade);
    for(int k=0;k<7;k++){
        b.put(ball,m*Rz(TAU*k/7)*T(.01,0,0)*S(.008,.0051,.0041),coral);
        b.put(ringGeo(.123,27,7),m*Rz(TAU*k/7)*T(.01,0,0)*Rx(PI*.5)*S(.0081,.0041,.0051),brassWire);
    }
    b.put(ball,m*T(0,0,-.0061)*S(.0047),brassWire);
}
}
