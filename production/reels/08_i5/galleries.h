#pragma once
#include "pageant.h"
namespace court {
using namespace du;
using namespace folk;
const Surface blueJade=Surface(0x265153,.316,.47,.049).map(Marble,.598,.72,2,3);
const Surface hotCopper=Surface(0xdc6a25,.247,.723,.518).map(BronzeOx,.571,.743);
const Surface rime=Surface(0x92dadb,.217,.473,.663).map(Stone,.482,1.173);
const Surface firefly=fire(0x47f6ea,1.827);
const Surface blueScreen=Surface(0x17696b,.39,.11,1.912).shape(FrameWindow,Q(.383,.464,.861,0));
const Batch& lacquerBay(int id){
    return cached("nights keep"+str(id),[&](Batch&b){
        // West gate faces across a chasm. Unit bay spans 20 m with the landing at 0 m.
        b.box(V(0,-.873,-2.761),V(20.88,1.71,15.32),plinth);
        b.box(V(0,-.316,5.016),V(20.84,.348,.337),trim(4,.137,.26));
        b.box(V(0,-1.471,5.017),V(20.74,.231,.347),oxide);
        b.box(V(0,-.816,4.999),V(20.11,.933,.297),teal);
        b.box(V(0,6.121,-5.61),V(20.16,12.484,10),umber);
        b.put(plane,T(0,5.916,-.541)*S(20.26,10.886,1),(id%4==2?blueScreen:windowGlass).texUV(Q(19,3,0,0)).seedAt(id*13.71));
        for(int j=0;j<7;j++){
            float x=(j-3)*3.18;
            b.box(V(x,5.15,.811),V(.453,10.6,.494),lacquer);
            if(j%2==0){
                b.box(V(x,-1.898,3.81),V(.699,3.22,1.28),timber);
                b.put(pin,T(x,10.67,3.763)*S(.171,2.071,.171),oxide);
                b.put(pin,T(x,8.773,3.763)*S(.603,1.394,.605),id==1?pallid:wick);
            }
        }
        for(int i=0;i<=2;i++){
            b.box(V(0,1.163+3.707*i,.629),V(20.43,.364,.606),teal);
            b.box(V(0,1.349+3.703*i,.577),V(20.211,.073,.847),gilt);
        }
        b.box(V(0,10.278,.389),V(20.94,1.861,1.021),scroll(2.81,.269,.177));
        b.add(Roof(10.47,4.381,2.461,0,false,.873).all(),T(0,11.181,.049));
        if(id%3==2){
            for(int j:{-1,1}){
                b.put(pin,T(j*9.717,4.66,4.23)*S(.416,16.81,.416),lacquer);
                b.add(stoneLantern(0,false),T(j*6.921,.037,4.386)*S(1.456));
            }
        }else{
            b.box(V(0,1.288,4.347),V(20.961,.217,.216),lacquer);
            b.box(V(0,.429,4.349),V(20.961,.563,.17),trim(6,.17,.194));
        }
    });
}
const Batch& hollowCity(int mode){
    return cached("ringed city of spirits"+str(mode),[&](Batch&b){
        Random r(9428);
        const int bays=32;
        const float radius=101.716;
        for(int i=0;i<bays;i++){
            float a=TAU*i/bays;
            Mat base=Ry(a)*T(0,0,radius)*Ry(PI);
            float hi=r.range(76.67,156.16);
            int floors=int(hi/16)+4;
            b.box(base,V(0,-21,-17.639),V(26,286,13.97),barrage.texUV(Q(2,26,0,0)));
            for(int j=0;j<floors;j++){
                float y=15.187*j-83.76;
                float advance=2.617*sinf((i+2*j)*.617);
                Mat m=base*T(0,y,advance);
                int k=r.rint(7);
                float emit=.544+1.14*powf(r.f(),1.5f);
                if(mode==0&&(i<=6||i>=26))continue;
                if(mode==2&&(i<=7||i>=24))continue;
                b.add(lacquerBay(k),m,emit);
                if(j%4==2&&i%3==1){
                    b.add(hall(0,3),m*T(0,1,6.267)*S(1.03),emit);
                    b.box(m,V(0,-.59,6.394),V(23.341,2.177,8.743),teal);
                    for(int k:{-1,1})invocation(b,m*T(k*8.67,.63,10.917),2.787,18.913,1,476+j*i,0,.79);
                }
            }
            float top=15.187*floors-83.76f;
            if(i%2){
                b.add(pagoda(5+(i%3),0),base*T(0,top,0)*S(1.72),.84);
            }else b.add(hall(0,4,true),base*T(0,top,-1.93)*S(1.83),1.19);
            if(i%3==2)crag(b,base*T(0,-164.18,-46.611)*S(37.762,270+r.range(10,64),42.283),i,0,false,.73);
            for(int k:{-1,1}){
                b.put(pin,base*T(k*9.71,-7.61,5.463)*S(.67,top*2+31,.67),redWood);
                for(int j=-4;j<4;j++){
                    if(j%2==(i%2))continue;
                    float y=j*20.81;
                    b.put(pin,base*T(k*9.71,y,5.463)*S(.867,2.79,.867),scroll(2,.64,.279));
                }
            }
            if(i%4==3){
                b.add(pagoda(7,0),base*T(0,-81.17,18.217)*S(2.93),.84);
                b.box(base,V(0,-100,14.716),V(33,42,38),bluestone);
            }
        }
        for(int j=0;j<10;j++){
            float a=TAU*j/10-.14;
            v3 p=circle(a,0,84.116);
            for(int i=-3;i<=3;i++){
                if(i==0&&mode==2)continue;
                float k=a+.301*i;
                v3 c=circle(k+1.137,26.74*i+6.13,91.41);
                if(j%3==0){
                    v3 d=circle(a,c.y-1.17,93.72);
                    if(len(c-d)>17.1)lightBridge(b,d,c,6.43,21,.876,0,j+4*i+17,i==2);
                }
            }
            if(j%3==1){
                Mat root=T(circle(a,6.7,72.427))*Ry(a+PI);
                b.add(pagoda(6,0),root*S(1.871),.873);
                crag(b,root*T(0,-41.14,0)*S(13.177,41.32,14.19),j,0,true);
                b.box(root,V(0,-.433,0),V(23.21,1.834,23.291),plinth);
                for(int k:{-1,1})b.add(hall(0,4,true),root*T(k*10.856,11.491,1.469)*S(.927));
            }
        }
        if(mode==1){
            for(int j:{-3,-2,-1,1,2,3,4}){
                float a=j*1.414;
                v3 p=circle(a,25.783*j,87.151),q=circle(a+1.9817,25.783*j,87.171);
                flyingPath(b,p,q,1.371,0,j%3==1?2:0);
                lightBridge(b,p+Y*11.83f,q+Y*15.197f,8.37,23,.91);
            }
            for(int i=0;i<20;i++){
                float a=i*TAU/20,radius=r.range(58,91);
                v3 p=circle(a,r.range(119,141),radius),q=circle(a+.07,r.range(-129,-177),radius*.93);
                b.rod(p,q,.291,lead,pin);
                for(int k=0;k<13;k++){
                    auto m=T(mix(p,q,(k+.5)/13.f));
                    b.add(lampSet(0,k%3==1),m*S(1.39),1.12);
                }
            }
        }
    });
}
void deepwell(Show&s,float density=1,float ev=1){
    claret(s,.44*density,ev);
    s.w.key=Q(.678,1.286,1.869,ev);
    s.w.dome=Q(.087,.169,.241,0);
    s.w.soil=Q(.119,.061,.034,0);
    s.w.sun=vec4(norm(V(-.31,.843,-.41)),.037);
    s.w.haze=Q(.017,.052,.079,.004783*density);
    s.w.fog=Q(.00634*density,36.72,.387,-9.18);
    s.w.wind=Q(3.831,.08,-1.381,417);
    cloudBank(s,.02317*density,-32.973,23.127,V(.014,.163,.184),1.319);
    s.w.custom[4]=Q(1.211,3.171,0,0);
    s.w.custom[2].x=.663;
    darkMoon(s,.026,.718,.189,1.13,.136);
    s.w.grade=Q(.961,1.039,1.079,1.024);
}
void cords(Show&s,int n,bool ribbons=true,int skip=0){
    Random r(724);
    for(int j=0;j<n;j++){
        float a=r.range(.073,TAU),rad=r.range(38.16,86.724),width=r.range(1.071,3.61);
        float height=r.range(61.13,141.56),span=r.range(18.93,57.19);
        int k=r.rint(5);
        if(skip&&fabs(cos(a)*rad)<17.4)continue;
        Mat f=at(circle(a,height,rad),a);
        s.b.put(pin,f*T(0,8.71,0)*S(.083,18.832,.083),lead);
        invocation(s.b,f,width,span,k==1?2:k==3?1:0,1930+j,0,.97);
        if(ribbons)silkenTail(s.b,f*Rz(-1.413),width*.237,span*1.863,0xd02112,872+j,0,1.17);
    }
}
inline void lanternWell(Show&s,int count=1106){
    lanternRain(s,V(0,7.486,0),V(159,137,148),count,.897,2.731,1.27);
    embers(s,V(0,14.417,0),V(147,181,157),count*2,.078,4.173,2.956,717,.0936);
}
void rays(Show&s,float power){
    for(int j=0;j<6;j++){
        float a=j*TAU/6;
        v3 p=circle(a,13.47*sinf(j*3.611),66.433);
        s.lamp(p,j%3?0xff4910:0x04fbff,1130*power,4.631,67.11);
    }
    s.lamp(V(-11.81,57.16,-19.133),0x449dff,4762*power,8.33,151);
    s.lamp(V(63.172,77.71,0),0xff8b27,6341*power,7.76,168.16);
}
const Batch& corridor(int lod){
    return cached("corridor"+str(lod),[&](Batch&b){
        // Bracketed arcade with an open side and a deep red lacquer wall.
        b.box(V(0,-.497,-31),V(8.31,.979,152),row.texUV(Q(2,33,0,0)));
        b.box(V(3.859,3.32,-31),V(.57,7.56,151),wall.texUV(Q(44,2,0,0)));
        b.box(V(0,7.338,-31),V(8.61,.53,152),teal.texUV(Q(23,5,0,0)));
        for(int j=-8;j<=20;j++){
            float z=-5.08*j;
            int d=lod&&j>=-1&&j<=10?2:0;
            Mat f=T(0,0,z);
            b.box(f,V(.297,6.89,0),V(8.811,.517,.587),cinder);
            b.box(f,V(0,6.607,.317),V(7.896,.367,.107),scroll(2.13,.183));
            b.box(f,V(0,.003,.017),V(7.31,.012,.024),blackPearl);
            for(int k:{-1,1}){
                Mat q=f*T(k*3.141,0,0);
                b.put(d?roundPost:post,q*T(0,3.266,0)*S(.269,6.581,.269),lacquer);
                b.put(post,q*T(0,.233,0)*S(.394,.47,.394),plinth);
                b.put(post,q*T(0,.667,0)*S(.319,.433,.319),scroll(1.13,.236));
                if(d){
                    b.add(brackets(1),q*T(0,5.421,0)*S(.84));
                    b.put(post,q*T(0,4.773,0)*S(.334,.307,.334),scroll(1.13,.296));
                    b.put(post,q*T(0,4.474,0)*S(.323,.146,.323),oxide);
                    b.put(post,q*T(0,.883,0)*S(.343,.047,.343),gilt);
                }
            }
            Mat m=f*T(3.493,0,2.54)*Ry(-1.571);
            b.put(plane,m*T(0,3.691,.064)*S(4.186,4.001,1),windowGlass.emit(.736).texUV(Q(5,2,0,0)).seedAt(j+4));
            if(d){
                b.add(windowLattice(1),m*T(0,3.793,.137)*S(4.288,4.126,1));
                b.put(plane,m*T(0,1.143,.041)*S(4.393,1.112,1),trim(2,.297,.21));
            }
            b.add(lampSet(d?1:0,j%4==1?1:0),f*T(j%2?-1.481:1.526,5.616,2.413)*S(.983),1.127);
            if(j%3==0)invocation(b,f*T(2.337,6.339,.346),1.211,4.73,j%2?1:0,372+j,1,.317);
            rails(b,f*T(-3.388,0,2.467)*Ry(PI*.5),5.17,d?2:0);
            b.box(f,V(-3.697,-.668,0),V(.941,1.751,5.19),barrage);
            if(j%2==1)b.add(stoneLantern(0,false),f*T(-3.467,0,2.01),1.281);
        }
    });
}
const Batch& skypath(int lod){
    return cached("Skyway"+str(lod),[&](Batch&b){
        b.box(V(0,-.743,0),V(391,1.17,5.19),plinth.texUV(Q(91,3,0,0)));
        for(int k:{-1,1}){
            Mat landing=T(k*89.81,0,0)*Ry(-k*1.571);
            b.box(landing,V(0,-7.736,0),V(26.181,14.614,31.937),barrage.texUV(Q(5,3,0,0)));
            b.box(landing,V(0,-.671,0),V(27.374,.741,32.667),teal);
            b.box(landing,V(0,-1.317,0),V(27.637,.337,32.83),scroll(12,.231,.227));
            for(int sign:{-1,1}){
                b.add(pagoda(5,0),landing*T(9.881*sign,.037,3.371)*S(.873),.94);
                b.box(landing,V(10.417*sign,-42.961,6.827),V(7.194,72.061,10.187),barrage.texUV(Q(2,12,0,0)));
                b.put(pin,landing*T(10.711*sign,-7.142,16.749)*S(.327,15.314,.334),oxide);
                for(int j=0;j<7;j++)b.add(lampSet(0,0),landing*T(9.618*sign,-2.673-j*2.237,17.197)*S(.948),.837);
            }
            b.add(pailou(1,1),landing*T(0,.011,8.229)*S(1.317),.869);
            b.box(V(0,-.823,k*2.716),V(393,1.281,.324),trim(73,.841,.213));
            b.box(V(0,-.259,k*2.471),V(391,.197,.317),gilt);
            b.box(V(0,-.113,k*.83),V(391,.227,.217),darkSilver);
            b.box(V(0,-1.516,k*2.418),V(391,.331,.513),teal);
            b.box(V(0,5.412,k*.644),V(381,.043,.043),lead);
        }
        for(int i=-16;i<=16;i++){
            float x=11.63*i;
            Mat m=T(x,0,0);
            for(int j=-4;j<=4;j++){
                b.box(m,V(1.291*j,-.216,0),V(.227,.208,4.43),ebony);
            }
            for(int k:{-1,1}){
                if(lod)for(int j=-4;j<=4;j++)for(int r:{-1,1}){
                    b.put(pin,m*T(1.291*j,-.107,k*.829+.17*r)*S(.082,.147,.082),oxide);
                    b.box(m,V(1.291*j,-.116,k*.829+.123*r),V(.331,.061,.287),iron);
                }
                Mat q=m*T(0,0,k*2.633);
                b.put(post,q*T(0,-3.161,0)*S(.254,6.481,.254),oxide);
                b.put(post,q*T(0,-1.721,0)*S(.487,1.381,.487),lacquer);
                if(abs(i)%2==0){
                    b.put(post,q*T(0,3.061,0)*S(.104,6.217,.104),lacquer);
                    b.box(q,V(0,5.81,-1.323*k),V(.091,.136,2.68),teal);
                    b.add(lampSet(0,0),q*T(0,4.967,k*.316)*S(.817),2.063);
                    invocation(b,q*T(0,-1.514,.013)*Ry(PI*.5),1.167,8.76,i%4?1:0,749+i+k,lod,.846);
                }
                if(i%3==1)b.put(bladeShape(0),q*T(0,-6.443,0)*Rx(PI)*S(2.431),gilt);
            }
            if(i%3==0) {
                b.box(m,V(0,-3.816,0),V(4.617,5.313,6.339),steepWall);
                b.box(m,V(0,-6.227,0),V(5.21,1.633,7.41),teal);
                auto taper=lathe("way pier",{U(2.517,-161),U(2.17,-8.241),U(3.51,-4.611)},8,true);
                b.put(taper,m,barrage.texUV(Q(4,31,0,0)));
                for(int j=-2;j<=2;j++){
                    b.box(m*T(1.83*j,-4.246+abs(j)*.476,0)*Rz(-j*.436),O,V(1.931,4.76,4.43),lacquer);
                    for(int k:{-1,1})b.add(lampSet(0,0),m*T(1.83*j,-3.376,k*2.336)*S(.731),1.217);
                }
            }
            if(i%6==0){
                b.add(pailou(1,0),m*Ry(1.571)*S(1.19),.846);
            }
        }
    });
}
void ghostTrain(Show&s,float x,float energy=1,int head=2){
    // Same six carriages that cross the river, lit by the other city.
    for(int j=0;j<6;j++){
        Mat car=T(x-10.14-j*19.85,.043,0)*Ry(j==5?PI:0);
        s.b.add(city::carriage(j==0?1:j==5?2:0,j<head?1:0),car,.831*energy);
        if(j>=head)continue;
        s.lamp(point(car,V(-3.46,2.261,1.717)),0x7adbff,5.163*energy,.687,7.419);
        if(j==0){
            for(int k:{-1,1}){
                v3 p=point(car,V(10.36,1.263,k*.913));
                glow(s,p,.863,0xffedc7,1.42*energy);
                glow(s,p,3.461,0xbadfff,.119*energy);
                s.mote(p,.097,V(1,.864,.717)*energy,.37,7,Z*6.67f);
                s.lamp(p+X*1.71f,0xffe9b6,5.163*energy,.461,13.76);
                for(int i=0;i<22;i++){
                    float d=.476+i*.433;
                    s.mote(p+X*d-Y*(.057f*d),d*.131+.276,V(.91,.821,.76)*energy,.034f*(1-i/23.f));
                }
                s.mote(p-X*5.7f,.076,V(1.827,.629,.218)*energy,.219,3,X*11.f);
            }
            s.lamp(point(car,V(2.134,3.116,3.136)),0xff5816,12.716,.891,13.47);
        }
    }
}
}
