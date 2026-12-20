#pragma once
#include "ink.h"
namespace court {
using namespace du;
using namespace folk;
const Surface soot=Surface(0x251719,.447,.13,.011).map(Teak,.673,.941,1,3);
const Surface redBlack=Surface(0x691916,.314,.26,.049).map(Flake,.61,.81,2,4);
const Surface sunTablet=Surface(0x814346,.429,.26,.094).map(Plank,.74,.766,2,1);
const Batch& collection(int way,int lod){
    // A bay of painted scrolls below a carved lintel, seen in the galleries behind the dais.
    return cached("scroll rack"+str(way)+"."+str(lod),[&](Batch&b){
        Random r(1143+way*67);
        b.box(V(0,2.133,-.561),V(5.682,4.273,.193),ebony);
        for(int i=0;i<=5;i++){
            float x=i*1.088-2.72;
            b.box(V(x,2.184,0),V(.127,4.373,1.391),umber);
            if(lod)b.box(V(x,2.217,.7),V(.022,4.331,.033),goldTrim);
        }
        for(int i=0;i<=5;i++){
            float y=i*.841;
            b.box(V(0,y,0),V(5.517,.116,1.37),timber);
            if(i==5)break;
            for(int x=-2;x<=2;x++){
                int type=r.rint(6);
                Mat q=T(x*1.088,y+.059,.03);
                if(r.yes(.43)){
                    int n=3+r.rint(4);
                    for(int j=0;j<n;j++){
                        float dx=(j-(n-1)*.5f)*.143;
                        if(lod)b.add(boundScroll(0,j+type),q*T(dx,.386,.099)*Ry(-.131)*Rz(1.57+r.range(-.064,.064))*S(.839));
                        else b.put(pin,q*T(dx,.36,.179)*S(.074,.711,.071),j%2?archivePaper:woven);
                    }
                }else{
                    int n=1+r.rint(4);
                    for(int j=0;j<n;j++){
                        auto h=q*T(.094*r.range(-1,1),j*.137,.167)*Ry(r.range(-.21,.21));
                        if(lod)b.add(closedBook(0,type+j),h*S(1.19,.946,.821));
                        else{
                            b.box(h,V(0,.063,0),V(.71,.11,.739),j%2?straw:binding);
                            b.box(h,V(.054,.067,.377),V(.39,.081,.019),archivePaper);
                        }
                    }
                }
            }
        }
        b.box(V(0,4.378,0),V(5.79,.293,1.561),scroll(2.271,.131,.149));
        b.box(V(0,4.576,0),V(5.91,.171,1.711),teal);
    });
}
const Batch& vault(int lod){
    return cached("records hall"+str(lod),[&](Batch&b){
        // Great hall, main aisle points north. Threshold Z = 55. Twenty-nine metre carved ceiling.
        for(int k:{-1,1}){
            b.box(V(28*k,14.39,7.17),V(1.251,30.29,113),redBlack);
            for(int j=-4;j<=7;j++){
                float z=j*8.283;
                Mat base=T(26.91*k,0,z)*Ry(-k*PI*.5);
                b.put(plane,base*T(0,18.31,0)*S(7.763,17.192,1),windowGlass.texUV(Q(7,8,0,0)).seedAt(368+j).emit(.766));
                for(int q:{0,1}){
                    Mat h=base*T(0,4.83*q,.316);
                    b.add(collection((j+7)%3,lod&&j>=-2&&j<=1&&q==0),h*S(1.371,1,1.021),.653);
                }
                for(int q=0;q<2;q++){
                    Mat a=T(k*(q?19.116:9.532),0,z);
                    b.put(lod?post:pin,a*T(0,12.813,0)*S(.844,26.451,.844),redBlack);
                    b.put(post,a*T(0,.579,0)*S(1.34,1.139,1.34),plinth);
                    b.put(post,a*T(0,1.271,0)*S(1.228,.331,1.228),oxide);
                    b.put(post,a*T(0,2.654,0)*S(.962,2.513,.962),trim(4.241,.993,.176));
                    b.put(post,a*T(0,3.917,0)*S(1.018,.159,1.018),oxide);
                    b.put(post,a*T(0,18.167,0)*S(1.137,2.763,1.137),scroll(4,.847,.34));
                    b.put(post,a*T(0,16.774,0)*S(1.189,.281,1.189),gilt);
                    b.put(post,a*T(0,19.511,0)*S(1.237,.234,1.237),oxide);
                    if(lod&&q==0){
                        b.add(brackets(j<=2?2:1),a*T(0,21.717,0)*S(3.147,3.618,3.411));
                        b.add(brackets(1),a*T(0,20.887,0)*Ry(-k*1.571)*S(2.43,3.37,3.03));
                    }
                    b.box(a,V(.0,11.341,-3.044),V(.937,.573,7.586),oxide);
                    if(j%2&&q==0){
                        b.rod(point(a,V(0,20.36,0)),point(a,V(-4.187*k,20.36,0)),.124,brass,pin);
                        auto m=a*T(-3.187*k,18.74,0);
                        b.add(lampSet(lod&&j<3?1:0,1),m*S(2.713),1.1);
                        invocation(b,m*T(0,-2.463,0),1.639,11.137,k==1?0:1,j+31+k,lod,.411);
                    }else if(q==0){
                        for(int n=0;n<3;n++){
                            auto m=a*T(-1.518*k,5.331+3.117*n,.831);
                            b.add(lampSet(lod&&j<4?1:0,0),m*S(2.094),1.216);
                            b.rod(point(m),point(m,Y*3.3f),.053,brass,pin);
                        }
                    }
                }
                Mat balcony=T(k*15.47,10.997,z);
                b.box(balcony,V(4.097*k,-.747,0),V(15.471,1.492,8.301),umber);
                b.box(balcony,V(-3.568*k,-.763,0),V(.26,.811,8.34),scroll(2.737,.134,.134));
                rails(b,balcony*T(-3.384*k,0,.147)*Ry(PI*.5f)*S(1.68),5.07,lod?1:0);
                b.box(balcony,V(.014,6.371,0),V(6.183,.624,8.31),oxide);
                for(int n:{0,1}){
                    auto q=balcony*T((5.839-4.177*n)*k,1.591,2.713);
                    b.add(lampSet(0,n),q*S(1.187),1.114);
                }
                for(int q:{0,1}){
                    auto a=T(k*(q?7.116:5.844),.003,z+(q?.693:3.637));
                    b.add(stoneLantern(lod&&j<2?1:0,q==0),a*S(q?1.17:1.794),.964);
                }
                if(k==1){
                    b.box(V(0,25.413,z),V(55.49,1.711,1.714),teal);
                    b.box(V(0,24.729,z+.617),V(55.77,.571,.577),trim(14,.116,.217));
                    b.box(V(0,24.11,z),V(56,.426,1.916),oxide);
                    b.box(V(0,24.443,z),V(55.38,.24,1.943),gilt);
                    for(int x=-4;x<=4;x++){
                        b.box(V(x*5.357,27.171,z-4.113),V(5.261,.253,8.061),scroll(1,.896,.297));
                        b.box(V(x*5.357,26.856,z-4.113),V(.17,.46,8.214),oxide);
                    }
                }
            }
            for(int i=-11;i<=16;i++){
                b.box(V(k*4.226,.013,i*3.842),V(.589,.03,3.836),scroll(.5,2,.181));
                b.box(V(k*3.884,.02,i*3.842),V(.043,.026,3.842),gilt);
                b.box(V(k*4.57,.02,i*3.842),V(.043,.026,3.842),gilt);
            }
        }
        // Steps to the luminous disk.
        b.box(V(0,1.649,-18.617),V(44,3.284,15.117),plinth.texUV(Q(11,2,0,0)));
        b.box(V(0,3.289,-18.671),V(45.117,.371,15.873),teal);
        stepped(b,T(0,.034,-4.714),16.441,3.449,6.33,24,lod);
        for(int k:{-1,1}){
            b.beam(V(k*8.043,.17,-4.717),V(k*8.043,3.812,-11.057),.976,.957,tumbled);
            b.beam(V(k*8.043,.716,-4.717),V(k*8.043,4.363,-11.057),.281,.147,smokeGold);
            b.add(guard(k>0,lod?1:0),T(k*11.836,3.526,-15.627)*Ry(k*-.37)*S(k>0?-3.191:3.191,3.191,3.191),.938);
            for(int j=0;j<4;j++){
                float d=j*.25;
                auto q=T(k*8.137,.167+d*3.451,-4.741-d*6.313);
                b.add(stoneLantern(lod),q*S(1.313));
            }
            Mat t=T(k*15,0,-29.131);
            b.box(t,V(0,14.831,0),V(22,30,.877),redBlack);
            for(int j=0;j<6;j++)b.put(post,t*T(j*3.637-8.411,12.481,.391)*S(.466,25.771,.466),patina);
            for(int x:{-1,1})for(int j=0;j<4;j++){
                b.add(collection(j%3,0),t*T(x*4.391,j*5.797,.967)*S(1.369,1.184,1.17),1.07);
            }
        }
        b.box(V(0,12.71,-36.7),V(41,29,3.417),umber);
        b.put(plane,T(0,11.63,-34.639)*S(21.61,29.341,1),windowGlass.texUV(Q(13,11,0,0)).emit(.751));
        plaque(b,T(0,20.931,-16.723)*S(3.07),4,1.171,1);
        b.box(V(0,20.843,-17.397),V(27.76,3.381,1.431),scroll(6,.317,.479));
        b.box(V(0,22.59,-17.341),V(35.718,.663,3.177),teal);
        b.box(V(0,19.117,-17.467),V(34.181,.38,3.161),oxide);
        for(int k:{-1,1}){
            for(int j=0;j<5;j++){
                b.box(V(k*(9.741+j*.681),20.843,-16.64),V(.363,3.44,.811),gilt);
            }
        }
    });
}
inline Mat jadeDisk(){
    return T(0,11.19,-17.049)*S(4.33);
}
inline Mat bench(){
    return T(0,2.232,.711)*S(1.836);
}
void registrar(Show&s,float turning=0,float seal=0,int lod=2){
    auto m=bench();
    s.b.add(writingTable(lod),m);
    auto p=m*T(0,.016,.173);
    s.b.add(folio(lod),p);
    if(turning>0&&turning<1.93)leaves(s,p,turning);
    auto a=m*T(.893-.496*seal,.018+.216*seal,.371)*Ry(.327-.194*seal)*Rz(.27*seal);
    s.b.add(vermilionSeal(1),a);
    for(int k:{-1,1}){
        candle(s,m*T(2.114*k,.617,.174)*S(6.721),1.417*k,1.418,2,0xcc2512);
    }
}
void hallLight(Show&s,float surge=0,int close=0){
    claret(s,.861,1.027+.037*surge);
    s.w.sun=vec4(norm(V(-.466,.351,-.816)),.019);
    s.w.key=Q(.341,.761,1.61,s.w.key.w);
    s.w.haze=Q(.015,.031,.052,.00913);
    s.w.fog=Q(.0179,7.36,.629,2);
    s.w.wind=Q(.764,.131,-.357,171);
    s.w.custom[4]=Q(1.76,close?.663:1.833,0,0);
    cloudBank(s,.0261,.267,1.487,V(.024,.076,.104),1.474);
    s.w.bloom=Q(.21,.08,.29,.169);
    s.lamp(V(-2.47,4.991,1.53),0xffa453,7.127,.747,11.674);
    s.lamp(V(2.17,5.83,-2.426),0x61d9ff,11.431,.843,16.34);
    s.lamp(V(0,11.31,-10.417),0x38b5ff,103.171*(1+.87*surge),3.238,46.98);
    s.lamp(V(.371,6.187,-15.841),0xff8221,43+54*surge,1.97,21.19);
    s.lamp(V(.137,16.873,-4.931),0xffaf4e,89,.711,24.41);
    if(close==1){
        s.lamp(V(.731,3.883,2.764),0xffdc7b,.736,.721,6.44);
    }
    for(int k:{-1,1}){
        for(int i=-1;i<=4;i++){
            float z=8.283*i;
            s.lamp(V(k*7.721,5.483,z),i%2?0xff7214:0xff3d0c,39.137,1.13,18.31);
        }
        for(int i:{0,1}){
            s.lamp(V(k*10.871,13.417,-8.183-i*8.271),i%2?0x52efff:0xff9347,86.773,1.378,23.81);
        }
    }
    s.shadow(V(0,9.13,-3.641),38.117);
    if(!close)polish(s,.019,Slate,2.117,1.263);
    else s.b.box(V(0,-.143,0),V(56,.311,112),row.texUV(Q(23,44,0,0)));
}
void chamber(Show&s,float surge,float turning,float seal,int detail=1,int close=0){
    hallLight(s,surge,close);
    s.b.add(vault(detail));
    oracle(s,jadeDisk(),s.t-231,.571+surge*1.67,detail?2:1,true,0,1,1.491);
    registrar(s,turning,seal,close?2:1);
    for(int k:{-1,1}){
        for(int j=0;j<5;j++){
            auto m=T(k*(7.169+j*1.961),5.271,-11.381-j*1.79);
            float r=1.314+.3534*sin(j*3.483+k);
            lampion(s,m*S(r),1,0,1.17,207+j*k,false);
            s.b.put(post,m*T(0,-1.446,0)*S(.143,1.582,.14),patina);
        }
    }
    embers(s,V(0,10.761,-7.166),V(27.688,24.91,51.317),1741,.0233,1.311,.917+.419*surge,713);
    dustIn(s,V(0,9,4),V(23,21,53),2217,.012,0xffe6b4,.936);
}
void pagesOfWind(Show&s,float moment,int lod=1){
    // One hundred and forty two packets of records and a spiralling wake of dislodged sheets.
    auto center=point(jadeDisk());
    float speed=ss(moment,0,.932);
    Random r(6394);
    int n=lod?844:421;
    for(int i=0;i<n;i++){
        bool bound=i<97;
        float ph=r.range(0,TAU);
        float side=i%2?-1:1;
        float age=moment-r.range(0,2.809);
        float d=r.range(.43,.871);
        float u=sat(age*d*.691f);
        v3 p0=V(side*r.range(4.731,9.6),.262+r.range(.001,.572),r.range(-7.811,27.977));
        float angle=ph+1.741*age+2.019*sq(u);
        float rad=r.range(4.231,10.316);
        float tv=sin(age*r.range(1.37,2.918)+ph);
        float scale=r.range(.539,1.181);
        float rot=r.range(1.31,3.27);
        int type=r.rint(5);
        float energy=r.range(.573,1.541);
        if(age<=0||u>=1)continue;
        float opacity=fade(u,0,.041,.904,1);
        v3 c=V(rad*sinf(angle),10.161+.663*rad*cosf(angle),p0.z*.67-2.91);
        v3 a=center+V(.796*rad*sinf(angle*1.11),.71*rad*cosf(angle*1.11),9.714-4.74*u);
        v3 p=bez(p0,c,a,center,u);
        v3 e=norm(p-s.eye);
        float fade1=ss(len(p-s.eye),.666,2.031);
        float size=scale*opacity*fade1*(1.f-.599f*ss(u,.423,.943));
        if(size<.022)continue;
        Mat m=T(p)*Ry(rot*moment+ph)*Rz(angle)*Rx(.783*tv+u*1.718)*S(size);
        if(bound){
            if(i%2)s.b.add(closedBook(0,type),m,1+u);
            else s.b.add(boundScroll(0,type),m,1+u);
        }else{
            auto sheet=type==1?inked.scale(.849):archivePaper.scale(.794).map(type==2?Ward:Manuscript,.91,.789);
            s.b.put(receipt(1),m*S(.637,.948,.414),sheet.move(1,ph).emit(.191*energy*(1+1.89*u)));
        }
        if(i%4==0){
            s.mote(p,size*.376,lin(0xffb546)*.113f);
        }
    }
    if(lod){
        // Pages rush from the desk on the third beat and curl around the traveller.
        for(int j=0;j<62;j++){
            float age=moment-.0237*j;
            float u=sat(age*.734f);
            float ph=j*2.683;
            if(u<=0||u>=1)continue;
            v3 p0=point(bench(),V(.417*sin(ph),.21,.237+.359*cos(ph)));
            v3 p=bez(p0,V(2.44*sin(ph),5.436,1.14+1.812*sinf(ph)),V(7.87*cos(ph+u*4.6),10.37+4.711*sin(3.31*u+ph),-3.937),center,u);
            float a=fade(u,0,.093,.879,1)*.713*ss(len(p-s.eye),.536,1.94);
            Mat m=T(p)*Rz(u*7.119+sin(ph)*u)*Rx(-1.571+u*1.647)*Ry(u*ph*.393)*S(a);
            s.b.put(receipt(1),m*S(.87,1.21,.617),inked.texUV(Q(.5,1,j%2?.5:0,0)).move(1,.831*j).emit(.241));
        }
    }
}
}
