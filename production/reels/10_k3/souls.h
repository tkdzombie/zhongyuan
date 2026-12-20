#pragma once
#include "filament.h"
#include "director.h"
#include "nether.h"
namespace folk {
using namespace du;
enum Role { Traveller, Penitent, Widow, Ferryman, Clerk, Mourner, Drifter, Grandmother, Visitor, Courier };
const Surface straw=Surface(0x8e7348,.67,.05,.073).map(Oak,.589,.81,4,2);
const Surface skull=Surface(0xc8b9a3,.476,.072,.168).map(Plaster,.271,.51).shape(Plume);
const Surface cowl=Surface(0x282331,.713,.034,.016).map(Damask,.64,.748,2,2).shape(Robe);
const Surface seam=Surface(0xffc687,.371,.577,.147).map(Filigree,.93,.975,1,.137).shape(Carving);
const Surface cord=Surface(0x8c3124,.651,.08,.124).map(Damask,.46,.643,1,4);
const Surface spiritBlue=Surface(0x72eafe,.412,.19,.84);
const Surface skin=Surface(0xd7996e,.477,.039,.043).map(Plaster,.118,.183,1.57,1.67).shape(Rice);
const Surface wetHair=Surface(0x251d1a,.412,.112,.057).map(Ashwood,.642,.972,5,1);
const Surface silver=Surface(0xc8c1b1,.391,.27,.092).map(Ashwood,.542,1.036,6,1);
const Surface silk=Surface(0xe7d9b6,.483,.082,.087).map(Damask,.456,.847,2,1).shape(Robe);
const Surface boot=Surface(0x211d21,.386,.16,.049).map(Plank,.47,.846);
inline Surface cloth(int look,int tone=0){
    unsigned c=0x373742;
    switch(look){
        case Traveller:c=tone%2?0x67756a:0x3f4346;break;
        case Widow:c=tone%2?0x701d21:0x583038;break;
        case Clerk:c=0x941f14;break;
        case Ferryman:c=0x3d3734;break;
        case Penitent:c=tone%2?0xb4ab92:0xc0c4b5;break;
        case Mourner:c=0x807a68;break;
        case Drifter:c=0x252632;break;
        case Grandmother:c=0x4d6071;break;
        case Visitor:c=tone%2?0x9a3b23:0x756657;break;
        case Courier:c=tone%2?0x4f667a:0x323c55;break;
    }
    auto a=Surface(c,.539,.042,look==Penitent?.153:.061).map(Damask,.571,.786,2,1.2).shape(Robe);
    if(look==Ferryman)a=a.map(Ashwood,.46,.84,3,2);
    if(look==Clerk)a=woven;
    if(look==Grandmother)a=Surface(0xfffff4,.647,.016,.074).map(Indigo,1,.33,1.39,1.21).shape(Robe);
    if(look==Visitor||look==Courier)a=a.map(Plaster,.242,.68,3,2);
    return a;
}
inline Surface trimFor(int look){return look==Clerk||look==Widow?seam:look==Grandmother?silk:look==Penitent?cord:cowl;}
inline bool living(int look){return look==Visitor||look==Courier;}
inline bool elderly(int look){return look==Grandmother;}
const Batch& strawHat(int lod){
    return cached("bamboohat"+str(lod),[&](Batch&b){
        auto top=lathe("bambooTop"+str(lod),{U(.298,-.012),U(.291,.008),U(.263,.027),U(.177,.086),U(.091,.136),U(.036,.167),U(0,.171)},lod?64:12,false,lod>=2?3:1);
        b.put(top,ident(),straw);
        b.put(ringGeo(.019,lod?58:15,5),T(0,-.008,0)*S(.296),wood);
        if(lod){
            auto lines=assets.make("hat lines"+str(lod),[&](Mesh&m){
                for(int i=0;i<(lod>=2?48:22);i++){
                    float a=TAU*i/(lod>=2?48:22);
                    tube(m,10,5,[&](float q){
                        float x=mix(.295f,.036f,q);
                        return circle(a-.04*sin(q*3.41),.0032+.17*q,x);
                    },.0021);
                }
            });
            b.put(lines,ident(),oxide);
            int n=lod>1?25:5;
            for(int i=1;i<=n;i++){
                float u=i/float(n+1);
                b.hoop(V(0,.006+.164*u,0),.296-.26*u,.008,i%4?wood:brass,44,4);
            }
            for(int k:{-1,1}){
                b.rod(V(.103*k,.069,.017),V(.073*k,-.139,.039),.0032,umber,pin);
                b.rod(V(.073*k,-.139,.039),V(0,-.182,.079),.0032,umber,pin);
            }
        }
    });
}
const Batch& face(int look,int lod,int variant=0){
    return cached("mask0"+str(look)+":"+str(lod)+str(variant%3),[&](Batch&b){
        bool human=living(look),old=elderly(look);
        bool pin=old||look==Widow||look==Mourner||look==Visitor;
        bool masked=look==Penitent||look==Clerk||look==Drifter;
        Surface hair=old?silver.scale(.56).shape(Silverstrand):wetHair;
        Surface ink=masked?Surface(0x221713,.401,.032,.007):wetHair;
        auto col=old?skin.hue(V(.839,.831,.739)):human?skin:masked?skull:Surface(0x66505a,.49,.12,.093).map(Damask,.22,.32);
        auto sph0=lod>1?ball:pearl;
        if(lod==0){
            b.put(pearl,T(0,.006,0)*S(.087,.116,.1),col);
            b.put(pearl,T(0,.048,-.029)*S(.093,.103,.107),hair);
        }else{
            string style=old?"old":human?"young":"plain";
            if(!masked&&!human&&!old)col=Surface(0x684c43,.514,.07,.019);
            col=col.map(Plain).shape(Complexion,Q(masked,old,0,0));
            b.put(sculpt("human-"+style+str(look==Clerk&&lod==2?2:lod-1)),ident(),col);
            for(int k:{-1,1}){
                Mat e=T(k*.03078,.000221,.06357);
                auto c0=look==Clerk?Q(1.4,.147,.011,0):Q(.037,.551,.718,0);
                b.put(lod>=2?ball:pearl,e*S(.01383),Surface(0xc8b39d,.22,.016).shape(RealEye,masked?c0:Q(0,0,0,0)));
            }
            if(old&&lod>1)hair::silverThread(b);
            if(lod>1&&look!=Clerk)b.put(sculpt("hair-"+style),ident(),hair);
            b.put(lod>=2?sph:ball,T(0,.041,-.022)*S(.085,.092,.097),hair);
            b.put(lod>=2?sph:ball,T(0,.009,-.061)*S(.076,.109,.061),hair);
            if(masked){
                b.put(sph0,T(0,.041,.0926)*S(.0058,.0077,.0021),cord);

            }
            if(old||human||look==Widow){
                for(int j:{-1,1}){
                    b.put(sph0,T(j*.076,.022,-.013)*Rx(-.461)*S(.018,.061,.056),hair);
                    if(old||look==Widow){
                        auto m=T(.072*j,-.047,.016)*Rz(.034*j);
                        b.put(pearl,m*S(.0046),gold);
                        b.put(ringGeo(.104,24,6),m*T(0,-.012,0)*Rx(PI*.5)*S(.011),gold);
                        b.put(sph0,m*T(0,-.027,0)*S(.0036,.0073,.0039),jade);
                    }
                }
            }
        }
        if(pin){
            Mat bun=T(0,old?.006:.081,old?-.105:-.093)*Rx(.32);
            b.put(lod?ball:pearl,bun*S(.065,.066,.062),hair);
            if(lod){
                int count=lod>1?33:8;
                auto locks=assets.make("pin-layers"+str(lod),[&](Mesh&h){
                    for(int j=0;j<count;j++){
                        float idx=j/float(count);
                        tube(h,lod>1?19:9,5,[&](float u){
                            float a=u*TAU*1.29+idx*2.713;
                            float q=.064+.003*sinf(9*a+idx*21);
                            return point(Ry(idx*PI)*Rx(-.667),circle(a,0,q));
                        },.0034);
                    }
                });
                b.put(locks,bun,hair.scale(1.14));
                if(!old||lod<2){b.rod(V(-.092,.061,-.109),V(.124,.017,-.143),.0031,brass);
                b.orb(V(.123,.017,-.143),.0089,jade);
                b.orb(V(-.089,.061,-.108),.0069,gold,pearl);}
            }
        }else if(look==Ferryman||look==Traveller){
            b.add(strawHat(lod),T(0,.051,.017)*Rx(.127));
            if(look==Ferryman&&lod>0){
                for(int k=0;k<(lod==2?3:1);k++){
                    auto beard=assets.make("boatman beard"+str(lod)+str(k),[&](Mesh&m){
                        Random r(72+k*600);
                        for(int i=0;i<(lod==2?213:46);i++){
                            float a=r.range(-1,1),w=r.range(.733,1.26),l=r.range(.111,.291);
                            float x=.059*a,y=-.078+.047*sq(a);
                            if(i%5==0){x*=.639;y=-.0554+.0073*abs(a);l*=.489;}
                            float z=.091-.081*sq(a)+r.range(-.011,.007);
                            if(i%5==0)z=.095-.019*sq(a)+.003*cosf(i);
                            float side=r.range(-.03,.03);
                            sweep(m,9,4,[&](float v){
                                return V(x*(1-v*.377)+side*v+.006*sinf(v*7.9+w*4.73)*v,y-v*l,z+v*.033+.012*sinf(v*4.9)*w);
                            },[&](float v){return (.00176f-.00152f*v)*w;});
                        }
                    });
                    b.put(beard,ident(),(k<2?wetHair:silver.scale(.181)).move(11,3+.11*k));
                }
            }

        }else if(look==Clerk){
            b.put(post,T(0,.116,0)*S(.126,.158,.111),black);
            b.put(lod==2?roundPost:post,T(0,.063,0)*S(.132,.036,.116),seam);
            b.put(post,T(0,.198,0)*S(.132,.021,.116),oxide);
            b.orb(V(0,.216,0),.038,cord,pearl);
            if(lod==2){
                // Black gauze behind an ivory mask, ear flaps, damask banding and tablet fittings.
                auto hood=assets.make("court hood",[](Mesh&m){
                    m.sheet(113,41,[&](float u,float v){
                        float h=v*.197-.138;
                        float f=ss(h,-.124,-.016);
                        float a=.697+.63*(1-f)+(u-.5)*(TAU-2*(.697+.63*(1-f)))+PI-(.697+.63*(1-f));
                        float r=.087+.013f*ss(h,-.093,-.152);
                        return V((r+.004)*sin(a),h,(r+.022)*cos(a)-.018);
                    },2,.63);
                });
                b.put(hood,ident(),cowl);
                for(int k:{-1,1}){
                    Mat side=S(k,1,1);
                    auto panel=assets.make("cheek lappet",[](Mesh&m){
                        m.sheet(14,43,[](float u,float v){
                            float t=1-v;
                            float a=1.219+u*.761-.041*cos(t*4.91);
                            return V((.09+.013*t)*sin(a),.069-.213*t+.033*sq(2*u-1)*t,(.103+.008*t)*cos(a)+.012);
                        });
                    });
                    b.put(panel,side,seam.texUV(Q(.486,1.31,.22,0)).emit(.226));
                    auto guard=side*T(.092,.001,.041)*Ry(1.137)*Rx(-.144);
                    b.put(ball,guard*S(.034,.038,.016),patina);
                    b.put(ringGeo(.083,47,9),guard*T(0,0,.013)*Rx(1.571)*S(.029),gilt);
                    b.put(ball,guard*T(0,0,.014)*S(.021,.023,.012),jade);
                    b.put(ringGeo(.086,36,8),guard*T(0,-.046,.021)*Rx(1.571)*S(.019),brass);
                    b.put(pearl,guard*T(0,-.063,.021)*S(.005,.01,.005),cutgold);
                    for(int i=0;i<11;i++){
                        float y=-.069-.007*i;
                        b.orb(point(guard,V(0,y,.023)),.00381,i%3?oxide:jade,pearl);
                    }
                    auto tail=assets.make("court tassel",[](Mesh&m){
                        Random r(731);
                        for(int i=0;i<49;i++){
                            float a=r.f()*TAU,w=r.range(.457,1.12),l=r.range(.083,.125);
                            tube(m,8,4,[&](float u){
                                return circle(a+.16*sin(u*4.71),-l*u,(.004+.009*u)*w)+X*(.012f*sq(u));
                            },.0011);
                        }
                    });
                    b.put(tail,guard*T(0,-.143,.023),cord);
                    b.put(plane,side*T(.112,.139,.001)*Ry(.781)*S(.047,.124,1),scroll(.41,.831));
                }
                auto collar=lathe("collar.brocade",{U(.119,-.194),U(.12,-.167),U(.109,-.142),U(.093,-.119),U(.084,-.087),U(.079,-.101)},59,true,3);
                b.put(collar,T(0,0,-.014),cowl);
                b.put(roundPost,T(0,-.137,-.014)*S(.112,.03,.109),scroll(3.1,.231,.237));
                b.put(roundPost,T(0,-.154,-.014)*S(.116,.009,.113),oxide);
                b.put(roundPost,T(0,.044,0)*S(.134,.013,.117),cord);
                for(int i=-18;i<=18;i++){
                    float a=i*.103;
                    Mat step=Ry(a);
                    b.orb(V(.131*sin(a),.039,.115*cos(a)),.0042,i%3==0?jade:smokeGold,pearl);
                }
                b.put(ball,T(0,.066,.117)*S(.023,.028,.014),oxide);
                b.put(ball,T(0,.066,.128)*S(.011,.015,.008),cord);
            }

            for(int k:{-1,1})b.box(T(k*.171,.13,-.058)*Rz(k*.286),O,V(.181,.035,.061),ink);
        }else if(look==Drifter||look==Penitent){
            b.put(lod>1?ball:pearl,T(0,.078,-.023)*S(.096,.084,.093),hair);
            Mat top=T(0,.126,-.023);
            b.put(post,top*S(.051,.079,.054),cowl);
            b.put(post,top*T(0,.036,0)*S(.061,.019,.057),patina);
            // The paper slip is attached above the eyebrows.
            if(look==Penitent){
                b.put(streamer(lod),T(0,.07,.108)*Rx(-.076)*S(.067,.142,.046),Surface(0xe5c792,.521,.031,.131).map(Ward,.862,.847).shape(Charm,Q(.717,2.139,.037,0)).move(7,variant*1.46));
            }
        }
    });
}
const Batch& mantle(int role,int lod,int variant){
    return cached("mantle"+str(role)+"_"+str(lod)+"_"+str(variant%4),[&](Batch&b){
        bool archaic=!living(role);bool ell=role==Grandmother;
        auto shirt=cloth(role,variant);
        auto hem=trimFor(role);
        auto tunic=assets.make("blouse"+str(lod)+(living(role)?"modern":""),[&](Mesh& m){
            vector<v3> measures={V(.191,.134,.799),V(.188,.135,.937),V(.155,.114,1.036),V(.167,.119,1.117),V(.194,.137,1.243),V(.216,.133,1.339),V(.233,.116,1.382),V(.194,.094,1.414),V(.078,.072,1.472),V(.061,.063,1.531)};
            m.sheet(lod>=2?97:lod?36:9,lod>=2?54:lod?18:9,[&](float u,float v){
                float a=u*TAU;v3 p=spline(measures,v);
                if(living(role)){
                    float roll=ss(p.z,1.38,1.51);
                    p.z-=.097*roll;
                    p.x*=1-.427*roll;
                    p.y*=1-.371*roll;
                }
                float folds=.0093*sin(13*a+v*5)+.0047*sin(18*a-v*12)+.003*sin(27*a+sin(v*9)*2);
                float z=.012f*sinf(PI*v*2);
                return V((p.x+folds)*sin(a),p.z+.007*cos(8*a+.91)*sq(1-v),(p.y+folds)*cos(a)+z);
            },1.59,1.18);
        });
        b.put(tunic,ident(),shirt);
        if(lod>=1){
            // Overlapping lapels.
            for(int i:{-1,1}){
                auto g=assets.make("lapel "+str(i)+str(lod),[&](Mesh&m){
                    vector<v3> p={V(-.061*i,1.503,-.041),V(-.091*i,1.449,.064),V(-.04*i,1.377,.118),V(.016*i,1.309,.138),
                      V(.071*i,1.224,.119),V(.123*i,1.133,.079),V(.163*i,1.041,.018)};
                    m.sheet(lod>=2?6:1,lod>=2?32:10,[&](float u,float v){
                        v3 a=spline(p,v);
                        return a+V(.054*(u-.5)*i,.022*(u-.5),.011*sin(u*PI)+.014*(i>0)-.016f*u*ss(v,.46,.93));
                    },.125,1.314);
                });
                b.put(g,ident(),archaic?hem:cowl);
                if(ell&&i==1){
                    auto g=lathe("woven stand collar",{U(.101,1.409),U(.091,1.454),U(.081,1.463),U(.076,1.486),U(.079,1.497),U(.073,1.499)},56,true,3);
                    b.put(g,T(0,0,-.008),shirt.texUV(Q(.61,.113,.126,.317)));
                    b.put(ringGeo(.024,57,8),T(0,1.497,-.008)*S(.0771),silk);
                }
                if(ell||living(role)){
                    for(int j=0;j<6;j++){
                        b.rod(V(.077,1.269-j*.059,.129),V(.127,1.269-j*.059,.1),.0037,silk,pin);
                        b.orb(V(.093,1.269-j*.059,.123),.008,jade,pearl);
                    }
                }
            }
        }
        if(archaic&&!ell){
            b.put(lod?roundPost:pin,T(0,1.017,.002)*S(.181,.111,.131),role==Widow?cord:cowl);
            if(lod){
                for(int j:{-1,1})b.put(post,T(0,1.02+.052*j,.004)*S(.19,.009,.135),hem);
                b.put(lod>1?ball:pearl,T(-.062,1.038,.133)*S(.049,.040,.019),role==Clerk?gilt:jade);
                b.put(torus,T(-.062,.991,.134)*Rx(PI*.5)*S(.021),brass);
            }
        }
        if(role==Ferryman){
            // Coarse rain cape in overlaid bundles of rushes.
            auto raincoat=assets.make("rush"+str(lod),[&](Mesh&m){
                Random r(151);
                int n=lod>=2?473:lod?124:32;
                for(int i=0;i<n;i++){
                    float a=TAU*r.f(),h=r.range(.371,.69)*(.614+.327*(1.-cosf(a)));
                    float z=r.range(.28,.37);
                    m.sheet(1,lod>=2?10:3,[&](float u,float v){
                        float t=1-v;
                        float w=(u-.5f)*(lod>=2?.063:.183);
                        float k=.08+(z-.08)*sqrt(t)+.031*sin(3.7*a+2.3*t);
                        return V(k*sin(a+w),1.467-h*t,.83*k*cos(a+w)-.062f);
                    },1,2);
                }
            });
            b.put(raincoat,ident(),straw.move(11,9).shape(Robe));
            if(lod==2){
                for(int j=0;j<4;j++){
                    auto reeds=assets.make("oarsman reeds"+str(j),[&](Mesh&m){
                        Random r(711+j*133);
                        for(int i=0;i<161;i++){
                            float a=TAU*r.f(),len=r.range(.251,.736);
                            float z=r.range(.28,.39);
                            float f=r.range(.46,1);
                            float offset=r.range(.764,1.147),side=r.range(-.11,.14),width=r.range(.0013,.0027);
                            sweep(m,10,4,[&](float q){
                                float d=.089+(z-.089)*powf(q,.441f)+.029*sin(4*a+q*4.3);
                                float h=len*(.491+.28*(1.-cosf(a)));
                                return V(d*sinf(a)*offset+.013*cos(5.7*q+side*12),1.481-q*h-.021*sin(7.31*q+side),.88*d*cos(a)-.043+q*q*side);
                            },[&](float t){return width*(1.-.764*t*t);});
                        }
                    });
                    b.put(reeds,ident(),straw.scale(.74f+j*.224f).move(11,8.77f+.078f*j).shape(Robe));
                }
                for(int j=0;j<3;j++){
                    auto bib=assets.make("shoulder straw"+str(j),[&](Mesh&m){
                        Random r(197+j*576);
                        for(int i=0;i<229;i++){
                            float a=r.f()*TAU,h=r.range(.816,1.173);
                            float d=r.range(.303,.39)+.043*fabsf(sin(a));
                            float bend=r.range(-.044,.072);
                            m.sheet(1,8,[&](float u,float v){
                                float t=1-v;
                                float w=(u-.5f)*.043f+.063f*sinf(1.1*t+a*4.7);
                                float k=.074+(d-.074)*powf(t,.687);
                                float y=.271*h*(.417+.877*t)+.047*j;
                                return V(k*sin(a+w),1.495-t*y,.719*k*cos(a+w)+t*bend+.031*sinf(3.147*t)-.036);
                            },.31,.87);
                        }
                    });
                    b.put(bib,ident(),straw.scale(.596+.316*j).move(11,9.91+.083*j).shape(Robe));
                }
                for(int j=0;j<4;j++)b.hoop(V(0,1.478-.0081*j,0),.098+j*.012,.074,cord,43,6);
            }

        }
        if(role==Widow||role==Drifter||role==Penitent){
            auto hair=assets.make("long black hair"+str(lod),[&](Mesh&m){
                m.sheet(lod>=2?42:lod?20:6,lod>=2?24:lod?11:5,[&](float u,float v){
                    float q=u*2-1;
                    return V(q*(.141-.046*sq(v))+.034*sinf(5*v+q)*(1-v),1.604-(1-v)*(.826+.063*sin(u*8))+.042*sq(q),-.091-.046*sq(sin(PI*v))-.041*(1-v)+.018*sq(q)+.007*sin(u*54-v*7));
                });
            });
            b.put(hair,T(0,0,-.022),wetHair.move(11,variant));
        }
    });
}
}

namespace folk {
const Surface mulberry=Surface(0xeb3416,.434,.12,.308).map(Paper,.403,1.384,2,1).shape(Rice);
const Surface paperWhite=Surface(0xefdfb8,.481,.11,.187).map(Paper,.492,1.029,2,1).shape(Rice);
const Batch& canopy(int color,int lod,bool modern=false){
    return cached("paper.parasol"+str(lod)+"."+str(color)+str(modern),[&](Batch&b){
        auto key=str(lod)+"."+str(modern);
        int n=modern?10:lod==2?38:lod?30:12;
        auto coords=[&](float a,float t){
            float pulp=1.-cosf(float(n)*a);
            float r=t*(.724f-.00632f*pulp);
            float fall=modern?.451:.257;
            float h=-fall*t*(.167f+.833f*powf(t,.532f))-.009f*t*pulp;
            return circle(a,h,r);
        };
        auto dome=assets.make("umbrellas."+key,[&](Mesh&m){
            m.sheet(n*(lod>=2?8:lod?4:1),lod>=2?21:lod?8:2,[&](float u,float v){return coords(u*TAU,1-v*.995);},3.7,1);
        });
        Surface cloth0=color==0?mulberry:color==1?paperWhite:color==2?cowl:color==3?silk.scale(.32):cowl.hue(V(.533,1.421,2.58));
        if(modern)cloth0=cloth0.emit(.044).map(Damask,.178,.372,5,1.5);
        b.put(dome,ident(),cloth0);
        auto stem=modern?iron:wood;
        b.rod(-Y*1.07f,Y*.054f,.0113,stem,lod?post:pin);
        if(!lod)return;
        b.put(post,T(0,.013,0)*S(.034,.082,.034),modern?black:oxide);
        b.put(post,T(0,-.428,0)*S(.034,.092,.034),stem);
        b.put(post,T(0,-.983,0)*S(.019,.171,.019),stem);
        auto frame0=assets.make("parasol skeleton"+key,[&](Mesh&m){
            for(int i=0;i<n;i++){
                float a=TAU*i/n;
                tube(m,lod==2?12:5,lod==2?6:3,[&](float t){return coords(a,t*1.021)-Y*.007f;},.00419);
                tube(m,1,4,[&](float t){return mix(V(0,-.422,0),coords(a,.562)-Y*.009f,t);},.00357);
            }
        });
        b.put(frame0,ident(),modern?iron:straw);
        if(!modern){
            for(int q=0;q<(lod==2?3:1);q++){
                auto s=assets.make("edge circle"+key+str(q),[&](Mesh&m){
                    float r=1.f-q*.061f;
                    tube(m,n*5,lod==2?6:3,[&](float v){return coords(v*TAU,r)+Y*.0026f;},.004);
                });
                b.put(s,ident(),q==1?seam:cord);
            }
            if(lod==2){
                auto motifs=assets.make("canopy decoration"+key,[&](Mesh&m){
                    m.sheet(n*6,7,[&](float u,float v){return coords(TAU*u,.873-v*.103)+Y*.0021f;},6.0,1.0);
                });
                b.put(motifs,ident(),inlay.hue(V(1.13,.688,.37)).emit(.209));
                for(int i=0;i<n;i++){
                    v3 p=coords(TAU*i/n,.997);
                    b.rod(p,coords(TAU*i/n,1.028),.0065,cord,pin);
                }
                b.hoop(Y*-.378f,.032,.147,gilt,23,6);
            }
        }
    });
}
Geo skirt(int lod,int band){
    return assets.make("traveller skirt"+str(lod)+"b"+str(band),[&](Mesh&m){
        int q=lod>=2?116:lod?43:9;
        m.sheet(q,band?3:lod>=2?35:lod?14:4,[&](float u,float v){
            float d=band==1?.071+.045*v:band==2?.154+.008*v:v;
            float a=TAU*u;
            float flounce=.022*sinf(12*a+2*d)+.014*sinf(17*a-3*d)+.007*cosf(26*a+d*4);
            float r=(band?.0036:0)+(.221f+flounce)*(.867f+.655f*sq(1-d));
            return V(r*sinf(a),.091+d*.829+.022*cosf(9*a+.784)*(1-d),(.869+.187*(1-d))*r*cosf(a)-.017*sq(1-d));
        },band?3:1.7,band?.16:1.3);
    });
}
Geo sleeve(int lod,int cut){
    return assets.make("outerSleeve"+str(lod)+":"+str(cut),[&](Mesh&m){
        int n=lod>=2?38:lod?18:6;
        m.sheet(n,lod>=2?18:lod?11:3,[&](float u,float v){
            float a=TAU*u;
            float f=.038*cosf(9*a-2.7*v)+.067*sinf(11*a+v*5)+.049*sinf(11*v+.3);
            float r=(1+f)*(.929+.16*sinf(PI*v)+.036*v+(cut==1?.417*v:0));
            float hem=cut==1?.337*v:0;
            return V(sinf(a)*r,v-.5,cosf(a)*r-hem);
        },1.21,.617);
    });
}
const Batch& clench(int lod,int style){
    return cached("hand0"+str(lod)+"s"+str(style),[&](Batch&b){
        Surface meat=style==1?skin:style==2?skull:Surface(0x66515a,.51,.083,.072);
        auto n=lod>=2?ball:pearl;
        b.put(n,T(0,0,-.014)*S(.035,.051,.034),meat);
        if(lod==0)return;
        for(int i=0;i<4;i++){
            float y=.035f-.023*i,z=.016-.007*abs(i-1);
            b.put(n,T(.017,y,z)*Ry(.751)*S(.027,.0114,.014),meat);
            b.put(n,T(-.007,y,z+.012)*Ry(-.34)*S(.023,.0106,.011),meat);
        }
        b.put(n,T(-.029,.013,.008)*Rx(.309)*S(.011,.029,.015),meat);
        if(lod>1)b.put(pearl,T(-.04,-.005,.012)*S(.002,.009,.006),meat.hue(V(1.1,1.493,1.63)));
    });
}
struct Actor {
    int role,level=1,variant=1;
    float step=0,walk=0,yaw=0,nod=0,tilt=0,lean=0;
    int umbrella=-1,light=-1;
    bool casts=true;
    float swing=0,stroke=0;
    v3 reach[2]={O,O};
    Mat palm[2]={ident(),ident()};
    bool fingers[2]={false,false};
};
inline v3 sprung(v3 a,v3 b,v3 hint,float bone){
    v3 d=b-a,n=norm(d);
    float h=sqrtf(max(.00007f,sq(bone)-dot(d,d)*.25f));
    return (a+b)*.5f+h*norm(hint-n*dot(hint,n));
}
inline void joint(Batch&b,Mat m,v3 a,v3 d,float r,Surface cloth0,int lod,int cut=0){
    v3 y=norm(d-a),z=norm(Y-dot(Y,y)*y);
    if(fabsf(y.y)>.99f)z=norm(Z-dot(Z,y)*y);
    v3 x=norm(cross(y,z));
    Mat base=m*basis(x,y,cross(x,y),(a+d)*.5f);
    b.put(sleeve(lod,cut),base*S(r,len(d-a)+.063f,r),cloth0);
}
inline void walk(Show&s,Mat root,Actor fig){
    auto& b=s.b;int role=fig.role,lod=fig.level,variant=fig.variant;
    bool modern=living(role),old=role==Grandmother;
    bool antique=!modern&&!old;
    float phase=fig.step*TAU;
    float sc=len(dir(root,Y));
    float gait=fig.walk,breath=.0066*sinf(1.87f*s.t+variant*1.981f);
    float sway=.031f*gait*sinf(phase-.96f);
    float bob=-gait*(.021+.0265*cos(phase*2))+.4*breath;
    float lean=fig.lean+.019*gait+.017*breath;
    v3 hip=V(sway,bob,0);
    Mat pelvis=T(hip)*T(0,.96,0);
    Mat trunk=pelvis*Rx(lean)*Rz(-sway*.823f)*Ry(-.143f*cosf(phase-.217f)*gait)*T(0,-.96+breath,0);
    auto surface=cloth(role,variant),edging=trimFor(role);
    auto arm=role==Ferryman?cloth(Mourner).hue(V(.73,.67,.62)):surface;
    auto shade=modern||old?skin:role==Penitent||role==Clerk?skull:cowl;
    for(int j:{-1,1}){
        if(!lod&&antique)continue;
        float t=frac(fig.step+(j>0?0:.5));
        float air=sat((t-.54f)/.46f),stride=t<=.54f?.27f-t:-.27f+ease(air)*.54f;
        stride=stride*gait*1.24f;
        float foot=gait*(.161f*ss(t,.348,.58)*ss(t,.77,.571)-.079f*ss(t,.71,.912)*ss(t,1.06,.91));
        v3 ankle=V(j*.103,.09+gait*.111*sq(sin(air*PI)),stride);
        v3 upper=V(j*.103,.889,0)+hip;
        v3 kn=sprung(upper,ankle,Z,.433);
        if(!antique){
            Surface pant=modern?cowl:boot;
            joint(b,root,upper,kn,.088,pant,lod);
            joint(b,root,kn,ankle,.073,pant,lod);
            b.put(lod?ball:pearl,root*T(kn)*S(.082,.097,.082),pant);
        }else b.rod(point(root,ankle),point(root,mix(ankle,kn,.197f)),.051f*sc,boot,pin);
        Mat shoe=root*T(ankle)*Ry(j*.057)*Rx(foot);
        b.put(lod==2?ball:pearl,shoe*T(0,-.035,.039)*S(.061,.057,.132),boot);
        if(lod){
            b.put(lod==2?post:pin,shoe*T(0,-.079,.041)*S(.061,.019,.139),modern?granite:oxide);
            b.put(lod==2?post:pin,shoe*T(0,.017,0)*S(.067,.129,.081),boot);
        }
    }
    if(antique){
        for(int i=0;i<(lod==2?3:lod?2:1);i++){
            auto draw=(i?edging:surface).move(10,phase);
            draw.data.w=gait;
            b.put(skirt(lod,i),root*T(hip),draw);
        }
    }
    b.add(mantle(role,lod,variant),root*trunk);
    b.put(lod?post:pin,root*trunk*T(0,1.492,.005)*S(.067,.158,.066),role==Clerk?cowl:shade);
    float yaw=fig.yaw+.03f*gait*sinf(phase)+.021*cosf(s.t*1.263+variant);
    Mat skull=trunk*T(0,1.525,0)*Ry(yaw)*Rx(fig.nod+.0224*sinf(1.416*s.t+.76*variant))*Rz(fig.tilt)*T(0,.079,.017);
    b.add(face(role,lod,variant),root*skull);
    float hstep=fig.stroke;
    v3 grip=V(.181+sin(hstep)*.024,1.191+.042*sin(hstep),.413+.093*cos(hstep));
    v3 pole=norm(V(-.69,.65+.079*sin(hstep),.313+.543*sin(hstep)));
    if(role==Ferryman){
        v3 start=grip+pole*.773f,end=grip-pole*2.956f;
        b.rod(point(root,start),point(root,end),.022*sc,timber,lod==2?roundPost:post);
        if(lod){
            for(int i=0;i<11;i++){
                v3 n=grip+pole*(.735f-.286f*i);
                b.rod(point(root,n),point(root,n-pole*.014f),.025*sc,i<1?brass:oxide,post);
            }
            v3 edge=grip-pole*2.117f;
            b.put(pearl,root*T((end+edge)*.5f)*faceY(pole)*S(.102,.54,.031),wood);
        }
    }
    for(int j:{-1,1}){
        v3 shoulder=point(trunk,V(j*.195,1.353,0));
        v3 hand=V(.268*j,.761+bob,.091-.161*gait*j*cos(phase-.344));
        bool shade0=j==1&&fig.umbrella>=0, carries=j==-1&&fig.light>=0;
        if(shade0){
            hand=V(.178,1.164,.237)+hip;
            Mat apex=T(hand)*Rz(-.113+.036*cos(s.t+variant))*Rx(-.113+.038*sin(s.t*1.4+variant))*Ry(.11*sinf(.74*s.t+variant)) * T(0,.997,0);
            b.add(canopy(fig.umbrella,lod,modern),root*apex);
        }
        if(carries)hand=V(-.349,1.021+.08*sinf(phase)*gait,.348)+hip;
        if(role==Ferryman)hand=grip+pole*(j>0?-.206f:.271f);
        if(len(fig.reach[j>0])>.01)hand=fig.reach[j>0];
        v3 elbow=sprung(shoulder,hand,old?V(.331*j,-.681,-.141):V(.741*j,-.323,-.602),old?.311f:.335f);
        v3 d=norm(hand-elbow);
        v3 wrist=hand-d*.043f;
        joint(b,root,shoulder,elbow,.079,arm,lod);
        joint(b,root,elbow,wrist,old?.056:.076,arm,lod,antique);
        if(lod){
            b.put(lod==2?ball:pearl,root*T(shoulder)*S(.089,.091,.089),arm);
            b.put(lod==2?ball:pearl,root*T(elbow)*S(.083,.094,.086),arm);
            float r=antique?.102:old?.069:.082;
            Mat cuff=root*T(wrist-d*.033f-Y*(antique?.024f:0.f))*faceY(d);
            if(old){
                auto strip=Surface(0x245266,.471,.076).map(Damask,.378,.551,1,.31);
                b.put(cylinder,cuff*T(0,.024,0)*S(r,.096,r),strip);
                for(float y:{-.017f,.051f,.061f})b.put(ringGeo(.024,42,6),cuff*T(0,y,0)*S(r*1.04),silk);
            }else b.put(post,cuff*S(r,.073,r),edging);
            if(lod==2&&role==Ferryman){
                b.put(roundPost,cuff*S(r*1.067,.057,r*1.067),patina);
                for(int i:{-1,1})b.put(ringGeo(.039,28,6),cuff*T(0,.03*i,0)*S(r*1.086),cord);
            }
            if(!fig.fingers[j>0])b.put(pin,root*T(wrist-d*.018f)*faceY(d)*S(.048,.093,.049),shade);
        }
        if(lod||shade0||carries){
            Mat h=root*T(hand)*(role==Ferryman?faceY(pole):Ry(-j*.981f))*S(j,1,1);
            if(fig.fingers[j>0])b.put(sculpt(lod>=2?"cup2":"cup0"),root*fig.palm[j>0],Surface(0xd38c6b,.472,.017,.029).shape(LivingHand));
            else b.add(clench(lod,(modern||old)?1:role==Clerk||role==Penitent?2:0),h);
        }
        if(carries){
            float theta=.16f*gait*sinf(phase-1.36f)+.082f*cosf(s.t*2.37f+variant)+fig.swing;
            Mat hook=root*T(hand)*Rz(-.147)*Rx(theta);
            float size=fig.light==1?.318f:.374f;
            float l=fig.light==1?.383f:.371f;
            v3 p=point(hook,-Y*l);
            if(lod){
                b.rod(point(hook),p,.004*sc,brass,pin);
                b.put(ringGeo(.069,18,6),hook*T(0,-.072,0)*Rx(PI*.5)*S(.046),brass);
                lampion(s,hook*T(0,-l,0)*S(size),lod,fig.light,1.539,variant,fig.casts);
            }else b.add(lampSet(0,fig.light),hook*T(0,-l,0)*S(size),1.23);
        }
    }
}
}
