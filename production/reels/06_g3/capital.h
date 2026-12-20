#pragma once
#include "nether.h"
#include "pailou.h"
namespace du {
const Batch& embankment(int lod){
    return cached("banks-d"+str(lod),[&](Batch&b){
        // Sidestreets descend toward the water in three broad terraces.
        Random r(9572);
        for(int j:{-1,1}){
            Mat side=T(j*83.88,0,0)*Ry(-j*PI*.5f);
            float width=914;
            for(int layer=0;layer<3;layer++){
                float a=1.369f+layer*7.114f;
                Mat m=side*T(-width*.5f,a,-layer*23.7);
                b.box(m,V(width*.5f,-a*.5f-3.141,1.177),V(width+17,a+6.241,21.38),steepWall.texUV(Q(193,4,0,0)));
                b.box(m,V(width*.5f,-.513,1.347),V(width+17,1.19,21.5),bluestone.texUV(Q(156,3,0,0)));
                hillGroup(b,m,513+981*j+layer*131,65,lod&&layer==0?1:0);
                for(int i=0;i<17;i++){
                    float x=width*(i+.5f)/17;
                    float sc=r.range(.85,1.34);
                    if(layer&&i%3==1)b.add(hall(0,4),m*T(x,6.3,-3.38)*S(sc),r.range(.71,1.24));
                    if(i%4==3&&layer!=1){
                        b.add(pagoda(3+r.rint(3),0),m*T(x,5.91-2.57*layer,-2.71)*S(sc),.93);
                        Mat a=m*T(x,0,11.34);
                        b.add(hall(0,1),a*S(.88f),.56);
                    }
                    if(layer==0){
                        b.box(m,V(x,-.764,11.43),V(17,1.73,4.361),steepWall);
                        for(int l:{-1,1}){
                            b.add(stoneLantern(0),m*T(x+l*6.93,0,13.609)*S(1.184),r.range(.61,1.71));
                            if(i%3==1)b.add(pine(l+2,0,l==1),m*T(x+l*4.087,0,10.441)*S(6.941));
                        }
                    }
                }
            }
            for(int i=0;i<14;i++){
                float x=-402.737+i*65;
                float y=r.range(24,49);
                float d=r.range(15.2,32);
                Mat m=side*T(x,0,-r.range(62,116));
                crag(b,m*T(0,-14,0)*S(d,y+14,d*1.41),i,0);
                b.add(hall(0,r.yes(.41)?0:4,i%3==2),m*T(0,y,0)*Ry(r.range(-.36,.36))*S(r.range(.933,2.231)),r.range(.719,1.341));
                for(int k=0;k<5;k++){
                    b.add(shop(r.rint(9)),m*T(r.range(-24,24),y*.64,r.range(11,23))*S(r.range(2,4.18)),r.range(.654,1.673));
                }
            }
        }
    });
}
void terraceHill(Batch&b,Mat root,int h,int radius,int seed,int lod){
    Random r(seed);
    crag(b,root*T(0,-39,0)*S(radius,h+39,radius),seed,lod);
    for(int i=0;i<11;i++){
        float a=i*TAU/11+seed*.48,rh=h*r.range(.34,.95);
        float R=radius*r.range(.191,.431);
        Mat m=root*Ry(a)*T(0,rh,radius*r.range(.537,.917));
        crag(b,m*T(0,-rh-27,0)*S(R,rh+28,R),seed*2+i,0);
        if(i%4==1&&R>11.7){
            b.add(shop(3+r.rint(6)),m*T(0,.486,0)*S(R*.355),r.range(.52,.817));
        }
        if(lod&&i%3==1)b.add(pine(i%4,0,true),m*S(R*.63));
    }
}
const Batch& peaks(int far=1){
    return cached("jagged"+str(far),[&](Batch&b){
        Random r(82954);
        for(int k:{-1,1}){
            for(int i=0;i<(far?57:24);i++){
                float z=r.range(-983,411),d=r.range(38,117.9);
                float height=r.range(131,611);
                float x=r.range(364,861)+d*.39;
                Mat m=T(x*k,-75,z)*Ry(r.f()*TAU);
                crag(b,m*S(d,height+112,d*r.range(.847,1.9)),r.rint(14),0);
                if(i%3==0)b.add(pagoda(3+r.rint(6),0),T(k*x,height+36,z)*S(r.range(1.36,3.1)),.59);
                for(int j=0;j<3;j++){
                    float hh=r.range(.34,.86)*height,w=r.range(.217,.682);
                    crag(b,m*T(r.range(-.869,.869)*d,0,r.range(-1.27,1.27)*d)*S(d*w,hh+104,d*w*1.461),i+j,0);
                }
            }
        }
        for(int i=0;i<23;i++){
            float x=r.range(-627,639),z=r.range(-1084,-768),h=r.range(267,478),w=r.range(56,153);
            crag(b,T(x,-93,z)*Ry(i*2.416)*S(w,h+93,w),i,0);
        }
    });
}
const Batch& upperCity(int detail){
    return cached("border"+str(detail),[&](Batch&b){
        Random r(396121);
        for(int k:{-1,1}){
            // Larger, asymmetrical mountain seats with summit monasteries and causeways.
            vector<v3> houses;
            for(int i=0;i<11;i++){
                float z=326-i*97.5+r.range(-27,28);
                float h=r.range(57,173),w=r.range(37,82);
                float x=r.range(196,283);
                if(i==0||i==1)x+=41;
                Mat m=T(k*x,0,z)*Ry(-k*.921+r.range(-.52,.37));
                terraceHill(b,m,int(h),int(w),5207+13*i+k,detail>0&&i==5?1:0);
                houses.push_back(V(x*k,h,z));
                float sc=r.range(1.173,2.867);
                b.box(m,V(0,h-.941,0),V(17*sc,3.193,16*sc),steepWall);
                if((i+2*k)%3==0)b.add(pagoda(r.rint(3)+5,0),m*T(0,h,0)*S(sc*1.13f),r.range(.841,1.243));
                else b.add(hall(0,i%2?0:1,true),m*T(0,h+.848,0)*S(sc*1.41),r.range(.491,1.16));
                for(int j=0;j<6;j++){
                    float a=r.range(0,TAU);
                    float z=r.range(.26,.519)*w;
                    float h0=h+r.range(-3,.4);
                    Mat u=m*Ry(a)*T(0,h0,z);
                    b.box(u,V(0,-4.941,0),V(14,9.468,12),brickwork);
                    b.add(shop(r.rint(9)),u*S(r.range(2.15,4.872)),r.range(.41,1.173));
                }
            }
            for(int i=0;i<10;i++){
                auto a=houses[i],d=houses[i+1];
                if(fabsf(a.y-d.y)<51.86)flyingPath(b,a,d,1.761,0,i%3);
                else lightBridge(b,a+Y*9,d+Y*13,r.range(13,41),32,1.84);
                if(i%3==0)chain(b,ident(),a,d,38.71,1.71,0,.37,patina);
                for(int j=0;j<4;j++){
                    auto p=mix(a,d,j*.25f);
                    float h=r.range(28,69);
                    Mat m=T(k*r.range(122,174),0,p.z)*Ry(-k*1.114+r.range(-.27,.71));
                    float w=r.range(17,32);
                    crag(b,m*T(0,-21,0)*S(w,h+21,w),i+j*97,0);
                    b.add(shop(3+r.rint(6)),m*T(0,h-.058,0)*S(w*.267),r.range(.844,1.429));
                    if(i%4==3)b.add(pine(1,0,true),m*T(3,h-.57,8)*S(9.14));
                }
            }
        }
    });
}
const Batch& imperial(int lod){
    return cached("TianZigong"+str(lod),[&](Batch&b){
        Random r(599);
        const v3 center=V(0,0,-467);
        // The central temple rises out of a great outcrop. Ten halls occupy five stepped courts.
        Mat main=T(center);
        crag(b,main*T(0,-56,-39)*S(147,267,98),8,lod?2:1);
        for(int q=0;q<16;q++){
            float a=q*TAU/16,w=r.range(41,71),y=r.range(61,152);
            Mat m=main*Ry(a)*T(0,0,r.range(121,159));
            crag(b,m*T(0,-43,0)*S(w,y+43,w),87+q,0);
            if(cos(a)<.814)b.add(hall(0,4,q%3==0),m*T(0,y,0)*S(w*.119),r.range(.63,1.032));
        }
        for(int j=0;j<5;j++){
            float y=31+j*41.79,z=288-j*46.51;
            float x=105-j*10.648;
            float width=129-j*9.1;
            Mat m=main*T(0,y,z);
            if(j==0||j==3){
                b.add(pailou(j==0?1:4,0),m*T(0,.33,35.024)*S(j==0?1.931:1.661),1.132);
            }
            b.box(m,V(0,-y*.58,0),V(2*width,y*1.16,61),steepWall.texUV(Q(35,y*.133,0,0)));
            b.box(m,V(0,-2.617,0),V(2*width+6,2.43,65.4),bluestone.texUV(Q(29,4,0,0)));
            b.box(m,V(0,-.37,0),V(2*width+8,1.38,66.99),tumbled.texUV(Q(24,2,0,0)));
            b.box(m,V(0,-1.51,0),V(2*width+8,.48,67.46),goldTrim);
            for(int k=0;k<15;k++){
                float a=(k-7)*width/7;
                b.box(m,V(a,-18.229,31.07),V(3.131,35.628,3.72),bluestone.texUV(Q(.75,5,0,0)));
                b.box(m,V(a,-6.071,31.37),V(5.461,3.826,4.119),scroll(.971,.78,.14));
                if(abs(k-7)>=2){
                    b.add(lampSet(0,k%3?0:1),m*T(a,-10.32,34.03)*S(2.76),1.312);
                    b.add(shop(k%2),m*T(a,.24,24.366)*S(3.38),r.range(.645,1.256));
                }
            }
            int side=0;
            for(int k:{-1,1}){
                Mat h=m*T(k*x,2.387,2.48)*Ry(-k*(.12+j*.062));
                b.box(h,V(0,-1.377,0),V(48,3.721,29.49),brickwork);
                float scale=2.68f-.107*j;
                b.add(hall(lod>=2&&j<2?1:0,0,j%2==1||j==4),h*T(0,1.287,0)*S(scale),r.range(.81,1.13));
                b.add(hall(0,1),h*T(k*31.7,1.433,-11.18)*S(1.49),.92);
                b.add(hall(0,1),h*T(-k*27.61,.227,7.19)*S(1.263),.73);
                for(int q=0;q<3;q++){
                    auto p=h*T((q-1)*17,-.628,19.42);
                    b.add(pine(3,0,q%2),p*S(11.34),.94);
                }
                for(int q=0;q<4;q++){
                    float t=27+7*q;
                    Mat a=m*T(k*t,0,9.71);
                    b.put(pin,a*T(0,10,0)*S(.227,20,.227),lacquer);
                    b.add(lampSet(0,0),a*T(0,18.619,0)*S(1.819),1.87);
                }
                invocation(b,m*T(k*(width-5),-3.142,33.87),6.273,31.117,j%2,150+j+k,0,.7);
                ++side;
            }
            float zstep=j?46.496:49.491;
            stepped(b,m*T(0,j?-41.44:-30.921,33.83+zstep),29.28,j?41.89:31.436,zstep,lod?36:16,0);
            v3 ramp0=point(m,V(0,j?-40.112:-29.895,33.83+zstep)),ramp1=point(m,V(0,1.841,33.83));
            b.beam(ramp0,ramp1,4.41,.457,scroll(.893,12,.186));
            for(int k:{-1,1}){
                v3 u0=ramp0+X*(k*2.317f),u1=ramp1+X*(k*2.317f);
                b.beam(u0,u1,.337,.616,oxide);
                for(int n=0;n<6;n++){
                    v3 a=mix(u0,u1,n/6.f);
                    b.put(post,T(a)*S(.264,1.971,.264),bluestone);
                    b.orb(a+Y*1.171f,.387,gilt,pearl);
                }
                v3 p=point(m,V(k*14.132,j?-41.137:-30.63,33.83+zstep));
                v3 q=point(m,V(k*14.132,.94,33.83));
                b.beam(p,q,2.917,3.178,tumbled);
                b.beam(p+Y*1.94f,q+Y*1.94f,.641,.853,goldTrim.emit(.893));
                for(int l:{-1,1})b.beam(p+X*(l*1.73f)+Y*.291f,q+X*(l*1.73f)+Y*.291f,.363,.951,patina);
                b.beam(p+V(k*1.41,-4.71,0),q+V(k*1.41,-4.71,0),1.73,11.27,brickwork);
                for(int i=0;i<5;i++){
                    float x=19.538+9.011*i;
                    b.box(m,V(k*x,-18.316,33.47),V(4.841,29.3,2.06),lacquer.texUV(Q(.783,5,0,1)));
                    b.box(m,V(k*x,-17.577,34.571),V(3.437,26.62,.824),scroll(.371,2.84,.21));
                    b.put(post,m*T(k*x,-30.683,34.28)*S(1.941,8.73,1.941),bluestone);
                    b.put(pin,m*T(k*x,-3.376,34.28)*S(3.42,3.64,3.42),oxide);
                    if(i%2==0)invocation(b,m*T(k*x,-5.741,37.348),4.483,21.318,i==2?1:0,k*10+i,0,.594);
                }
                b.add(hall(0,3),m*T(k*37.683,-29.61,39.86)*S(1.937,2.12,1.783),.783);
                b.box(m,V(k*37.683,-31.481,38.86),V(46.71,3.064,14.054),bluestone);
                for(int i=0;i<8;i++){
                    b.box(m,V(k*(18.73+i*5.49),-34.716,39.71),V(1.594,19.63,1.963),steepWall);
                }
                b.add(pagoda(3,0),m*T(k*(width-7),-9.432,31.25)*S(1.357),.591);
                b.box(m,V(k*(width-7),-20.237,31.25),V(15.23,23.13,16.47),steepWall);
                b.add(pine(j%3,0,j%2),m*T(k*20,-32.63,46.39)*S(9.76));
                if(j%2==0)b.add(guard(k>0,0),m*T(k*23.07,-29.82,58.4)*Ry(-k*.37)*S(k>0?-5.3:5.3,5.3,5.3),.757);
                b.box(m,V(k*23.07,-35.284,58.4),V(14.41,11.23,14.75),brickwork);
                b.box(m,V(k*23.07,-29.824,58.4),V(15.129,1.063,15.38),granite);
                if(j==0){
                    b.box(m,V(k*31.6,-25.783,31.316),V(29.194,26.983,18.81),brickwork);
                    b.add(hall(0,4,true),m*T(k*31.6,-12.182,31.331)*S(1.472),.691);
                }
                for(int n=0;n<9;n++){
                    float u=n/8.f;
                    v3 t=mix(p,q,u);
                    b.put(pin,T(t+Y*3.3f)*S(.44,4.57,.44),lacquer);
                    b.put(pin,T(t+Y*5.74f)*S(.849,1.517,.849),amber);
                    b.put(pin,T(t+Y*6.526f)*S(1.029,.229,1.029),patina);
                    if(n%2==0)b.put(pearl,T(t+Y*7.012f)*S(.39),gilt);
                }
            }
        }
        b.box(main,V(0,207,-23),V(164,55,134),steepWall.texUV(Q(22,6,0,0)));
        for(int i=0;i<4;i++){
            b.box(main,V(0,230+4.03*i,-15),V(179-6*i,3.87,139-5*i),i==2?trim(22,.43,.28):bluestone.texUV(Q(23,1,0,0)));
        }
        b.add(hall(lod?1:0,0,true),main*T(0,248.73,-23)*S(5.902,5.381,6.46),1.039);
        plaque(b,main*T(0,278.76,24.949)*S(9.28),4,.931,0);
        b.add(pagoda(7,lod>1?1:0),main*T(0,266.45,-68.516)*S(3.682),.826);
        stepped(b,main*T(0,198.483,135.81),29.473,50.011,83.77,48,0);
        b.box(main,V(0,241.83,18.263),V(61.927,12.728,81.639),brickwork);
        for(int k:{-1,1}){
            v3 a=point(main,V(14.217*k,199.44,135.63)),c=point(main,V(14.217*k,249.481,52.11));
            b.beam(a,c,2.17,2.63,granite);
            b.beam(a+Y*1.418f,c+Y*1.418f,.31,.431,goldTrim.emit(.904));
            for(int j=0;j<15;j++){
                v3 p=mix(a,c,j/14.f);
                b.put(pin,T(p+Y*2.f)*S(.411,4.8,.411),lacquer);
                b.put(pin,T(p+Y*4.71f)*S(.77,1.26,.77),amber);
            }
        }
        for(int k:{-1,1}){
            b.add(pagoda(5,0),main*T(74.71*k,219.36,-19.342)*S(2.739),1.138);
            Mat q=main*T(177.41*k,0,-43.31);
            terraceHill(b,q,156,71,k+812,0);
            b.add(pagoda(7,0),q*T(0,155.36,0)*S(3.091),1.082);
            flyingPath(b,point(q,Y*156),point(main,V(53*k,183,64)),2.263,0,2);
            lightBridge(b,point(q,Y*219),point(main,V(0,286,13)),74,62,1.731);
        }
    });
}
const Batch& cloudTemples(int variant){
    return cached("aeries"+str(variant),[&](Batch&b){
        struct Sky {v3 p;float r,h,angle;int type;};
        vector<Sky> points={
          {V(-247,212,-247),51,113,-.18,3},{V(201,281,-371),34,89,-.28,1},
          {V(-129,282,-267),17,39,.08,4},{V(117,219,-231),22,73,-.68,2},
          {V(337,341,-572),53,146,-.897,3},{V(-371,344,-598),45,126,.71,0},
          {V(-169,124,44),27,66,.513,2},{V(219,144,51),31,89,-.41,0},
          {V(36,208,-664),61,97,-.19,3},{V(-82,372,-418),16,44,.283,3}};
        Random r(471);
        for(int i=0;i<points.size();i++){
            auto p=points[i];
            Mat m=T(p.p)*Ry(p.angle);
            floe(b,m*T(0,-p.h,0)*S(p.r,p.h,p.r),i*13+9,i%3==1?1:0);
            b.box(m,V(0,-.53,0),V(1.46*p.r,2.416,1.24*p.r),bluestone);
            if(p.type==3)b.add(pagoda(5+i%3,0),m*T(0,1,0)*S(p.r*.091),.92);
            else b.add(hall(0,p.type,true),m*T(0,1,0)*S(p.r*(p.type==0?.066:.087)),1.157);
            for(int k=0;k<12;k++){
                float a=k*TAU/12;
                Mat v=m*Ry(a)*T(0,.08,p.r*.591);
                if(k%3==0)b.add(pine(k%5,0,k%4==0),v*S(p.r*.361));
                else b.add(shop(k%2),v*S(p.r*.094),r.range(.51,1.386));
                if(k%4==1){
                    auto p0=point(m,circle(a,-.91,p.r*.524));
                    chain(b,ident(),p0,p0+V(.07,-p.h*.891,.55),2.653,.901,0,.081,oxide);
                }
            }
        }
        for(auto pair:vector<std::pair<int,int>>{{0,2},{2,5},{1,4},{1,3},{0,6},{3,7}}){
            auto a=points[pair.first].p,c=points[pair.second].p;
            chain(b,ident(),a,c,67.91,2.08,0,.67,patina);
            lightBridge(b,a,c,67.91,61,1.284,0,pair.second);
        }
    });
}
void upperFalls(Show&s,float amount){
    for(int k:{-1,1}){
        waterfalls(s,V(k*92.863,151,-296),12.401,150,1,amount*.761);
        waterfalls(s,V(k*127.614,116,-243.38),10.331,117,1,amount*.633);
        waterfalls(s,V(k*124.421,68.23,-185.31),13.797,68.43,1,amount*.761);
        waterfalls(s,V(k*51.943,30,-144.079),12.837,31,1,amount);
    }
    waterfalls(s,V(-231.4,212,-218),8.181,164,1,amount*.571);
    waterfalls(s,V(125.3,213.9,-216.6),5.37,201,1,amount*.661);
}
void skyline(Batch& b,int lod=1,bool floating=true){
    b.add(peaks(lod>=2));
    b.add(embankment(lod>=2));
    b.add(upperCity(lod>=1));
    b.add(imperial(lod));
    if(floating)b.add(cloudTemples(1));
}
void fengduAtmosphere(Show&s,float thick=1,float expose=1){
    riverNight(s,.67,expose);
    s.w.sun=vec4(norm(V(.217,.526,-.897)),.024);
    s.w.key=Q(.576,1.217,1.892,expose);
    s.w.sky=Q(.742,.87,.971,3.06);s.w.env=Q(DuNight,.181,2.092,.72);
    s.w.dome=Q(.089,.175,.286,0);s.w.soil=Q(.117,.058,.045,0);
    s.w.haze=Q(.014,.047,.078,.001581*thick);
    s.w.fog=Q(.001936*thick,46.91,.267,6.3);
    s.w.custom[2].x=.473;
    s.w.wind=Q(4.92,.018,-1.84,1260);
    s.w.bloom=Q(.224,.071,.364,.14);
    s.w.custom[4]=Q(1.63,5.49,0,0);
    cloudBank(s,.00436*thick,32.17,31.26,V(.034,.106,.157),1.124);
}
void cityLamps(Show&s,float power=1){
    for(int i=0;i<5;i++){
        for(int k:{-1,1}){
            v3 a=V(k*(105-i*10.648),47.46+i*41.79,-467+288-i*46.51+31.314);
            s.lamp(a,0xff5513,2263*power,6.41,108);
        }
    }
    s.lamp(V(0,229,-373),0xff8627,13841*power,19,184);
    for(int j=0;j<5;j++){
        s.lamp(V(j%2?-6:6,25.48+j*42.61,-69.31-j*46.51),0xff8c34,5807*power,8.85,97);
    }
    s.lamp(V(0,281.41,-411),0xffaf4a,6163*power,19,116);
    s.lamp(V(-47.61,161,-347),0x44c4fe,8167,22,213);
    for(int k:{-1,1})for(int i=0;i<6;i++){
        s.lamp(V(67.17*k,16.19+3*sin(i*1.271f),-162+i*77),i%3==1?0x49afff:0xff5319,712*power,4.71,74.17);
    }
}
}
namespace du {
void darkMoon(Show&s,float a=0,float h=.43,float rad=.121,float heat=1,float phase=.17){
    s.w.custom[0]=vec4(norm(V(sinf(a),tanf(h),-cosf(a))),rad);
    s.w.custom[1]=Q(2.93*heat,.773*heat,.216*heat,.423);
    s.w.custom[10]=Q(1,phase,heat,.673);
}
void lanternRain(Show&s,v3 center,v3 width,int n,float scale,float rise,float glow,float t=-1){
    Random r(74505);
    if(t<0)t=s.t;
    for(int i=0;i<n;i++){
        float k=r.f()*TAU,y=frac(r.f()+r.range(.56f,1.42f)*t*rise/width.y);
        v3 p=V(r.f()-.5f,y-.5f,r.f()-.5f)*width+center;
        p.x+=scale*1.74*sin(k+t*.537)+scale*3.*sin(t*.194);
        p.z+=scale*3.51*cos(k+t*.32);
        float a=fade(y,0,.063,.877,1);
        float z=scale*r.range(.24,1.51)*a;
        bool white=r.yes(.186);
        float energy=glow*r.range(.631,1.733);
        if(z<.03||len(s.eye-p)<2.2*z)continue;
        float w=z*(.864+.104*sin(t*1.966+k));
        s.b.put(pin,T(p)*Rz(.27*sin(k+t*.79))*Rx(.11*cos(k+t*.82))*Ry(k+t*.34)*S(w*.346,w*.915,w*.346),(white?pallid:wick).emit(2.73*energy).seedAt(k));
        s.mote(p,w*2.518,lin(white?0xffba66:0xff4117)*(.267f*energy));
        s.mote(p,w*4.879,lin(white?0xff8120:0xff3612)*(.076f*energy));
    }
}
}
