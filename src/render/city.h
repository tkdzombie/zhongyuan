#pragma once
#include "props.h"
#include "rivertown.h"
#include "transit.h"
#include "office.h"
// The mountain city: river runs north (-Z). The two-deck crossing is centred at Z=0.
namespace city {
const Surface cement=Surface(0xc0bec2,.61,.06).map(Concrete,.84,.64,2,2);
const Surface marine=Surface(0x393c45,.24,.35).map(Slate,.42,.84,2,2);
const Surface steel=Surface(0x9ba4ab,.32,.68).map(Rust,.24,.36,2,2);
const Surface red=Surface(0xd74321,.38,.34,.088).map(Flake,.22,.34,4,2);
const Surface asphalt=Surface(0x454449,.18,.42).map(Basalt,.47,.84,4,12);
const Surface softlight=fire(0xffb765,2.21);
const Surface coollight=fire(0x98eaff,1.72);
const Surface diamondlight=fire(0xff5422,2.82);
void moon(Show&s,float yaw=.03f,float elevation=.245f,float r=.027f,unsigned hex=0xffedc8,float strength=2.2){
    s.w.custom[0]=vec4(norm(V(sinf(yaw),tanf(elevation),-cosf(yaw))),r);s.w.custom[1]=vec4(lin(hex)*strength,.19);
}
void night(Show&s,float blue=1,float speed=1){
    s.w.sun=vec4(norm(V(.21,.39,-.88)),.021f);
    s.w.key=Q(.32,.49,.69,.86);
    s.w.dome=Q(.095,.15,.23,0);s.w.soil=Q(.021,.022,.036,0);
    s.w.env=Q(CityNight,-.23,2.46,.44);
    s.w.sky=Q(.833,.67,1,3.81);
    s.w.haze=Q(.022,.046,.074,.00192);
    s.w.fog=Q(.00197,40,.61,2);s.w.wind=Q(.73,.01,-.56,1271);
    s.w.custom[2].x=.61;
    s.w.grade=Q(.96,1.016,blue,.95);
    s.w.film=Q(1,.206,.93,.008);
    s.w.water=Q(0,.39,speed,.64);
    s.w.ocean=Q(1.35,1,.34,1.04);
    s.w.seaColor=Q(.006,.018,.029,1);
    s.w.bloom=Q(.291,.079,.36,.117);
    s.w.custom[4]=Q(1.24,6.1,0,0);
    s.near=.13;
    moon(s,.132,.35,.021);
    s.water=true;
}
void building(Batch& b,Mat root,float w,float d,float height,int style,int seed,int lod=1,float lights=1){
    Random r(seed*131);
    int levels=max(3,int(height/r.range(2.97,3.8)));
    float levelH=height/levels;
    float glassw=r.range(.23,.38),glassh=r.range(.22,.356);
    float lightfrac=r.range(.26,.58),lightPower=r.range(.63,2.46)*lights;
    float windowsize=r.range(2.1,3.73);
    bool silicon=style==1||style==4;
    if(silicon){glassw=r.range(.412,.466);glassh=r.range(.31,.423);lightfrac=r.range(.21,.42);windowsize=r.range(1.52,2.05);lightPower*=r.range(.26,.78);}
    v3 coat=mix(lin(0x585354),lin(0xc3c1b3),r.f());
    Surface facade=Surface(coat,.43,.16).map(Concrete,.53,.43,1,1);
    if(silicon)facade=Surface(mix(lin(0x263950),lin(0x536474),r.f()),.24,.49);
    // Each face carries discrete window bays, reflective glazing, blinds, and floor circuits.
    auto mat=[&](float x,int k){
        return Surface(facade).emit(lightPower).shape(silicon?FacadeGlass:Apartment,Q(glassw,glassh,lightfrac,0)).texUV(Q(roundf(x/windowsize),levels,0,0)).seedAt(rnd(seed*4+k)*21);
    };
    if(lod<=0)b.put(cube,root*T(0,height*.5,0)*S(w,height,d),mat(w,0));
    else{
        b.box(root,Y*height*.5f,V(w-.14,height,d-.14),facade);
        for(int k=0;k<4;k++){
            float x=k%2?d:w,z=k%2?w:d;
            b.put(plane,root*Ry(k*PI*.5f)*T(0,height*.5,z*.5f)*S(x,height,1),mat(x,k));
        }
    }
    if(lod<0)return;
    auto box=[&](v3 p,v3 size,Surface m){b.box(root,p,size,m);};
    box(Y*(height+.52f),V(w*1.03f,1.2,d*1.03f),steel);
    float machineH=min(height*.17f,r.range(3,10));
    box(Y*(height+machineH*.5f),V(w*.71,machineH,d*.68),silicon?marine:cement);
    float top=height+machineH;
    if(style==0||style==2){
        for(int k:{-1,1})for(int z:{-1,1}){
            v3 pt=V(k*(w*.5-.73),height*.5,z*(d*.5-.78));
            if(lod>=1)box(pt,V(2.03,height+1.8,1.94),cement);
            if(k+z==0){
                box(V(k*(w*.5-.72),height+1.77,z*(d*.5-.71)),V(.38,.55,.38),fire(0xff301a,7*lights));
            }
        }
        if(lod>0){
            int fins=style==0?2:4;
            for(int k:{-1,1})for(int j=1;j<fins;j++){
                box(V(w*(float(j)/fins-.5),height*.5,k*d*.5f),V(1.67,height+1.1,2.18),cement);
            }
            int step=lod>=2?1:5;
            for(int j=1;j<levels;j+=step){
                float y=j*levelH;
                box(V(0,y,0),V(w+.47,.15,d+.6),steel);
                if(lod==2)for(int k:{-1,1}){
                    float front=k*d*.5f;
                    for(int l:{-1,1}){
                        float tx=l*w*.32;
                        box(V(tx,y,front+k*.63),V(w*.218,.32,1.43),cement);
                        box(V(tx,y+.64,front+k*1.39),V(w*.218,1.07,.08),marine);
                        box(V(tx,y+1.26,front+k*1.39),V(w*.219,.062,.095),iron);
                        if(r.yes(.8)){
                            box(V(tx-w*.12,y+.62,front+k*.39),V(.97,.86,.76),cement);
                            b.put(post,root*T(tx-w*.12,y+.62,front+k*.794)*Rx(PI/2)*S(.33,.09,.33),iron);
                        }
                    }
                }
            }
        }
        if(r.yes(.27f)){
            box(Y*(top+3.9f),V(.15,8,.15),steel);box(Y*(top+4.46f),V(3,.09,.08),steel);
        }
    }else{
        float t=r.f();
        unsigned col=t<.30?0x7ccaff:t<.52?0x428ce8:t<.64?0xe95034:t<.73?0xffb355:0xaddcf0;
        float power=r.range(.5f,2.75f)*lights;
        Surface band=fire(col,power);
        for(int k:{-1,1})for(int z:{-1,1}){
            v3 pt=V(k*w*.5,height*.5,z*d*.5);
            box(pt,V(.92,height+1.2,.92),steel);
            box(pt+V(k*.52f,0,z*.44f),V(.24,height,.24),band);
            box(V(k*w*.5,height+1.9f,z*d*.5),V(.3,.7,.3),fire(0xff2717,7*lights));
        }
        box(Y*(height-.03f),V(w+.65,.58,d+.65),band);
        if(lod&&style==4){
            for(int k:{-1,1})for(int l=-3;l<=3;l++){
                float len=height*(.3+.16*cosf(l*.92));
                box(V(l*w*.125,height-len*.5,k*(d*.5+.19)),V(.14,len,.15),band);
            }
        }
        if(lod>0){
            for(int l=1;l<levels;l+=4){
                box(Y*(l*levelH),V(w+.31,.35,d+.31),steel);
                if(style==3&&l%16==1)box(Y*(l*levelH+.28f),V(w+.21,.21,d+.21),band);
            }
            for(int k:{-1,1})for(int l=-3;l<=3;l++){
                box(V(l*w*.125,height*.5,k*d*.5f),V(.228,height,.41),steel);
            }
        }
        if(style==4 || height>245){
            box(Y*(top+1.2f),V(w*.51,2.4,d*.45),band);
            for(int k:{-1,1}){
                float tall=height*.115;
                v3 p=V(k*w*.172,top,0);
                box(p+Y*tall*.5f,V(.49,tall,.49),steel);
                box(p+Y*tall,V(.6,1.6,.6),fire(0xff390f,9*lights));
            }
        }
    }
    if(lod>0)for(int j=0;j<4;j++){
        float w1=r.range(1.7,4.3),x=r.range(-.26,.26)*w;
        v3 p=V(x,top+.8,r.range(-.22,.22)*d);
        box(p,V(w1,1.6,w1*.7),cement);
        b.put(pin,root*T(p+Y*.82f)*S(.33*w1,.1,.33*w1),marine);
    }
}
Geo terrain(int k){
    return assets.make("terrain:"+to_string(k),[&](Mesh&m){
        m.sheet(92,168,[=](float u,float v){
            float f=fbm(7*u+2.1*k,10*v+4,7,k*1071+4139);
            float h=1+223*powf(u,1.1)*(.44f+1.14*f)+8*f;
            return V(215+u*1150,h,1470-2940*v);
        },57,126);
    });
}
const Batch& cityBanks(int detail,int variation=0){
    return cached("banks"+str(detail)+":"+str(variation),[&](Batch&b){
        Random r(9809+variation*713);
        if(variation==0)town::highrises(b,detail);
        for(int k:{-1,1}){
            Mat R=S(k,1,1);
            b.put(terrain(k+1),R,Surface(0x607569,.8).map(Basalt,.87,.46,1,1));
            b.box(R,V(260,2,0),V(89,9.5,2590),Surface(0x9b9690,.47).map(Masonry,.73,.89,4,128));
            b.box(R,V(255,6.69,0),V(82,.53,2590),asphalt);
            for(int l=0;l<6;l++){
                float x=278+65*l+8*l*l;
                for(int j=-22;j<=20;j++){
                    float z=j*61+r.range(-10,10),size=r.range(22,41);
                    float v=.55+.34*sinf(j*.53f+l*.75f)+.16*cosf(j*.19f);
                    float y=5+sq(float(l))*3.22f;
                    float h=r.range(46,184)*(.49+v*.69);
                    if(l==2&&j%7==0)h*=1.46;
                    if(k<0)h*=.79;
                    if(k<0&&variation==0&&l<=1&&z>=90&&z<=270)h*=.321;
                    float dx=x+r.range(-11,12);
                    if(fabsf(z)<75)h*=.64f;
                    int style=r.yes(.44+.044*l)?r.rint(2)*2:1+r.rint(4);
                    int lod=(detail&&l<=1&&fabsf(z)<610)?1:(l<=3&&fabsf(z)<983?0:-1);
                    building(b,R*T(dx,y-9,z)*Ry(r.range(-.23,.23)),size,r.range(22,46),h+9,style,r.rint(1903831),lod);
                }
            }
            // Raised riverfront embankment with pools of sodium light.
            b.box(R,V(223,7.13,0),V(15,.38,2590),marine);
            for(int j=-62;j<=62;j++){
                v3 p=point(R,V(217.5,7,j*20.25));
                b.rod(p,p+Y*6.03f,.09,steel,pin);
                b.rod(p+Y*6,p+Y*6+X*k*1.73f,.118,steel,pin);
                b.box(p+Y*5.91f+X*k*1.65f,V(.82,.22,.52),fire(0xffc07b,13));
                b.box(p+V(0,-2.6,0),V(4.66f,5.96,1.43),cement);
                b.box(p+V(-k*2.41f,-.4,0),V(.11,.14,20.25),softlight);
                if(j%4==0)b.box(p+V(k*31.f,2.1,0),V(9,4.45,51),Surface(0x503e34,.37,.13,1.05).shape(FrameWindow,Q(.44,.41,.89,0)).texUV(Q(9,1,0,0)).seedAt(j));
            }
            for(int j=-2;j<=2;j++){
                float x=287+5*j,hh=181+139*(1-abs(j)*.27f);
                if(k<0)continue;
                building(b,T(k*x,5,-503.1+k*j*60)*Ry(-k*.23),38,43,hh,4,158+j+72*k,1);
            }
            if(k>0)b.box(R,V(286,184,-500),V(43,9,291),steel);
            if(k>0)b.box(R,V(286,190,-500),V(44,1,291),coollight);
            town::frontage(b,k,detail);
            // The outer ring viaduct
            b.box(R,V(236,26,0),V(19,2,2100),cement);
            b.box(R,V(236,27.12,0),V(19.36,.41,2100),asphalt);
            b.box(R,V(226.31,26.56,0),V(.22,.36,2100),softlight);
            for(int j=-28;j<=28;j++)b.box(R,V(236,15,37*j),V(8,23,3),cement);
        }
    });
}
void bankLights(Show&s,float time,int count=1){
    Random r(995);
    for(int k:{-1,1}){
        for(int j=-62;j<62;j++){
            auto pt=V(k*219.03,12.93,j*20.25);
            glow(s,pt,6.86,0xff9847,.27);
            glow(s,pt,2.21,0xffc168,1.36);
        }
        for(int j=0;j<142*count;j++){
            float a=r.f(),q=r.range(10,22),sz=r.range(1.57,4.7);
            int side=r.yes(.5)?-1:1;
            float z=1710*frac(a+side*q*time/1710)-855;
            v3 p=V(k*236+side*r.range(2,8),28,z);
            s.b.box(p,V(1.8,1.3,3.9),iron);
            for(int o:{-1,1}){
                v3 u=p+X*o*.58f;
                s.mote(u+Z*(2*side),.27,V(9,6.8,4.8),1,3,Z*sz);
                s.mote(u-Z*(2*side),.32,V(8,.34,.043),1,3,Z*sz);
            }
        }
    }
}
const Batch& crossing(int quality){
    return cached("doubleDeck"+str(quality),[&](Batch&b){
        if(quality)trussDetails(b);
        // Separate upper road and suspended lower metro line. Main span 310 m.
        const float deck=45.f,sub=36.8;
        b.box(V(0,deck-.88,0),V(732,1.54,28.7),cement);
        b.box(V(0,deck,0),V(730,.24,28.96),asphalt);
        b.box(V(0,sub-.6,0),V(730,1.08,13.4),red);
        b.box(V(0,sub,0),V(730,.24,13.47),cement);
        b.box(V(0,deck+.49,0),V(730,.78,.83),steel);
        for(int k:{-1,1}){
            b.box(V(0,deck-.6,k*14.46),V(730,1.4,.41),red);
            b.box(V(0,deck+.25,k*14.7),V(730,.145,.18),softlight);
            b.box(V(0,deck-.91,k*14.7),V(730,.21,.17),diamondlight);
            b.box(V(0,deck+.52,k*13.51),V(730,1.04,.46),cement);
            b.box(V(0,deck+1.04,k*13.51),V(730,.093,.61),steel);
            b.box(V(0,deck+.2,k*12.54),V(730,.058,.157),Surface(0xf9b045,.4,.01,.46));
            for(int i=-97;i<=97;i++)for(int j=1;j<=2;j++){
                b.box(V(i*3.6,deck+.14,k*(.54+4*j)),V(1.8,.022,.118),Surface(0xfffabe,.4,.01,.33));
            }
            for(int n:{-1,1}){
                b.box(V(0,sub+.45,k*2.72+n*.72),V(730,.19,.169),steel);
                b.box(V(0,sub+.26,k*2.72+n*.72),V(730,.18,.24),iron);
            }
            b.box(V(0,sub+1.06,k*6.75),V(730,.09,.082),steel);
            b.box(V(0,sub+.5,k*6.75),V(730,.065,.062),steel);
            b.box(V(0,sub+5.91,k*2.72),V(730,.027,.03),iron);
            b.box(V(0,sub-.29,k*6.75),V(730,.22,.15),coollight);
            for(int j=-37;j<=37;j++){
                v3 p=V(j*9.6,sub-.42,k*6.83);
                v3 q=V(j*9.6,deck-1.2,k*12.78);
                b.beam(p,q,.56,.67,red);
                b.beam(p,q+X*9.6f,.45,.49,red);
                b.beam(p+Z*(.28*k),q+Z*(.28*k),.12,.125,diamondlight);
                b.box(V(j*9.6,deck-2.01,0),V(.53,.83,25.2),iron);
                b.box(V(j*9.6,sub-1.02,0),V(.61,1.21,13.9),red);
                b.box(V(j*9.6,deck-2.46,k*4.52),V(5.7,.093,.23),fire(0xffeccd,2.9));
                if(quality>0)for(int t=0;t<4;t++){
                    b.box(V(j*9.6+t*2.4,sub+.61,k*6.7),V(.068,1.24,.064),iron);
                }
                if(j%3==0){
                    v3 base=V(j*9.6,deck,k*12.84);
                    v3 top=base+Y*8.92f;
                    b.rod(base,top,.127,steel);
                    b.rod(top,top+V(0,.51,-k*2.5),.083,steel,pin);
                    b.box(top+V(0,.48,-k*2.5),V(.49,.16,1.41),steel);
                    b.box(top+V(0,.36,-k*2.5),V(.46,.061,1.26),fire(0xffdc96,12));
                }
            }
        }
        if(quality>0)for(int j=-390;j<=390;j++){
            for(int k:{-1,1})b.box(V(j*.82,sub+.19,k*2.72),V(.18,.19,2.66),timber);
        }
        for(int i:{-1,1}){
            float x=151*i;
            for(int side:{-1,1}){
                v3 a=V(x,-3,side*6.1),b0=V(x,43,side*18.55),c=V(x,139,side*4.1),e=V(x,157,side*3.25);
                b.beam(a,b0,9.33,6.18,red);
                b.beam(b0,c,6.39,5.2,red);
                b.beam(c,e,6.45,5.18,red);
                b.beam(a+Z*(side*3.15),b0+Z*(side*3.15),8.4,.21,Surface(0xff5825,.36,.12,.48));
                b.beam(b0+Z*(side*2.48),c+Z*(side*2.52),5.38,.12,Surface(0xff5c1c,.31,.35,.29));
                for(int sign:{-1,1}){
                    auto u=X*(sign*3.25f)+Z*(side*2.14f);
                    b.beam(b0+u,c+u,.21,.19,diamondlight);
                    b.beam(c+u,e+u,.24,.2,diamondlight);
                    b.beam(a+u,b0+u,.23,.21,softlight);
                }
                for(int j=0;j<15;j++){
                    v3 mid=mix(b0,c,(j+.4)/15.f);
                    b.put(cube,T(mid)*Rx(-side*.15)*S(6.54,.184,5.27),steel);
                }
                for(int j=0;j<20;j++){
                    v3 mid=mix(c,e,j*.052f);
                    b.box(mid,V(6.66,.14,5.43),softlight);
                }
                b.box(e+Y*.26,V(6.76,.61,5.51),steel);
                b.rod(e,e+Y*3,.085,iron,pin);b.orb(e+Y*3,.34,fire(0xff1007,10),pearl);
                // Two fan arrays and warm marker lights on the cables.
                for(int lane:{-1,1})for(int j=0;j<22;j++){
                    float dist=21.2+5.86*j;
                    v3 anchor=V(x+lane*dist,45.3,side*13.99);
                    v3 attach=mix(b0,c,.407f+j*.0281f)+X*float(lane)*2.14f;
                    b.rod(anchor,attach,.101,Surface(0xffbc85,.33,.48,.24),pin);
                    b.rod(anchor,mix(anchor,attach,.038f),.242,red,post);
                    b.rod(attach,mix(attach,anchor,.044f),.191,steel,pin);
                    if(j%2==0){
                        for(int led=1;led<7;led++)b.orb(mix(anchor,attach,float(led)/7),.112,fire(0xffac64,3.31),pearl);
                    }
                }
            }
            b.box(V(x,.63,0),V(18.8,4.6,23.6),cement);
            b.box(V(x,3.4,0),V(16.4,1.02,22),marine);
            b.box(V(x,34.4,0),V(14.4,5.16,40.4),red);
            b.box(V(x,32.78,0),V(14.52,.39,40.5),diamondlight);
            b.box(V(x,128.4,0),V(6.4,5.9,12.6),red);
            b.box(V(x,144,0),V(5.84,1.3,12.8),steel);
            for(int j=0;j<2;j++){
                b.box(V(i*(244+j*64),16,0),V(8.1,37,10.4),cement);
                b.box(V(i*(244+j*64),32,0),V(11.4,5.7,22.2),cement);
            }
        }
    });
}
const Batch& miniCar(int tone,int lod){
    return cached("car"+str(tone)+":"+str(lod),[&](Batch&b){
        unsigned cols[]={0xe4e2d9,0x873129,0xd5a635,0x313a46,0x385876,0x191b20};
        Surface paint=Surface(cols[tone%6],.23,.51);
        Geo body=lod?bevelBox(.114,2):cube;
        b.put(body,T(0,.66,0)*S(4.51,.76,1.81),paint);
        b.put(body,T(-.27,1.14,0)*S(2.51,.69,1.72),marine);
        b.box(V(-.27,1.48,0),V(2.1,.097,1.6),paint);
        for(int j:{-1,1}){
            b.box(V(2.257,.73,.61*j),V(.096,.153,.421),fire(0xfff7db,10.2));
            b.box(V(-2.257,.817,.61*j),V(.085,.147,.51),fire(0xff1e04,6.7));
            if(lod)for(int k:{-1,1}){
                b.put(post,T(k*1.41,.34,j*.861)*Rx(PI/2)*S(.33,.24,.33),black);
                b.put(post,T(k*1.41,.34,j*.996)*Rx(PI/2)*S(.21,.035,.21),steel);
            }
        }
    });
}
void traffic(Show&s,float time,float bright=1){
    Random r(811);
    for(int j=-12;j<=12;j++)for(int k:{-1,1}){
        v3 p=V(j*28.8,54.24,k*10.41);
        glow(s,p,4.1,0xffb665,.29*bright);
        glow(s,p,1.12,0xffdaa5,1.21*bright);
        s.mote(p,.59,lin(0xffaa55)*.09f*bright,1,7,X*7.5f);
    }
    for(int k:{-1,1})for(int j=0;j<3;j++){
        float speed=21.f-j*3.5;
        for(int i=0;i<22;i++){
            float x=(frac((i+r.range(.15,.9))/22+speed*time/720.f)-.5)*720*k;
            v3 p=V(x,45.145,k*(2.36+j*4.05));
            int tone=r.rint(6);
            s.b.add(miniCar(tone,len(s.eye-p)<41),T(p)*Ry(k==1?0:PI),bright);
            for(int lamp:{-1,1}){
                v3 a=p+V(2.31*k,.72,lamp*.62);
                v3 b=p+V(-2.33*k,.74,lamp*.62);
                float fr=dot(norm(s.eye-p),X*k);
                if(fr>-.11f)glow(s,a,1.5,0xffe9c7,1.39*bright);
                if(fr<.19f)glow(s,b,.97,0xff2608,.98*bright);
                s.mote(a+X*k*.78f,.19f,V(3.2,2.7,1.8)*bright,.71,3,X*k*2.8f);
                s.mote(b-X*k*.89f,.22f,V(3.7,.18,.03)*bright,.71,3,X*k*3.8f);
            }
        }
    }
}
const Batch& carriage(int type,int lod){
    return cached("MRT:"+str(type)+":"+str(lod),[&](Batch&b){
        Surface porcelain=Surface(0xded9c2,.27,.32);
        Surface accent=Surface(0x247b8c,.26,.36,.041);
        Surface pane=Surface(0x1c2832,.18,.42);
        Geo caseGeo=bevelBox(.12,lod?6:3);
        bool lead=type!=0;
        b.put(caseGeo,T(lead?-.43:0,2.22,0)*S(lead?17.68:18.54,3.48,3.11),porcelain);
        b.put(caseGeo,T(lead?-.51:.024,2.49,0)*S(lead?17.51:18.61,1.62,3.16),pane);
        b.put(caseGeo,T(lead?-.49:0,1.47,0)*S(lead?17.65:18.63,.27,3.14),accent);
        b.box(V(0,.5,0),V(18.14,.78,2.51),iron);
        b.box(V(-9.63,2.12,0),V(1.3,3.29,2.8),black);
        b.box(V(0,4.07,0),V(14.6,.45,2.05),steel);
        for(int j=-4;j<=4;j++)b.box(V(j*1.58,4.32,0),V(.97,.11,1.53),iron);
        for(int k:{-1,1}){
            b.put(plane,T(lead?-.49:0,2.51,k*1.592)*Ry(k==1?0:PI)*S(lead?16.1:17.26,1.385,1),Surface(0x072032,.13,.23,2.8).shape(TrainGlass,Q(.432,.448,1,0)).texUV(Q(12,1,0,0)).seedAt(.19f*type+k));
            b.box(V(0,3.48,k*1.536),V(17.37,.055,.069),fire(0x72ecda,.92));
            for(int j:{-1,1}){
                b.box(V(j*5.8,1.9,k*1.556),V(2.34,2.65,.066),steel);
                b.box(V(j*5.8,2.01,k*1.594),V(.046,2.68,.038),iron);
                b.box(V(j*5.8,2.57,k*1.62),V(1.62,1.21,.042),pane);
                for(int v:{-1,1}){
                    b.box(V(j*5.8+v*.39,2.53,k*1.654),V(.63,1.04,.042),fire(0xc4ddd3,.91));
                    b.put(post,T(j*6.36+v*.82,.46,k*.75)*Rx(PI/2)*S(.465,.27,.465),iron);
                    if(lod){
                        b.put(roundPost,T(j*6.36+v*.82,.46,k*.934)*Rx(PI/2)*S(.281,.09,.281),steel);
                        b.rod(V(j*6.36+v*.82,.46,k*.95),V(j*6.36,.94,k*1.15),.065,steel);
                    }
                }
            }
        }
        if(lead)nose(b,type==1,lod);
        if(lod)wagonDetails(b,type);
        if(lod){
            b.rod(V(-.94,4.46,0),V(.41,4.96,0),.047,steel);
            b.rod(V(.41,4.96,0),V(-.7,5.365,0),.058,black);
            b.rod(V(-.7,5.365,-1.1),V(-.7,5.365,1.1),.048,steel);
        }
    });
}
void metro(Show&s,float x,int lane=1,int lod=1,int count=6,float light=1){
    // x is the leading edge in world space.
    Mat root=T(x,37.345,2.72*lane)*Ry(lane>0?0:PI);
    for(int j=0;j<count;j++){
        Mat car=root*T(-10.14-j*19.85,0,0);
        if(j==count-1)car=car*Ry(PI);
        s.b.add(carriage(j==0?1:j==count-1?2:0,lod),car,light*(.91+.13*rnd(j+291)));
        if(j==0)for(int k:{-1,1}){
            v3 p=point(car,V(10.36,1.28,k*.91));
            glow(s,p,1.31,0xffe5c1,.76*light);
            glow(s,p,3.84,0xbfdcff,.081*light);
            s.mote(p,.086,V(.97,.86,.63)*light,.26,7,Z*5.2);
            s.lamp(p+X*lane*2.45f,0xffeac6,1.7*light,.51,9);
            v3 line=X*lane;
            for(int l=0;l<16;l++){
                float d=.42f+l*.38f;
                s.mote(p+line*d-Y*(.12f*d),.165f+d*.126f,V(1,.88,.79)*light,.039f*(1.f-l/17.f),0);
            }
        }
        if(lod&&j<4)s.lamp(point(car,V(0,2.46,1.81)),0xaee8e8,9*light,1.4,10);
    }
}
void citySet(Show&s,float x,float time,bool trains=true,int detail=1){
    s.b.add(cityBanks(detail));bankLights(s,time);
    s.b.add(crossing(detail));traffic(s,time);
    if(detail&&fabsf(s.eye.z)<110)railLight(s,s.eye.x);
    if(trains){metro(s,x,1,detail);metro(s,-x-78,-1,0);}
    for(int k:{-1,1}){
        for(int j:{-1,1}){
            glow(s,V(k*151,160,j*3.25),3.28,0xff2312,1.32);
            s.lamp(V(k*151,6,j*17),0xff6329,204,1,36);
        }
        glow(s,V(k*151,125.4,0),22,0xff5211,.11);
    }
}
}
