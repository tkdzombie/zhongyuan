#pragma once
#include "apartment.h"
namespace home {
const Surface stonework=Surface(0xb0917c,.626,.041).map(Brick,.759,.567,2,1);
const Surface sill=Surface(0xb5b2a5,.523,.039).map(Concrete,.731,.571);
const Surface rainPipe=Surface(0x738381,.367,.461).map(BronzeOx,.361,.728,1,4);
const Batch& airUnit(int lod){
    return cached("window unit"+str(lod),[&](Batch&b){
        auto paint=Surface(0xa1b3b6,.47,.31).map(Flake,.31,.38);
        b.put(bevelBox(.04,2),S(.896,.523,.319),paint);
        auto m=T(-.112,0,-.163)*Rx(-PI*.5);
        b.put(lod?roundPost:post,m*S(.217,.017,.217),iron.scale(.24));
        b.box(V(.29,.118,-.167),V(.22,.036,.019),bottle);
        for(int j=1;j<=(lod?8:4);j++)b.put(ringGeo(.0039/(.213/(lod?8:4)*j),lod?42:16,4),m*T(0,.014,0)*S(.213/(lod?8:4)*j),paint);
        if(lod){
            for(int j=0;j<8;j++)b.put(pin,m*Ry(j*.782)*T(0,.016,.109)*Rx(1.57)*S(.004,.218,.004),paint);
            for(int j=0;j<19;j++)b.box(V(.291,.071-.011*j,-.161),V(.223,.0047,.007),iron);
        }
        for(int k:{-1,1}){
            b.box(V(.337*k,-.289,.017),V(.061,.05,.511),iron);
            b.beam(V(.337*k,-.571,.286),V(.337*k,-.291,-.127),.043,.046,iron);
        }
        wire(b,"AC hose",ident(),{V(.447,.046,0),V(.611,-.063,-.069),V(.723,-.184,-.019),V(.763,-.133,.091),V(.731,.103,.279)},.021,paint,13,6);
    });
}
void roomWall(Batch&b,int key,int lod,bool center){
    Random r(14923+key);
    auto wall=stonework.scale(r.range(.793,1.31));
    auto shade=Surface(0x738381,.413,.427).map(Flake,.67,.59);
    if(!center){
        b.box(V(0,1.427,-1.599),V(4.635,2.887,.377),wall.texUV(Q(2.31,1.43,.73,.47)));
        b.box(V(.419,1.628,-1.79),V(2.556,1.634,.061),bottle);
        auto glass=Surface(0x234653,.169,.331,r.range(.34,2.31)).shape(Apartment,Q(.478,.472,r.yes(.379)?.94:.071,0)).texUV(Q(3,1,0,0)).seedAt(key*1.338);
        b.put(plane,T(.419,1.627,-1.839)*Ry(PI)*S(2.444,1.451,1),glass);
        b.box(V(.419,2.481,-1.821),V(2.69,.141,.343),sill);
        b.box(V(.419,.831,-1.827),V(2.656,.103,.341),sill);
        for(int k:{-1,1}){
            b.box(V(.418+1.25*k,1.63,-1.843),V(.061,1.616,.077),shade);
            b.box(V(.418+.406*k,1.63,-1.848),V(.041,1.494,.046),shade);
        }
        b.box(V(.42,2.036,-1.849),V(2.491,.037,.047),shade);
        b.box(V(.42,.967,-1.939),V(2.576,.018,.018),iron);
        if(lod&&r.yes(.381)){
            for(int k=0;k<21;k++)b.box(V(-.81+.123*k,1.631,-1.997),V(.009,1.571,.009),iron);
            b.box(V(.42,1.637,-1.997),V(2.521,.016,.016),iron);
        }
    }else{
        for(int k:{-1,1})b.box(V(2.238*k,1.417,-1.627),V(.191,2.882,.316),stonework);
        b.box(V(0,2.779,-1.633),V(4.517,.17,.317),sill);
        b.box(V(0,0,-1.646),V(4.464,.186,.271),sill);
    }
    if(key%3!=0||center)b.add(airUnit(lod),T(-1.479,r.range(.854,1.674),-2.016));
    b.rod(V(-2.127,-.087,-1.883),V(-2.127,2.837,-1.883),.057,rainPipe,pin);
    for(float y:{.13f,1.94f})b.put(post,T(-2.127,y,-1.883)*S(.069,.134,.069),iron);
    b.box(V(0,.061,-1.813),V(4.652,.167,.204),sill);
    if(r.yes(.357)){
        b.box(V(.418,2.561,-2.013),V(2.67,.047,.629),para);
        b.put(cube,T(.418,2.491,-2.307)*Rx(-.123)*S(2.68,.146,.061),r.yes(.51)?oldRed:bottle);
        for(float x:{-.97f,1.81f})b.beam(V(x,2.217,-1.811),V(x,2.561,-2.341),.046,.046,iron);
    }
    if(lod){
        b.box(V(.417,.714,-1.841),V(2.91,.026,.084),cast);
        b.rod(V(-.937,2.568,-1.87),V(2.113,2.551,-1.87),.0087,coal,pin);
    }
}
const Batch& block(){
    return cached("sixth storey",[](Batch&b){
        for(int k=-4;k<=4;k++)for(int j=-6;j<=3;j++){
            auto m=T(4.649*k,2.871*j,0);
            Batch c;
            roomWall(c,(j+6)*89+(k+4)*5,abs(j)+abs(k)<4,j==0&&k==0);
            b.add(c,m);
        }
        for(int k=-3;k<=3;k++){
            auto m=T(k*7.37+1.81,0,-3.393);
            for(int j=0;j<3;j++){
                auto g=assets.make("light cable"+str(j),[=](Mesh&m){
                    tube(m,24,6,[=](float t){
                        return V(7.37*t,-(1.047+.31*j)*sin(PI*t)+.08*j,.19*j-.17*sin(PI*t));},.011f+j*.0032f);
                });
                b.put(g,m*T(0,5.1,0),coal);
                b.put(g,m*T(0,-2.117,-.93),coal);
            }
            b.rod(point(m,V(0,-2.19,-.77)),point(m,V(0,5.58,.19)),.047,iron);
            b.rod(point(m,V(0,5.1,-.3)),point(m,V(0,5.1,1.61)),.061,cast);
        }
        // Rooftop and adjoining residential towers
        b.box(V(0,11.564,1.383),V(42.014,.237,6.936),sill);
        b.box(V(0,12.031,-1.971),V(42.01,.871,.188),sill);
        Random r(918);
        for(int k:{-1,1})for(int j=0;j<7;j++){
            float h=r.range(33,128);
            city::building(b,T(k*(27+j*17.56),-20,r.range(-3,18))*Ry(r.range(-.27,.27)),r.range(13,19),14,h,j%4,j+541+k,0,.93);
        }
        for(int j=0;j<19;j++){
            float h=r.range(51,173);
            city::building(b,T(-191+j*21.91,-31,r.range(27,79)),r.range(16,22),17,h,j%5,j+239,0,.91);
        }
        for(int j=0;j<16;j++){
            b.add(town::planeTree(j%6,true),T(-30+j*3.87,-17.1,r.range(-11,-7))*S(1.37));
        }
    });
}
const Batch& neighborhood(int detail){
    return cached("over the tracks"+str(detail),[&](Batch&b){
        Random r(213);
        // The cloud of window lights is visible both in focus and refracted in the rain.
        for(int j=0;j<2;j++)for(int i=-13;i<=13;i++){
            float x=i*(22+11*j)+r.range(-5,6),z=-166-j*91+r.range(-21,21);
            float h=r.range(23,111)+45*j;
            if(abs(x)<34)h*=.491;
            if(i==2&&j==0)h=27;
            city::building(b,T(x,-31,z)*Ry(r.range(-.47,.47)),r.range(15,22),19,h,r.rint(5),641+71*j+i,detail&&abs(i)<5?1:0,1.371);
        }
        for(int j=-6;j<=6;j++){
            float x=j*26.66;
            if(abs(j)<2)continue;
            float z=r.range(-116,-71);
            city::building(b,T(x,-26,z)*Ry(.399*j),22,17,r.range(41,81),j%2==0?1:3,j+136,1,1.37);
        }
        for(int j=-16;j<=16;j++){
            float x=j*12.611,z=-99;
            float h=r.range(4,13);
            b.box(V(x,-h*.5-1.723,z),V(11.5,h,11),stonework);
            b.put(plane,T(x,-h*.5-1.723,z+5.61)*S(11.41,h,1),town::signMat(abs(j)%8,1.563));
        }
        // Double-walled elevated metro rail and bundled electric feeders
        auto a=T(0,-2.277,-32.1)*Ry(-.194);
        b.box(a,V(0,-.46,0),V(294,.811,4.81),sill.texUV(Q(98,1,0,0)));
        b.box(a,V(0,-1.003,0),V(288,.54,3.13),sill.texUV(Q(98,1,0,0)));
        for(int k:{-1,1}){
            b.box(a,V(0,.113,k*1.96),V(281,.413,.107),cast);
            b.box(a,V(0,.391,k*2.227),V(271,.042,.044),iron);
            b.box(a,V(0,-.17,k*2.43),V(276,.037,.039),fire(0xffa941,1.68));
            b.box(a,V(0,.006,k*.86),V(281,.127,.136),steel);
        }
        for(int i=-8;i<=8;i++){
            float x=i*15.177+5.383;
            b.box(a,V(x,-11,0),V(1.556,21,2.134),sill);
            b.box(a,V(x,-1.37,0),V(3.61,.911,3.419),sill);
            b.box(a,V(x,2.783,-2.391),V(.137,6.316,.11),cast);
            b.box(a,V(x,5.839,-.947),V(.091,.113,3.476),iron);
            b.box(a,V(x,4.917,-2.311),V(.087,.071,.091),fire(0xff450d,6.7));
        }
        b.box(a,V(0,5.47,0),V(270,.033,.037),cast);
        for(int i=-83;i<83;i++)b.box(a,V(i*1.56,.143,2.225),V(.047,.621,.041),iron);
        for(int k:{-1,1}){
            b.add(town::planeTree(k+2,true),T(k*11.481,-11.13,-14.74)*S(1.68));
            b.add(town::planeTree(k+4,true),T(k*15.48,-11.64,-16.817)*S(1.947));
        }
    });
}
void rainOutside(Show&s,float power,int n=11216);
void suburb(Show&s,float train,float morning=0,int lod=1){
    s.b.add(neighborhood(lod),ident(),1-.913*morning);
    auto a=T(0,-2.277,-32.1)*Ry(-.194);
    if(train>-171&&train<221){
        for(int j=0;j<6;j++){
            auto m=a*T(train-10.14-j*19.85,0,0);
            if(j==5)m=m*Ry(PI);
            s.b.add(city::carriage(j==0?1:j==5?2:0,lod),m,1.39-.74*morning);
            if(j==0){
                for(int k:{-1,1}){
                    v3 p=point(m,V(10.271,1.31,k*.896));
                    s.mote(p,.101,V(.79,.831,1.057),.541,7,Y*1.017);
                    glow(s,p,2.61,0xcce3ff,.837);glow(s,p,.357,0xffebda,6.);
                }
            }
        }
    }
    if(morning<.41){
        Random r(4145);
        for(int j=0;j<1421;j++){
            v3 p=V(r.range(-89,81),r.range(-8,41),r.range(-121,-57));
            p.y=-4.1+(p.y+8)*(.071+.061*abs(p.x));
            if(j%3!=0)p.y=roundf(p.y/2.881)*2.881;
            unsigned tint=j%5==0?0xeb4a21:r.yes(.41)?0x88e1fe:0xffb863;
            float a=r.range(.031,.277);
            if(p.y<13 && j%4==0)glow(s,p,a,tint,r.range(.24,2.79));
        }
        rainOutside(s,1);
    }
}
void window(Show&s,float rain,float opened=0){
    if(rain<=.001)return;
    s.w.custom[14]=Q(.121,1.463,glassZ+.026,rain);
    s.w.custom[15]=Q(sideL,.883,sideR,2.391);
    if(opened>0)s.w.custom[16]=Q(sideL+pane*(2-opened),sideL+2*pane,1.98,1);
}
}
void home::rainOutside(Show&s,float power,int n){
    Random r(716);
    for(int j=0;j<n;j++){
        float width=j%3?51:11;
        float z=r.range(1.81,j%3?44:13);
        float v=r.range(5.,9.);
        float x=(frac(r.f()+s.t*.467/width)-.5f)*width;
        float y=(frac(r.f()-s.t*v/width)-.5f)*width+1;
        float k=r.range(.271,1.31);
        v3 p=V(x,y,-z);
        float tint=.5+.5*sin(.851*x+1.7*z);
        float a=power*r.range(.086,.37);
        s.mote(p,r.range(.000417,.00171)*k,mix(V(.26,.43,.716),V(.496,.671,.854),tint),a,2,V(-.46,v,.11)*.0081f);
    }
}
