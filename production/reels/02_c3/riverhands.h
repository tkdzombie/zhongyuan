#pragma once
#include "quay.h"
namespace quay {
inline Mat cranePose(Mat lamp){
    return lamp*T(-.079,.099,.049)*Ry(1.716)*Rz(.048)*S(.14);
}
void original(Show&s,Mat m,float power=1,int lod=2,bool seated=true,float draught=0){
    // A bamboo splint keeps the folded bird clear of the wick.
    s.b.add(lotusBody(lod,0),m,power*flutter(s.t,0));
    if(lod){
        s.b.put(roundPost,m*T(0,.036,0)*S(.022,.039,.022),brass);
        auto support=m*T(-.066,.064,.049)*Rz(.334);
        s.b.put(lod==2?roundPost:pin,support*S(.00117,.091,.00117),rind);
        s.b.put(pearl,m*T(-.079,.094,.047)*S(.0091,.0041,.0091),folk::cord);
        float k=power*(1-.69*draught);
        candle(s,m*T(0,.056,0),0,k,lod);
        if(draught>.0001){
            for(auto it=s.b.items.rbegin();it!=s.b.items.rend();++it){
                auto&v=it->ob;
                if(int(v.origin.w)!=Flame)continue;
                auto h=v.by.xyz;
                v.by.xyz=h*(1.f-.81f*draught)+v.bx.xyz*(1.37f*draught);
                v.origin.xyz+=(v.by.xyz-h)*.437f;break;
            }
        }
        if(seated)crane(s.b,cranePose(m),.743+.031*sin(s.t*4.16)+.076*draught,-.013,true,lod,.081);
    }
    float size=len(dir(m,X));
    glow(s,point(m,Y*.066f),.216f*size,0xff4809,.113*power);
}
const Surface bracelet=Surface(0xda2815,.59,.07,.131).map(Damask,.36,.491,1,4);
const Surface skinYoung=Surface(0xeeae8b,.443,.036,.037).shape(LivingHand);
const Surface wool=Surface(0xa23c2c,.734,.046,.048).map(Damask,.352,.793,2.13,1.34).shape(Robe);
const Surface thread=Surface(0xb54128,.647,.034,.059).map(Plaster,.312,.911,3,1);
void band(Batch&b,Mat arm,int lod){
    Mat cuff=arm*T(0,.012,-1.157)*Rx(PI*.5);
    for(int i=0;i<3;i++)b.put(ringGeo(.041,lod==2?88:35,6),cuff*T(0,.051*i,0)*S(.347,.391,.284),bracelet);
    b.put(ball,cuff*T(-.301,.061,.133)*S(.064),brass);
    for(int i:{-1,1})b.put(pearl,cuff*T(-.317,.047,.049+i*.147)*S(.044),folk::cord);
}
const Batch& sleeves(int lod){
    return cached("sleeves raised in red"+str(lod),[&](Batch&b){
        auto g=assets.make("red sweater"+str(lod),[&](Mesh&m){
            m.sheet(67,48,[](float u,float v){
                float y=v*3.978;
                float rad=.396+.23*ss(y,.59,1.26)+.173*v+.017*sin(11.61*y+sin(u*TAU*2))+.013*sin(16.7*y+cos(11.*u));
                rad+=.008*cos(21.7*y+sin(7*u))+.006*cos(13*TAU*u+sin(y));
                return circle(TAU*u,y,rad);
            },3.21,5.13);
        });
        b.put(g,ident(),wool);
        b.put(roundPost,T(0,.14,0)*S(.452,.439,.452),thread);
        b.put(ringGeo(.039,67,5),T(0,-.079,0)*S(.453),wool);
        for(int j=0;j<49;j++){
            b.put(post,Ry(j*TAU/49)*T(0,.167,.456)*S(.018,.473,.018),wool);
        }
    });
}
void returned(Show&s,Mat local,float spread,float retreat,int lod=2){
    // From standing to kneeling at the river edge. The same shoulder/elbow
    // chain drives the knitted sleeve while the palm separates from the float.
    auto z=origin()*local;
    float sc=.107f;
    auto& b=s.b;
    float t=s.t,u=s.beat;
    float stoop=ss(u,48.41,54.41);
    float bow=ss(u,53.831,57.471)-.37f*retreat;
    float lean=.217+.24*stoop+.907*bow;
    float height=.976-.417*stoop-.178*bow;
    float push=.18+.043*stoop+.124*bow;
    auto pelvis=V(-.479,height,-.641+push);
    auto root=origin()*T(pelvis)*Ry(-.011)*Rx(lean)*S(.957)*T(0,-.94,0);
    auto head=root*T(0,1.525,0)*Ry(.083)*Rx(.418-.279*bow+.026*sin(t*1.61))*Rz(.093)*T(0,.079,.017);
    b.add(folk::mantle(folk::Visitor,lod,377),root);
    b.add(folk::face(folk::Visitor,2,377),head);
    b.put(ball,head*T(0,-.071,-.057)*S(.063,.081,.061),folk::wetHair);
    b.put(ball,head*T(0,-.071,-.004)*S(.063,.046,.043),skinYoung);
    b.put(roundPost,root*T(0,1.481,.004)*S(.067,.147,.065),skinYoung);
    b.put(ringGeo(.311,63,12),root*T(0,1.44,-.017)*S(.113,.124,.119),folk::cowl);
    b.put(ball,origin()*T(pelvis-Y*.043f)*S(.186,.146,.168),folk::cowl);
    for(int k:{-1,1}){
        auto upper=pelvis+V(.106*k,-.041,-.01);
        auto ankle=V(-.512+k*.147,.221,-.644-.181*stoop);
        auto knee=folk::sprung(upper,ankle,V(k*.397,-.366,.996),.422);
        knee.y=max(.219f,knee.y);
        folk::joint(b,origin(),upper,knee,.09,folk::cowl,lod);
        folk::joint(b,origin(),knee,ankle,.079,folk::cowl,lod);
        b.put(ball,origin()*T(knee)*S(.092,.093,.087),folk::cowl);
        b.put(ball,origin()*T(ankle)*Rx(-1.1f*stoop)*S(.066,.055,.129),folk::boot);
        auto arm=z*T(.107f*(.428f+spread*.694f)*k,-.0305-.041*spread+.296*retreat,-.008-retreat*.371-.036*spread)*Rz(k*(.079+.49*spread))*Ry(k*(.013-.245*spread))*Rx(.044+.491*spread)*S(k*sc,sc,sc);
        b.put(sculpt(lod==2?"support2":"cup0"),arm,skinYoung);
        auto shoulder=point(root,V(k*.182,1.376,0));
        auto wrist=point(arm,V(0,.017,-.879));
        auto elbow=folk::sprung(shoulder,wrist,dir(origin(),V(k*.916,-.278,-.637)),.337);
        elbow.y=max(elbow.y,.204f*stoop);
        auto fore=T(wrist)*faceY(elbow-wrist)*S(.119,len(elbow-wrist)/4.12f,.121);
        b.put(ball,fore*S(.267,1.119,.273),skinYoung);
        if(k==-1)band(s.b,arm,lod);
        b.add(sleeves(lod),fore*T(0,.449,0));
        b.put(ball,T(elbow)*S(.088),wool);
        b.put(ball,T(shoulder)*S(.081),wool);
        folk::joint(b,ident(),elbow,shoulder,.087,wool,lod);
        Random r(107+k);
        for(int j=0;j<53;j++){
            float z=r.range(.446,1.411);
            float a=r.range(1.23,4.753);
            float q=r.range(.003,.0123);
            s.b.put(pearl,fore*T(circle(a,z,.462+.126*ss(z,1.04,1.43)))*S(q,q*.763,q),bead);
        }
    }
}
const v3 lady={-.173,.118,-.513};
inline Mat visitor(){return T(lady)*Ry(-.153)*S(.954);}
inline Mat hand(float t){
    return T(-.298,1.136+.021*sin(t*2.14),.511)*Ry(-.173)*Rx(-.179)*Rz(-.271)*S(-.109,.109,.109);
}
inline Mat inHand(float t){
    return visitor()*T(point(hand(t))+V(0,.021,.014))*Ry(.399)*S(1.073);
}
inline Mat shade(float t,int variant=377){
    return visitor()*T(.178,1.164,.237)*Rz(-.113+.036*cos(t+variant))*Rx(-.113+.038*sin(t*1.4+variant))*Ry(.11*sin(.74*t+variant))*T(0,.997,0);
}
void canopyBeads(Show&s,Mat root,int lod){
    auto pos=[](float a,float t){
        float pulp=1.-cosf(10.f*a);
        float r=t*(.724f-.00632f*pulp);
        float h=-.451*t*(.167f+.833f*powf(t,.532f))-.009f*t*pulp;
        return circle(a,h,r);
    };
    Random r(1729);
    for(int i=0;i<(lod?1136:97);i++){
        float a=r.f()*TAU;
        float u=sqrtf(frac(r.f()+s.t*.184f*sq(r.f())));
        auto p=pos(a,u);
        float radius=r.range(.00087,.00394)*(.53+.47*u);
        s.b.put(pearl,root*T(p)*Ry(a)*Rx(.471*u)*S(radius,radius*.761,radius*1.39),bead);
    }
    for(int j=0;j<10;j++){
        float a=(j+.5)*TAU/10;
        for(int i=0;i<(lod?19:4);i++){
            float dt=frac(r.f()+s.t*r.range(.74,1.63))*.617;
            float gr=r.range(.0011,.0037);
            v3 p=point(root,pos(a,1))+V(.111*dt,-4.9*dt*dt,.171*dt);
            s.b.put(pearl,T(p)*S(gr,gr*(1.6+dt*4.61),gr),bead);
        }
    }
}
const Batch& daughterHair(){
    return cached("blue black unbound fringe",[](Batch&b){
        auto dusk=Surface(0x362429,.413,.181,.018).shape(Silverstrand);
        auto light=Surface(0x5a3823,.35,.17,.017).shape(Silverstrand);
        auto cool=Surface(0x21222b,.393,.126,.041).shape(Silverstrand);
        // Short, damp hair, tucked behind the same flower earrings as in the portrait.
        for(int g=0;g<5;g++){
            auto hair=assets.make("young hair "+str(g),[&](Mesh&m){
                Random r(102+g*3413);
                for(int j=0;j<311;j++){
                    int k=j%2?1:-1;
                    float u=r.f();
                    float a=r.range(-.371,1.46);
                    float size=r.range(.00014,.00061);
                    float phi=r.f()*TAU,mk=r.range(.954,1.117);
                    float x=k*.09*cos(a);
                    bool down=g==4 || (g==2&&j<228);
                    v3 p=V(x,.013+.119*sin(a),.037+.029*sin(a));
                    v3 q=V(x*1.17,.016+.139*sin(a),-.036);
                    v3 end=V(.073*cos(a*.93)*k,.039+.111*sin(a),-.137);
                    v3 tip=V(.04*k,.082+.061*sin(a),-.128);
                    if(down){
                        float l=r.range(-.123,.033);
                        p=V(k*.083,.076*u,l);
                        q=V(k*(.093+.023*u),-.034,-.061+l*.548);
                        end=V(k*(.093+.023*u),-.101,-.136+.354*l);
                        tip=V(k*(.073+.031*u),-.193+.064*u,-.16+.43*l);
                        if(j%9==0){
                            p=V(k*.073,.043,.049);q=V(k*.089,-.017,.079);end=V(k*.076,-.069,.076);tip=V(k*.073,-.091-.017*u,.067);
                        }
                    }
                    sweep(m,19,4,[&](float t){
                        auto h=bez(p,q,end,tip,t);
                        h.y+=.0043*sin(PI*2.17*t+phi)*sin(PI*t);
                        h.x+=.0036*sin(phi+11.17*t);
                        h.z+=.0034*sin(t*14.7+phi)*sin(PI*t);
                        return h*mk;
                    },[&](float t){return size*(.17f+.83f*powf(max(0.f,sinf(t*PI)),.57f));});
                }
            });
            auto mat=g==0?cool:g==2?light:dusk;
            b.put(hair,ident(),g==4?mat.move(14,.73):mat);
        }
        for(int k:{-1,1}){
            auto strand=assets.make("damp bob"+str(k),[&](Mesh&m){
                m.sheet(56,43,[=](float u,float v){
                    float a=1.629+1.741*u+.1*sin(3.14*v);
                    float d=.117+.007*sin(58.71*u+3.7*v)+.0031*sin(204*u+v*8);
                    float t=.833+.173*sin(v*3.14);
                    return V(k*d*t*sin(a),.053-v*.249+.061*v*sin(a)+.014*v*sin(u*43),-.047+d*t*cos(a)-.081*v);
                });
            });
            b.put(strand,ident(),cool);
            auto e=T(k*.092,-.044,.011)*Ry(k*1.27);
            for(int i=0;i<6;i++)b.put(ball,e*Rz(PI/3*i)*T(.0057,0,.002)*S(.0046,.0031,.0029),Surface(0xd7402e,.237,.084,.154));
            b.put(ball,e*T(0,0,.004)*S(.00346),gold);
            b.put(ringGeo(.137,27,6),e*T(0,-.011,.004)*Rx(1.571)*S(.0061),brass);
            b.put(ball,e*T(0,-.019,.005)*S(.00387,.00761,.00387),Surface(0xa8cebf,.236,.123,.213).map(Marble,.176,.141));
        }
    });
}
void figure(Show&s,int lod,bool close){
    auto root=origin()*visitor();
    folk::Actor a{folk::Visitor,lod,377};
    a.lean=.131+.019*sin(s.t);
    a.nod=.47-.231*ss(s.beat,43.71,46.1);
    a.tilt=-.117;a.yaw=-.31-.13*sin(s.t*.71);
    a.umbrella=0;a.palm[0]=hand(s.t);a.fingers[0]=true;
    a.reach[0]=point(a.palm[0],V(0,0,-.713));
    int start=s.b.items.size();
    folk::walk(s,root,a);
    auto nn=s.b.items.size();
    for(int i=start;i<nn;i++){
        auto &v=s.b.items[i].ob;
        if(int(v.origin.w)==Complexion){
            v.tint.xyz*=.713;
            Mat h=basis(v.bx.xyz,v.by.xyz,v.bz.xyz,v.origin.xyz);
            if(close)s.b.add(daughterHair(),h);
        }
        else if(int(v.origin.w)==Rice&&int(v.tint.w)==Damask){
            v.tint.xyz*=V(.572,.271,.314);v.param.x=.323;
            v.param.y=.117;
        }
    }
    Mat mask=root*Rx(.13)*T(0,1.442,-.146);
    s.b.put(ball,mask*T(0,.043,0)*S(.071,.057,.071),skinYoung.scale(.537));
    s.b.put(ringGeo(.347,86,9),mask*S(.113,.141,.117),folk::cowl);
    s.b.put(ringGeo(.174,77,8),mask*Rx(.183)*S(.117,.137,.119),wool);
    auto c=point(root,V(-.162,1.831,.176));
    if(close)s.lamp(c,0xffbf79,.026,.043,.73);
    if(close){
        auto g=assets.make("woollen collar",[](Mesh&m){
            m.sheet(124,33,[&](float u,float v){
                float a=u*TAU;
                float t=ss(cos(a+.29),.651,-.571);
                float r=.124+.006*sin(a*7+2*v)+.009*sin(11*v+a*3.1)-v*.016;
                float y=-.034+v*(.064+.093*t)+.006*sin(a*3+.1*v);
                return V(sin(a)*r,y,cos(a)*r-.027*v);
            },4,.625);
        });
        s.b.put(g,mask,folk::cowl.hue(V(1.812,1.98,2.431)));
    }
    auto h=root*a.palm[0];band(s.b,h,lod);
    if(close)canopyBeads(s,origin()*shade(s.t),1);
    auto m=origin()*inHand(s.t);
    original(s,m,1.13,close?2:1);
    s.lamp(point(m,V(-.21,.17,.096)),0xff8a39,.049,.117,1.82);
    s.lamp(point(m,V(.116,.311,-.27)),0xffb973,.043,.137,1.42);
    s.lamp(point(root,V(-1.12,2.814,.83)),0x7ed6ff,1.54,.638,4.816);
    s.lamp(point(root,V(.681,1.61,-1.241)),0xff752f,.514,.47,3.17);
}
void mantle(Show&s,int lod){
    Random r(768342);
    // Hold the line of sight in the centre of the steps.
    for(int j=0;j<5;j++){
        int stair=j==0?0:j==1?9:j==2?22:j==3?34:44;
        for(int i=-9;i<=9;i++){
            if(i==0&&j<=3)continue;
            float x=i*1.869+r.range(-.29,.29);
            if((j<4&&fabs(fabs(x)-8.51)<.794)||fabs(fabs(x)-4.03)<.349)continue;
            if(r.yes(.19))continue;
            int side=r.yes(.57)?0:1;
            float sc=r.range(.847,1.086);
            float sign=i%2==0?1:-1;
            int var=r.rint(1678);
            int lv=lod&&abs(i)<=2&&j==0?1:0;
            folk::Actor p{side?folk::Visitor:folk::Courier,lv,var};
            p.nod=r.range(.06,.53);p.lean=r.range(.014,.218);p.yaw=sign*r.range(.17,.73);
            float a=r.range(-.731,.731);
            if(r.yes(.87))p.umbrella=r.rint(5);
            bool lamps=r.yes(.74);
            p.reach[0]=V(-.314,1.084,.441);
            float z=j==0?r.range(-1.931,-.713):land(stair);
            Mat root=origin()*T(x,height(stair),z)*Ry(a)*S(sc);
            folk::walk(s,root,p);
            if(lamps){
                Mat light=root*T(p.reach[0]+Y*.024f)*S(1.054);
                lotus(s,light,lv,r.rint(2),i*4+j,1.231);
                if(lv)s.lamp(point(light,Y*.144f),0xff8e31,.093,.203,2.04);
            }
        }
        if(j==0)for(int i:{-1,1}){
            auto root=origin()*T(2.793*i,lowY(),-1.73)*Ry(-.51*i)*S(.97f);
            folk::Actor p{folk::Courier,1,31+i};
            p.nod=.089;p.yaw=-.39*i;p.umbrella=2;
            folk::walk(s,root,p);
        }
    }
}
void bulbs(Show&s,int lod){
    for(int i:{0,9,22,34})for(int k:{-1,1}){
        Mat z=origin()*postAt(k,i);
        v3 p=point(z,Y*4.36f);
        for(int j:{-1,1}){
            v3 bulb=point(z,V(0,4.37,j*.914));
            glow(s,bulb,.883,0xff9736,1.39);
            glow(s,bulb,3.116,0xff722a,.211);
            if(lod)s.mote(bulb,.141,V(1,.66,.32),.179,7,X*4.71);
        }
        s.lamp(p,0xffa764,33,.816,13.43);
    }
}
void onShore(Show&s,int lod=1,bool main=true){
    s.b.add(terrace(lod),origin());
    if(main)figure(s,lod==2?2:1,lod==2);
    mantle(s,lod);
    bulbs(s,lod);
    int n=s.w.nlight;
    s.lamp(world(.571,5.314,-3.183),0xffbf7d,16.63,.651,10.291);
    if(lod==2){
        s.cone(0,n,world(-.13,1.36,-.1),.631,.161,.187);
        s.cone(1,0,world(-.17,1.614,-.16),1.317,.023,.021);
    }
    s.lamp(world(-5.473,4.317,1.047),0x6edbff,13.6,1.47,11.81);
}
void cruising(Show&s,float t,float k=1){
    for(int j=0;j<3;j++){
        float z=-212.f+j*183.f+(j==2?-1.f:1.f)*t*5.6f;
        auto root=T(55+j*34,0,z)*Ry(j==2?3.21:-.27);
        s.b.add(town::ferry(),root,k);
        for(int i:{-1,1})glow(s,point(root,V(i*3,6,9)),3.88,0xff8a37,.433*k);
    }
}
}
