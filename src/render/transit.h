#pragma once
#include "rivertown.h"
namespace city {
static float powerEll(float t,float p){return copysignf(powf(fabsf(t),p),t);}
static v3 cabSkin(float u,float v){
    // Fibreglass bow. v is the height across the windscreen; u angles around its convex nose.
    float y=.49+v*3.58f;
    float rolloff=.17*sq(ss(v,.18,0))+.34*sq(ss(v,.816,1));
    float a=(u-.5f)*PI;
    float taper=.105*sinf(v*PI)-.089f*sq(v);
    float x=8.14+(1.978-.57*sq(v)-rolloff)*powerEll(cosf(a),.58);
    return V(x,y,(1.461+taper-rolloff)*powerEll(sinf(a),.68));
}
static void nose(Batch&b,bool lead,int lod){
    Surface clr=Surface(0xefede1,.238,.317).map(Concrete,.074,.132,2,1);
    Surface paint=Surface(0x195562,.244,.37,.021);
    Surface glass=Surface(0x19242c,.127,.72).map(Concrete,.11,.13,2,2);
    Surface contact=Surface(0x272625,.47,.59);
    Surface trim=Surface(0x8e949a,.219,.71);
    auto part=[&](string name,float lo,float hi,float scale,Surface mat,int nq=18){
        auto g=assets.make("mtr.org/"+name+str(lod),[&](Mesh&m){
            m.sheet(lod?76:22,lod?nq:4,[&](float u,float v){
                v3 p=cabSkin(u,mix(lo,hi,v));return p+X*(.012f*scale)+Z*(scale*p.z*.009f);
            },1,1,true);
        });
        b.put(g,ident(),mat);
    };
    b.put(bevelBox(.14,3),T(8.45,2.26,0)*S(1.3,3.31,2.95),clr);
    part("cab",0,1,0,clr,32);
    part("mask",.292,.872,.81,black,30);
    part("wind",.342,.799,1.5,glass,34);
    part("skirt",.072,.143,.99,paint,5);
    part("accent",.208,.248,1.21,paint,4);
    part("grille",.004,.103,1.33,contact,8);
    b.put(cube,T(9.53,3.48,0)*Rz(.265)*S(.56,.39,1.94),black);
    b.put(plane,T(9.821,3.536,0)*Rz(.265)*Ry(PI/2)*S(1.89,.318,1),town::signMat(0,2.79));
    b.box(V(9.94,.76,0),V(.54,.42,.86),iron);
    b.put(bevelBox(.17,3),T(9.04,.44,0)*S(1.91,.48,2.62),iron);
    b.box(V(10.27,.789,0),V(.29,.124,.49),contact);
    for(int k:{-1,1}){
        Mat lamp=T(10.063,1.237,k*1.024)*Ry(-.29*k);
        b.put(bevelBox(.132,3),lamp*S(.254,.44,.747),black);
        b.put(bevelBox(.125,3),lamp*T(.126,0,0)*S(.048,.37,.692),trim);
        b.put(bevelBox(.12,3),lamp*T(.146,0,0)*S(.057,.298,.631),contact);
        for(int j:{-1,1}){
            auto led=lamp*T(.19,0,.14*j)*Rz(PI/2);
            b.put(roundPost,led*S(.128,.053,.128),trim);
            b.put(roundPost,led*T(0,-.024,0)*S(.109,.032,.109),fire(lead?(k==j?0xfff2db:0xc2edff):0xff1603,k==j?17:6));
        }
        if(lod){
            // Wiper arms, service panel catches and segmented anti-climber.
            v3 base=V(10.106,1.729,k*.47);
            b.rod(base,base+V(-.016,.075,0),.036,black);
            b.rod(base,base+V(-.033,.321,k*.45),.015,contact);
            b.rod(base+V(-.014,.28,k*.176),base+V(-.088,.371,k*.712),.013,contact);
            for(int q=0;q<3;q++)b.box(V(10.041,.584+.071*q,k*.81),V(.12,.047,.649),trim);
            b.box(V(10.178,.894,k*.51),V(.015,.033,.146),contact);
            for(int q=0;q<3;q++)b.put(pin,T(10.032,1.813+.144*q,k*1.35)*Rz(PI/2)*S(.016,.063,.016),trim);
        }
        b.put(bevelBox(.167,2),T(8.21,2.665,k*1.542)*S(.62,1.19,.195),paint);
        b.put(bevelBox(.167,2),T(8.21,2.665,k*1.593)*S(.52,1.083,.15),glass);
        b.put(torus,T(9.7,1.06,.748*k)*Ry(-PI/2)*Rx(PI/2)*S(.123),trim);
    }
    b.put(ringGeo(.135,36,6),T(10.165,1.302,0)*Ry(PI/2)*Rx(PI/2)*S(.154),paint);
    b.rod(V(10.167,1.344,-.17),V(10.167,1.344,.17),.022,paint,pin);
    b.rod(V(10.167,1.21,0),V(10.167,1.391,0),.021,paint,pin);
}
void wagonDetails(Batch&b,int type){
    for(int k:{-1,1}){
        Mat side=Ry(k==1?0:PI);
        Surface stripe=Surface(0x145f72,.26,.31,.054);
        b.put(plane,side*T(-2.49,1.219,1.577)*S(3.23,.384,1),town::signMat(1,.386));
        b.box(side,V(2.91,1.172,1.568),V(.59,.47,.041),Surface(0x135364,.27,.41,.13));
        b.put(ringGeo(.176,24,6),side*T(2.91,1.172,1.599)*Rx(PI/2)*S(.165),Surface(0xfafff1,.29,.53,.28));
        b.box(side,V(0,3.67,1.517),V(type?16.:17.6,.047,.038),stripe);
        for(int n=0;n<28;n++){
            float px=-8.36+n*.6;
            b.box(side,V(px,3.78,1.44),V(.39,.065,.051),iron);
        }
        for(int q:{-1,1}){
            Mat door=side*T(q*5.81,1.97,1.65);
            b.box(door,V(0,1.364,0),V(.162,.067,.101),fire(0xff7420,1.5));
            for(int v:{-1,1}){
                b.box(door,V(v*.84,0,0),V(.051,2.63,.075),iron);
                b.box(door,V(v*.462,-.52,0),V(.078,.136,.064),stripe);
                b.box(door,V(v*.846,.242,0),V(.056,.37,.08),Surface(0xffb52f,.48,.21,.17));
                b.box(door,V(v*.49,-1.11,0),V(.81,.05,.069),stripe);
            }
            b.box(door,V(0,-1.28,0),V(1.82,.056,.12),iron);
            b.box(door,V(0,.128,.045),V(.04,2.42,.039),black);
            for(int j=0;j<4;j++)b.box(side,V(q*3.6,.776+j*.047,1.461),V(.98,.021,.101),iron);
        }
        b.rod(V(-8.6,.78,k*1.28),V(8.47,.78,k*1.28),.041,iron,pin);
        b.rod(V(-8.6,.56,k*1.32),V(8.47,.56,k*1.32),.037,iron,pin);
        b.box(V(-.23,.41,k*1.38),V(7.93,.66,.234),iron);
        for(int j=0;j<9;j++)b.box(V(1.74,.17+j*.064,k*1.521),V(1.61,.029,.085),black);
        for(int j:{-1,1}){
            v3 p=V(j*6.17,.488,k*1.11);
            b.box(p,V(3.56,.17,.21),iron);
            for(int l:{-1,1}){
                for(int n=0;n<5;n++){
                    b.put(ringGeo(.153,12,4),T(p+V(l*1.18,.052*n-.21,k*.12))*S(.13),black);
                }
                b.rod(p+X*l*.63,p+X*l*.63+Y*.24,.095,iron,pin);
                b.rod(p+V(l*1.27,-.17,0),p+V(l*.44,.21,.1),.049,iron,pin);
            }
        }
    }
}
void trussDetails(Batch&b){
    auto beamOff=[&](v3 a,v3 z,float w,float h,Surface s){
        b.beam(a,z,w,h,s);v3 d=norm(z-a);v3 side=norm(cross(Y,d));
        for(int j:{-1,1})b.beam(a+side*(.5f*j*w),z+side*(.5f*j*w),.056,h+.17,s.scale(.72));
    };
    Surface steel=Surface(0x53636a,.31,.73).map(Rust,.41,.64,1.5,1.5);
    Surface enamel=Surface(0x912f19,.34,.41).map(Flake,.46,.58,.6,3);
    for(int k:{-1,1}){
        b.box(V(0,42.21,k*3.36),V(730,.039,.045),black);
        b.box(V(0,43.39,k*4.81),V(730,.47,.51),steel);
        b.box(V(0,43.12,k*4.38),V(730,.27,.11),iron);
        b.box(V(0,37.19,k*5.83),V(730,.29,.41),black);
        for(int off=0;off<4;off++)b.rod(V(-331,37.03+off*.11,k*6.25),V(331,37.03+off*.11,k*6.25),.041,steel,pin);
        for(int j=-26;j<=26;j++){
            float x=9.6*j;
            v3 p=V(x,36.45,k*6.82),q=V(x,43.81,k*12.77),tip=V(x,43.51,k*4.92);
            for(int l:{-1,1}){
                beamOff(p+V(l*.306,0,0),q+V(l*.306,0,0),.05,.83,enamel);
                b.box(V(x+.37*l,37.03,k*6.263),V(.092,.92,.97),steel);
            }
            b.rod(p+V(.24,0,-k*.2),q+V(.24,0,-k*.2),.047,iron,pin);
            b.box(p+V(0,1.05,k*.56),V(1.52,1.01,.32),enamel);
            b.box(tip,V(1.2,.74,1.44),iron);
            b.box(tip-Y*.53,V(1.02,.26,.17),steel);
            b.box(tip-Y*.628,V(1.0,.09,.22),fire(0xffddbc,2.04));
            for(int n=0;n<3;n++)b.box(V(x+3.14*n,43.76,0),V(.121,.284,24.21),steel);
            if(j%2==0){
                b.rod(p+V(.22,3.15,k*1.6),tip+V(.022,-.49,-k*2.21),.054,steel,pin);
                b.rod(tip+V(0,-.22,-k*2.21),tip+V(0,-.88,-k*2.21),.042,iron,pin);
            }
            if(j%4==1){
                b.box(V(x,39.33,k*6.74),V(.51,1.33,.55),black);
                b.put(post,T(x-.272,39.65,k*6.74)*Rz(PI*.5)*S(.104,.061,.104),fire(0x32ffca,4.3));
                b.rod(V(x,36.8,k*6.74),V(x,39.33,k*6.74),.082,steel);
            }
        }
    }
}
void railLight(Show&s,float focus){
    for(int i=-4;i<=4;i++){
        float x=roundf(focus/9.6f)*9.6f+9.6*i;
        for(int k:{-1,1}){
            v3 p=V(x,42.71,k*4.52);
            s.lamp(p,0xffdeb7,6.7,.84,9.68);
            glow(s,p,1.81,0xffda9c,.17);
            s.mote(p-Y*2.31f,1.42,V(.99,.79,.49),.043,6,Y*-5.01f);
        }
    }
}
}
