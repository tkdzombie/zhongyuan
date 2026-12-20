#pragma once
#include "gate.h"
namespace du {
const Surface scaleIron=Surface(0x727c80,.32,.86,.017).map(BronzeOx,.67,.926);
const Surface sunGold=Surface(0xf3b755,.277,.84,.169).map(BronzeOx,.391,.873);
const Surface malachite=Surface(0x6b9184,.319,.73,.032).map(BronzeOx,.471,1.21);
const Surface chainmail=Surface(0x726c61,.362,.8,.018).map(Rust,.52,.842).shape(BellLight,Q(32,0,0,0));
const Surface cinder=Surface(0x69221b,.43,.378,.032).map(Flake,.732,.713);
const Surface khaki=Surface(0xb3875b,.567,.16,.063).map(Damask,.51,.846);
void setFret(Batch& b,Mat m,float r,float h,int lod=1,Surface panel=patina){
    b.put(lod>1?roundPost:post,m*S(r,h,r),panel);
    b.put(lod>1?roundPost:post,m*S(r*1.011,h*.67,r*1.011),trim(1,.67*h/(TAU*r),.16));
    if(lod>0){
        for(int k:{-1,1})b.put(lod>1?roundPost:post,m*T(0,k*h*.46,0)*S(r*1.025,.141*h,r*1.025),gilt);
    }
}
Geo bladeShape(int variant){
    return assets.make("poleArm"+str(variant),[&](Mesh&m){
        vector<v2> left,right;
        if(variant==0){
            left={U(-.055,0),U(-.166,.137),U(-.123,.28),U(-.116,.391),U(-.087,.51),U(-.038,.641),U(0,.816)};
            right=left;for(auto& p:right)p.x=-p.x;
        }else if(variant==1){
            left={U(-.05,0),U(-.09,.083),U(-.098,.24),U(-.075,.35),U(-.04,.49),U(0,.65),U(.066,.876)};
            right={U(.11,.01),U(.174,.052),U(.266,.163),U(.294,.311),U(.253,.455),U(.196,.62),U(.066,.876)};
        }else{
            left={U(.042,-.243),U(.037,-.189),U(.15,-.046),U(.193,.137),U(.198,.282),U(.179,.484),U(.128,.686)};
            right={U(.075,-.234),U(.202,-.102),U(.303,.016),U(.354,.187),U(.341,.38),U(.288,.516),U(.128,.686)};
        }
        for(int k:{-1,1}){
            m.sheet(6,38,[&](float u,float w){
                v2 p=spline(left,w),q=spline(right,w);v2 a=mix<v2>(p,q,u);
                return V(a.x,a.y,k*.052f*(1-fabsf(u*2-1))*ss(w,1,.67));
            },1,2,k<0);
        }
    });
}
const Batch& spear(int style,int lod){
    return cached("spear"+str(style)+":"+str(lod),[&](Batch&b){
        // Base to mounting socket 4.28. A northern halberd or a pair of crescent blades.
        auto pole=lod>=1?roundPost:post;
        b.put(pole,T(0,2.092,0)*S(.046,4.184,.046),lacquer.texUV(Q(.64,8,0,0)));
        for(float y:{.08f,.744f,1.547f,2.01f,2.526f,3.561f,4.14f})setFret(b,T(0,y,0),.061,.106,lod);
        b.put(pole,T(0,3.844,0)*S(.053,.382,.053),scroll(1,1,.194));
        b.put(pole,T(0,.23,0)*S(.049,.35,.049),scaleIron);
        Mat m=T(0,4.182,0);
        b.put(bladeShape(0),m*S(.671,1.17,1),Surface(0xf8d699,.224,.849,.131).map(Rust,.226,.53));
        b.put(bladeShape(2),m*S(.966,.941,.941),sunGold);
        if(style){
            b.put(bladeShape(2),m*S(-.966,.941,.941),sunGold);
            b.put(pearl,m*T(0,.319,0)*S(.094,.157,.094),patina);
        }
        b.put(pole,m*T(.11, .146,0)*Rz(-1.571)*S(.026,.241,.036),patina);
        b.put(pole,m*T(.108,.273,0)*Rz(-1.571)*S(.026,.237,.036),sunGold);
        if(style)b.put(pole,m*T(-.115,.186,0)*Rz(-1.57)*S(.046,.234,.042),patina);
        b.put(ball,m*T(0,.127,0)*S(.061,.16,.066),oxide);
        b.put(pearl,m*T(0,.133,.039)*S(.04,.063,.039),redglow);
        if(lod){
            // Bound crimson horsehair hanging below the blade.
            auto ruffs=assets.make("spear hair"+str(lod),[&](Mesh &m){
                Random r(913);
                for(int i=0;i<(lod>=2?91:35);i++){
                    float a=r.f()*TAU,w=r.range(.056,.218),h=r.range(.35,.72);
                    sweep(m,lod>=2?13:5,lod>=2?6:3,[&](float u){
                        return circle(a+.13f*sinf(7*u+a),-.079f-h*u,.063+w*sqrtf(u))+
                         V(.261*sq(u)+.131*u,.055*sinf(u*4+a)*u,.079*sin(u*6-a)*u);
                    },[](float u){return .021f*(1-u*.953f);});
                }
            });
            b.put(ruffs,m,Surface(0xcc4225,.415,.169,.077).map(Flake,.47,.73));
        }
    });
}
// Segmental plate skirt and cuisses are repeated across both attendants.
Geo lamella(int lod){
    return assets.make("lamella"+str(lod),[&](Mesh&m){
        m.sheet(lod>=2?9:3,lod>=2?6:2,[](float u,float v){
            float x=2*u-1;
            return V(.515*x*(1-.127f*sq(v)),v-.515+.13f*(1-v)*sq(x),.112*(1-sq(x))+.217*(1-v));
        });
        if(lod>=2){
            m.sheet(10,1,[](float u,float v){
                float x=2*u-1;
                return V(.515*x,-.516+.13*sq(x),.112*(1-sq(x))+.218-.09*v);
            });
        }
    });
}
const Batch& guard(int kind,int lod) {
    return cached("guard01/"+str(kind)+"/"+str(lod),[&](Batch&b){
        auto round=lod>=2?roundPost:post;
        auto orb=lod>=2?ball:pearl;
        auto plate=lamella(lod);
        // Weight carried by plate shoes on a dressed stone base.
        for(int k:{-1,1}){
            Mat boot=T(k*.353,.098,.069)*Ry(k*.184)*S(k,1,1);
            b.put(orb,boot*T(0,.11,.168)*S(.239,.196,.429),graymetal);
            b.put(orb,boot*T(0,.069,.425)*S(.211,.108,.197),oxide);
            b.put(round,boot*T(0,-.019,.132)*S(.263,.186,.484),patina);
            b.put(round,boot*T(0,.528,0)*S(.219,.89,.224),scaleIron);
            setFret(b,boot*T(0,.29,0),.246,.138,lod);
        }
        // Wind-blown heavy brocade tucked under the belt.
        auto coat=assets.make("watcher robe"+str(lod),[&](Mesh&m){
            m.sheet(lod>=2?154:lod?73:32,lod>=2?24:9,[](float u,float t){
                float a=TAU*u;
                float pleat=.05*cosf(a*18+cosf(3*t))+.014*cosf(a*35+1.6*t);
                float r=.827-.404*t+pleat*(1.12f-t);
                float d=cosf(a);
                return V(sinf(a)*r+.126*sq(1-t),.191+1.67*t+(.058*sin(5*a)+.041*sinf(11*a)+.23*powf(sat(d),16))*(1-t),d*r*.787-.157*sq(1-t));
            },3,1.5);
        });
        b.put(coat,ident(),woven.hue(V(.61,.64,.71)));
        if(lod){
            int n=lod>=2?24:16;
            for(int j=0;j<6;j++)for(int i=0;i<n;i++){
                float a=(.5+i)*TAU/n;
                if(cosf(a)>.983f)continue;
                float r=.5+.053*j;
                Mat q=T(.037*j/5,1.648-j*.166,-.091*j/5)*S(1,1,.782)*Ry(a)*T(0,0,r)*Rx(-.237)*S(r*TAU/n,.221,.171);
                b.put(plate,q,j==0||j==5?smokeGold:j%2?scaleIron:malachite);
                if(lod>=2&&j%2)b.put(pin,q*T(0,-.14,.276)*Rx(PI*.5)*S(.07,.071,.07),sunGold);
            }
        }
        auto breast=lathe("torso"+str(lod),{U(.398,1.59),U(.521,1.79),U(.541,1.986),U(.697,2.387),U(.752,2.504),U(.608,2.657),U(.237,2.802)},lod>=2?56:24,true,2);
        b.put(breast,S(1.083,1,.687),chainmail);
        for(float h:{1.65f,1.79f,1.839f,1.907f}){
            setFret(b,T(0,h,.014)*S(1,1,.774),h<1.7?.55:.568,.137,lod,scaleIron);
        }
        b.put(orb,T(0,1.832,.45)*S(.194,.177,.092),sunGold);
        b.put(orb,T(0,1.832,.513)*S(.119,.115,.063),jade);
        for(int j:{-1,1}){
            Mat m=S(j,1,1);
            b.put(orb,m*T(.387,2.357,.316)*Ry(.461)*Rz(.083)*S(.359,.321,.162),scaleIron);
            b.put(round,m*T(.371,2.334,.385)*Ry(.491)*Rx(1.57)*S(.266,.137,.266),patina);
            b.put(ringGeo(.079,lod?32:12,6),m*T(.406,2.344,.442)*Ry(.49)*Rx(1.57)*S(.24),smokeGold);
            if(lod){
                b.put(plane,m*T(.411,2.342,.452)*Ry(.485)*S(.334,.334,1),relief);
                for(int i=0;i<10;i++){
                    float a=i*TAU*.1;
                    b.put(pearl,m*T(.411,2.345,.441)*Ry(.491)*Rz(a)*T(0,.239,.012)*S(.019),gilt);
                }
                for(int i=0;i<7;i++){
                    b.box(m*T(.13+i*.049,1.987+i*.106,.478-i*.011)*Rz(.22),O,V(.192,.129,.058),i==0?jade:scroll(1,.596,.24));
                }
            }
            Mat shoulder=m*T(.752,2.531,0)*Rz(-.47);
            b.put(orb,shoulder*S(.451,.26,.532),malachite);
            b.put(orb,shoulder*T(.016,.052,.386)*S(.341,.218,.226),oxide);
            for(int j=0;j<4;j++){
                float r=.344+j*.019;
                b.put(round,shoulder*T(j*.018,-j*.105-.011,0)*S(r,.173,r*1.286),j%2?malachite:scaleIron);
                b.put(round,shoulder*T(j*.018,-j*.105-.092,0)*S(r+.012,.029,r*1.31),smokeGold);
            }
            if(lod>=1){
                b.put(disk,shoulder*T(.033,.062,.52)*Rx(1.57)*S(.223,.153,.208),oxide);
                b.put(plane,shoulder*T(.039,.066,.649)*S(.287,.285,1),relief);
                b.put(round,shoulder*T(.039,.066,.609)*Rx(1.57)*S(.205,.074,.205),patina);
                b.put(ringGeo(.061,32,7),shoulder*T(.039,.066,.649)*Rx(1.57)*S(.201),cutgold);
                for(int i=0;i<5;i++){
                    float a=PI*i*.184f-.776;
                    b.put(orb,shoulder*Ry(a)*T(.15,.071,.328)*Rz(-.461)*S(.033,.123,.03),gilt);
                }
                for(int i=0;i<3;i++)b.put(bladeShape(0),shoulder*T(.15-i*.133,.143,.023)*Rz(-.80+i*.218)*S(.426,.451,.981),patina);
            }
            // Tucked cloak under the shoulder.
            b.put(orb,m*T(.778,2.087,-.018)*Rz(.16)*S(.313,.611,.34),cinder);
            v3 elbow=V(.891,1.713,.17),palm=j>0?V(.93,2.081,.719):V(.52,1.729,.548);
            float d=len(palm-elbow);
            Mat arm=m*T(elbow)*faceY(palm-elbow);
            b.put(orb,arm*S(.268,.26,.289),scaleIron);
            b.put(round,arm*T(0,d*.466,0)*S(.206,d,.213),malachite);
            for(int i=0;i<4;i++){
                setFret(b,arm*T(0,d*(.201+.203*i),0),.217-i*.009,.077,lod,patina);
            }
            Mat q=m*T(palm);
            b.put(orb,q*S(.194,.193,.168),scaleIron);
            if(lod)for(int k=0;k<4;k++){
                b.put(orb,q*T(-.048,.109-k*.073,.094)*Ry(.331)*Rz(.126)*S(.131,.046,.078),patina);
                b.put(pearl,q*T(-.053,.128-k*.073,.156)*S(.039,.032,.022),smokeGold);
            }
            b.put(orb,q*T(-.106,.048,.015)*Rz(.55)*S(.073,.151,.073),oxide);
        }
        b.add(spear(kind,lod),T(.948,0,.774));
        for(int j=0;j<3;j++){
            Mat q=T(0,2.686+j*.066,.011)*Rx(.129);
            b.put(round,q*S(.476-j*.046,.139,.449-j*.043),j==1?patina:scroll(1,.078));
            if(lod>0)b.put(ringGeo(.061f,42,7),q*T(0,.071,0)*S(.48-j*.046,.439,.45-j*.043),sunGold);
        }
        auto head=sculpt(string(kind?"horse":"bull")+(lod>=2?"":"_lo"));
        Mat hm=T(kind?-.058:0,2.591,-.023)*Rx(.104)*S(kind?1.382:1.37);
        b.put(head,hm,Surface(0xfbd9a3,.434,.67,.084).map(kind?HorsePatina:BullPatina,.668,.836));
        if(!kind){
            b.put(ringGeo(.137f,lod>=1?48:20,lod>=2?15:7),hm*T(.015,.242,.491)*Rx(PI*.5)*S(.111),sunGold);
            b.put(orb,hm*T(.015,.128,.492)*S(.029),gold);
            for(int k:{-1,1}){
                Mat m=hm*S(k,1,1);
                b.put(ringGeo(.089,32,6),m*T(.373,.538,-.101)*Rx(PI*.5)*S(.094),gilt);
                if(lod>0)for(int i=0;i<3;i++){
                    b.put(ringGeo(.217,32,8),m*T(.4545+k*.016-i*i*.0058,.781+i*.039,.111+.038*i-.005*i*i)*Rx(.69-i*.084)*Rz(.126+i*.118)*S(.041-i*.0014,.046,.047-i*.0012),brass);
                }
            }
        }else if(lod){
            for(int k:{-1,1}){
                Mat q=hm*T(.053,0,.057)*S(k,1,1);
                wire(b,"horse.tack",q,{V(.086,.428,.464),V(.132,.529,.439),V(.152,.599,.281),V(.161,.666,.171),V(.118,.764,.101)},.014,cutgold,20,7);
                b.put(ringGeo(.116,32,7),q*T(.099,.449,.437)*Rz(1.571)*S(.071),gilt);
            }
            b.put(ringGeo(.098f,42,8),hm*T(.062,.532,.542)*Rx(.63)*S(.124,.141,.118),gilt);
        }
        if(lod>0){
            for(int j=0;j<33;j++){
                float t=j*PI/32;
                v3 p=V(.657*cos(t),2.617-.578*pow(sinf(t),2.19),.181+.416*sin(t));
                b.put(orb,T(p)*S(j==16?.096:.046),j==16?jade:j%3?smokeGold:cinder);
            }
            // Talisman cords and swallowed fire at the belt.
            chain(b,ident(),V(.44,1.86,.35),V(.91,2.082,.714),.33,.045,0,.17,brass);
            b.put(orb,T(0,2.007,.587)*S(.054,.092,.045),gilt);
            b.put(orb,T(0,2.009,.616)*S(.021,.064,.019),redglow);
        }
    });
}
}
