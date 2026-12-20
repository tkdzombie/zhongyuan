#pragma once
#include "souls.h"
namespace du {
using folk::cord;
using folk::straw;
const Surface ebony=Surface(0x412721,.368,.117,.063).map(Ashwood,.724,.92,1.57,.891);
const Surface elm=Surface(0x784831,.374,.114,.069).map(Oak,.735,1.14,3,1);
const Surface coir=Surface(0xaa8652,.557,.092,.047).map(Teak,.523,1.223,3,4);
// A ferry built from paired planks with upward-bent ends. Local bow faces positive Z.
inline v3 gunwale(int side,float d,float height){
    float a=d*2-1; float t=fabsf(a);
    float flare=.727+.294*height;
    float w=(1.413-.673*powf(t,2.9)-.271*powf(t,6.17))*flare;
    float rise=.637*powf(t,3.89);
    return V(side*w,-.676+1.414*height+rise,7.142*a*(.92+.08*height));
}
inline float deckWidth(float z){
    float a=fabsf(z)/6.976;
    return 1.318-.647*powf(a,2.9)-.253*powf(a,6.17);
}
inline float deckY(float z){return .483+.627*powf(fabsf(z)/7.037,3.89);}
const Batch& barge(int lod){
    return cached("wupeng hull "+str(lod),[&](Batch&b){
        int n=lod==2?113:lod?51:23;
        int nr=lod==2?8:lod?6:2;
        for(int side:{-1,1}){
            Mat flip=S(side,1,1);
            for(int i=0;i<nr;i++){
                auto g=assets.make("hull strip "+str(lod)+"/"+str(i),[&](Mesh&m){
                    auto p=[&](float u,float h){return gunwale(1,u,(i+h)/nr);};
                    m.sheet(n,3,[&](float u,float h){
                        return p(u,h)+X*(.003f+.013f*ss(h,.0,.49)-.011f*ss(h,.7,1));
                    },6,.721);
                    if(lod)m.sheet(n,1,[&](float u,float v){return p(u,1)-X*(.073f*v);},4,.047);
                });
                b.put(g,flip,(i==nr-2?lacquer:i%2?ebony:wood).texUV(Q(1,1,0,i*.313f)));
            }
            for(int i=0;i<(lod?4:1);i++){
                float h=i==0?1:i==1?.837:i==2?.724:.396;
                auto g=assets.make("hull rod "+str(lod)+"."+str(i),[&](Mesh&m){
                    tube(m,n,lod>=2?10:5,[&](float u){return gunwale(1,u,h)+X*.029f;},!i?.067:.0261);
                });
                b.put(g,flip,i?patina:elm);
            }
            // Every hull rib stands clear of the plank surface to catch passing light.
            if(lod){
                for(int j=-13;j<=13;j++){
                    float d=j*.0357f+.5f;
                    v3 a=gunwale(side,d,.27)+X*(side*.025f),c=gunwale(side,d,.723)+X*(side*.026f);
                    b.beam(a,c,.066,.044,timber);
                    if(lod==2)for(int i=0;i<4;i++)b.orb(mix(a,c,.191+.241*i)+X*(side*.029f),.019,oxide,pearl);
                }
                auto rim=assets.make("wet ledge"+str(lod),[&](Mesh&m){
                    m.sheet(n,2,[&](float u,float v){return gunwale(1,u,1)-X*(v*.183f);},5,.106);
                    m.sheet(n,2,[&](float u,float v){return gunwale(1,u,1)-X*.183f-Y*(v*.47f);},6,.291);
                });
                b.put(rim,flip,umber);
                for(int k:{-1,1}){
                    v3 p=gunwale(side,.5+.3357*k,1);
                    b.put(post,T(p)*S(.066,.674,.066),ebony);
                    b.put(post,T(p+Y*.268f)*S(.087,.104,.087),brass);
                    for(int i=0;i<(lod==2?9:3);i++)b.hoop(p+Y*(.046f+.021f*i),.083,.196,coir,14,5);
                }
            }
            // Braided painter hung over the side.
            if(lod==2){
                auto painter=assets.make("mooring ropes",[](Mesh&m){
                    for(int j=0;j<3;j++){
                        tube(m,571,4,[&](float u){
                            float a=u*363+j*TAU/3;
                            float z=10.*u-5.;
                            return V(deckWidth(z)+.217+.079*sin(PI*u),deckY(z)+.427-.646*abs(sin(3*PI*u)),z)+V(.011*cos(a),.011*sin(a),0);
                        },.0116);
                    }
                });
                b.put(painter,flip,coir);
            }
            Mat end=Ry(side>0?0:PI);
            auto g=assets.make("hull end"+str(lod),[&](Mesh&m){
                m.sheet(4,9,[&](float u,float v){return mix(gunwale(-1,1,v),gunwale(1,1,v),u);});
            });
            b.put(g,end,elm);
            b.box(end,V(0,1.347,7.123),V(1.33,.138,.161),patina);
            b.box(end,V(0,1.319,6.994),V(1.298,.091,.17),gilt);
            if(lod){
                Mat nose=end*T(0,.813,6.904)*Rx(.383);
                b.box(nose,V(0,0,.011),V(.807,.679,.022),patina);
                b.put(plane,nose*T(0,0,.026)*S(.78,.658,1),Surface(0xe3c488,.321,.62,.237).map(Taotie,.872,1.476));
                b.put(ringGeo(.117,24,6),nose*T(0,-.231,.094)*Rx(1.571)*S(.119),oxide);
                for(int i:{-1,1})b.orb(point(nose,V(i*.149,.088,.041)),.024,fire(0xff8c21,.72),pearl);
            }
        }
        auto deck=assets.make("plank deck"+str(lod),[&](Mesh&m){
            m.sheet(lod?11:5,n,[&](float u,float v){
                float z=(v-.5)*14.071;
                return V((2*u-1)*(deckWidth(z)+.023),deckY(z),z);
            },1.131,6.41,true);
        });
        b.put(deck,ident(),elm);
        if(lod){
            for(int j=-26;j<=26;j++){
                float z=j*.2637;
                b.box(V(0,deckY(z)+.001,z),V(2*deckWidth(z)-.167,.005,.012),ebony);
            }
            b.box(V(0,.57,1.881),V(2.353,.17,.243),timber);
            b.box(V(0,.629,-2.301),V(2.232,.12,.31),timber);
        }
        // Arched woven canopy over the forward seats.
        auto cover=[&](float a,float v,float r){
            a=(.5f-a)*PI*1.076;
            return V(sin(a)*(1.354+r),1.417+(1.262+r)*cos(a),4.56*v-2.551);
        };
        auto hood=assets.make("covered cabin"+str(lod),[&](Mesh&m){
            m.sheet(lod==2?78:lod?26:8,lod?39:5,[&](float u,float v){return cover(u,v,-.011*sinf(v*11*PI));},1.8,1.13);
        });
        b.put(hood,ident(),Surface(0x704630,.411,.11,.042).map(Damask,.47,.9,2,2).shape(Robe));
        for(int i=0;i<=(lod?6:2);i++){
            float d=i/float(lod?6:2);
            auto rim=assets.make("boat canopy"+str(lod),[&](Mesh&m){
                tube(m,lod==2?64:lod?26:10,lod>=2?7:4,[&](float u){return cover(u,0,.027);},.039);
            });
            b.put(rim,T(0,0,d*4.56),i==0||i==6?patina:ebony);
        }
        for(int k:{-1,1}){
            for(int i:{0,1}){
                float z=-2.546+i*4.558;
                b.box(V(1.304*k,1.077,z),V(.088,.927,.087),elm);
                if(lod){
                    b.box(V(1.247*k,1.369,z),V(.1,.16,.119),oxide);
                    b.box(V(1.276*k,1.08,z),V(.124,.083,.092),gilt);
                }
            }
            b.box(V(k*1.297,1.291,-.272),V(.151,.066,4.789),ebony);
            b.box(V(k*1.207,.884,-.272),V(.09,.271,4.557),lacquer);
            if(lod){
                for(int j=0;j<7;j++){
                    float z=.97*j-2.36;
                    if(j<5)b.put(plane,T(k*1.266,1.079,z)*Ry(k*1.571)*S(.355,.399,1),scroll(.47,.333));
                }
                for(int j=0;j<8;j++){
                    float a=.492-.052*j;
                    b.rod(cover(a,0,.029)*V(k,1,1),cover(a,1,.029)*V(k,1,1),.012,straw,pin);
                }
                b.box(V(k*.856,.621,-.189),V(.397,.246,4.36),wood);
                b.box(V(k*.868,.788,-.189),V(.48,.091,4.362),elm);
            }
        }
        if(lod==2){
            for(int i=0;i<3;i++){
                auto hash=assets.make("woven crown"+str(i),[&](Mesh&m){
                    for(int j=i;j<96;j+=3){
                        tube(m,34,4,[&](float u){return cover(u,(j+.1)/96,.014);},.0058);
                    }
                });
                b.put(hash,ident(),i?timber:wood);
            }
        }
        // Staves for two bow lanterns and streamers.
        for(int j:{-1,1}){
            Mat stem=Ry(j<0?0:PI)*T(-.72,.692,4.976)*Rz(.041);
            b.put(lod?post:pin,stem*T(0,1.26,0)*S(.045,2.73,.045),elm);
            b.box(stem,V(-.131,2.392,.006),V(.992,.047,.079),ebony);
            if(lod){
                b.beam(point(stem,Y*1.984f),point(stem,V(-.428,2.389,0)),.032,.031,oxide);
                for(float h:{.061f,.507f,1.93f,2.31f,2.546f})
                    b.put(post,stem*T(0,h,0)*S(.054,.074,.054),brass);
                b.put(lod==2?ball:pearl,stem*T(0,2.673,0)*S(.067,.087,.061),gilt);
                b.put(pin,stem*T(.196,2.616,.021)*Rz(.068)*S(.009,.397,.009),oxide);
                invocation(b,stem*T(.217,2.791,.019),.212,1.213,4,j+23,lod,.436);
                for(int i=0;i<2;i++)silkenTail(b,stem*T(0,2.514,.004)*Ry(1.482)*Rz(-.227-i*.266),.099-i*.025,2.47-i*.466,i==0?0xd73114:0xffd293,67+i,lod,1.17);
            }
        }
    });
}
const Batch& guideCage(int lod){
    return cached("guiding lantern "+str(lod),[&](Batch&b){
        float h=.309;
        auto g=lathe("guide paper",{U(.116,-.297),U(.18,-.241),U(.212,-.147),U(.212,.146),U(.178,.24),U(.116,.297)},8,true,2);
        auto lampMat=Surface(0xff9d45,.44,.09,1.348).map(Paper,.531,1.217,2,1).shape(Lantern);
        b.put(g,Ry(TAU/16),lampMat);
        for(int k:{-1,1}){
            b.put(lod>=2?roundPost:pin,T(0,k*h,0)*S(.144,.048,.144),oxide);
            b.put(lod>=2?roundPost:pin,T(0,k*.337,0)*S(.121,.011,.121),gilt);
            b.put(post,T(0,k*.352,0)*S(.077,.03,.077),teal);
        }
        b.put(ringGeo(.099,25,6),T(0,.412,0)*Rx(PI*.5)*S(.057),gilt);
        auto rib=assets.make("cage rib"+str(lod),[&](Mesh&m){
            tube(m,lod==2?29:10,lod==2?9:5,[&](float v){return bez(V(0,-h,.124),V(0,-.232,.263),V(0,.23,.263),V(0,h,.124),v);},.0071);
        });
        for(int a=0;a<8;a++){
            Mat m=Ry(a*TAU/8);
            b.put(rib,m*Ry(TAU/16),patina);
            if(lod>=2){
                for(int j:{-1,1}){
                    b.box(m*T(0,j*.189,.201)*Rx(j*-.338),O,V(.161,.032,.016),umber);
                    b.box(m*T(0,j*.171,.209)*Rx(j*-.326),O,V(.161,.019,.017),gilt);
                    if(a%2)b.box(m*T(0,j*.124,.217)*Rz(.7854),O,V(.062,.062,.006),inlay);
                }
            }
        }
        if(lod>=1){
            b.rod(-Y*.323f,-Y*.542f,.0092,lacquer,pin);
            b.put(ball,T(0,-.45,0)*S(.029,.042,.029),jade);
            b.put(ball,T(0,-.491,0)*S(.025),brass);
            auto tail=assets.make("guide tassel"+str(lod),[&](Mesh&m){
                Random r(513);
                for(int i=0;i<(lod==2?83:17);i++){
                    float a=r.f()*TAU,rad=r.range(.011,.034),l=r.range(.343,.482);
                    tube(m,7,4,[&](float u){return circle(a+u*.41,-l*u-.51,rad*(.473+u*1.9))+V(.023*sin(u*6.14),0,-.07*u*u);},.0036);
                }
            });
            b.put(tail,ident(),cord.move(11,4.41));
        }
        if(lod==2){
            for(int a=0;a<4;a++){
                Mat m=Ry(a*PI*.5)*T(0,0,.219);
                b.put(plane,m*S(.146,.297,1),Surface(0xf79f45,.549,.017,.684).map(Ward,.984,.173).texUV(Q(.521,.944,.239,.036)).shape(Charm));
            }
            for(int k:{-1,1}){
                for(float f:{.292f,.268f})b.hoop(Y*(f*k),f==.292f?.141:.169,.036,gilt,48,5);
                auto q=assets.make("lamp lotus fret"+str(k),[&](Mesh&m){
                    m.sheet(89,4,[&](float u,float v){
                        float a=TAU*u,h=.251-v*.038;
                        return circle(a,k*(h+.014*sinf(8*a)),.192+v*.023);
                    },3,.29);
                });
                b.put(q,ident(),scroll(1,.23,.36));

            }
        }
    });
}
inline Mat ferryAt(v3 p,float t,float a,float size){
    float tilt=.018*sin(t*1.849+a),rock=.0164*sin(t*1.571+.41);
    return T(p+Y*(.026f*sinf(t*2.494f+p.z*.375f)))*Ry(a)*Rx(tilt)*Rz(rock)*S(size);
}
inline Mat bowLamp(Mat base,float t,int j){
    return base*Ry(j<0?0:PI)*T(-.72,.692,4.976)*Rz(.041)*T(-.522,2.392,0)*Rz(.112*sin(t*2.261+j))*Rx(-.021+.093*cos(t*1.824))*T(0,-.671,0)*Ry(.138f*sinf(t*.961+j));
}
void ferry(Show&s,Mat base,int lod,int seed=2,bool people=true,bool lights=false,float flame=1){
    using namespace folk;
    float t=s.t+.291*seed;
    auto &b=s.b;
    float scale=len(dir(base,Y));
    b.add(barge(lod),base);
    for(int j:{-1,1}){
        Mat m=bowLamp(base,t,j);
        v3 p=point(m);
        float g=flame*(.93+.061*sin(t*17.1+j)+.057*sin(t*10.37));
        if(!lod)b.add(lampSet(0,1),m*S(.543),1.13*g);
        else{
            b.add(guideCage(lod),m,g);
            b.rod(point(m,Y*.443f),point(m,Y*.672f),.011*scale,patina,pin);
            glow(s,p,.849*scale,0xff8c19,.293*g);
            glow(s,p,1.86*scale,0xfd680c,.094*g);
        }
        if(lights)s.lamp(p,0xff822a,1.893*scale*scale*g,.694*scale,6.67*scale);
        if(lod>=1){
            Mat side=base*T(j*1.29,1.816,1.989);
            lampion(s,side*S(.413),max(0,lod-1),0,g,seed+j,lights);
        }else b.add(lampSet(0,0),base*T(j*1.248,1.689,2.137)*S(.476),.816*g);
    }
    if(people){
        Actor a{Ferryman,lod,seed};
        a.stroke=t*2.513f;a.nod=.124-.039*cos(a.stroke);a.lean=.077+.096*sin(a.stroke);a.yaw=.299*sin(.7*t);
        walk(s,base*T(.403,deckY(4.271),4.271)*Ry(-.124)*S(1.103),a);
        if(lod||seed%2){
            for(int j=0;j<(lod?5:2);j++){
                float z=j==0?3.07:j==1?-3.426:j==2?-4.611:j==3?-.489:1.103;
                Actor q{j==0?Widow:j%3==1?Drifter:Mourner,j<=1?max(0,lod-1):lod==2?1:0,seed+j+54};
                q.nod=.176+.149*sin(t*.88+j);q.lean=.041;
                q.yaw=.491*sinf(.413*t+j*.264);
                if(j==0&&seed%4!=2)q.umbrella=0;
                if(j==1){q.light=1;q.casts=lights;}
                walk(s,base*T(j%2?.337:-.298,deckY(z),z)*Ry(j%2?.591:-.191)*S(.9311),q);
            }
        }
    }
    if(lights){
        s.lamp(point(base,V(0,2.233,.561)),0xff4c19,1.591*scale*scale,.334*scale,5.73*scale);
        s.lamp(point(base,V(2.82,3.39,3.79)),0x62d5ff,2.97*scale*scale,.291*scale,6.849*scale);
        s.lamp(point(base,V(.643,.103,1.821)),0x34b0dc,1.173*scale*scale,.529*scale,5.41*scale);
    }
}
void wake(Show&s,Mat base,float pace=1,int seed=173){
    v3 p=point(base);float scale=len(dir(base,X));
    v3 f=norm(dir(base,Z));
    s.w.custom[11]=Q(p.x,p.z,f.x,f.z);
    s.w.custom[12].x=scale;s.w.custom[12].y=pace;
    Random r(seed);
    for(int i=0;i<827;i++){
        int j=r.yes(.5)?1:-1;
        float u=frac(s.t*.162f*pace+r.f()),x=r.range(.015,.387);
        float d=6.841-13.88*u;
        float w=.427+sqrt(u)*2.311+x+sin(9.2*u+.721*j)*.071;
        v3 v=point(base,V(j*w,0,d));
        v.y=swell(v,s.t,s.w)+.031+.077*sq(r.f())*powf(1.-u,5.f);
        s.mote(v,r.range(.013,.031)*scale,V(.161,.476,.648)*r.range(.33,1.7),.417*sq(1-u),0);
    }
}
}
