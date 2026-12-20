#pragma once
#include "souls.h"
#include "naihe.h"
#include "bells.h"
#include "city.h"
#include "capital.h"
namespace court {
using namespace du;
using namespace folk;
const Surface blackPearl=Surface(0x171922,.272,.211,.082).map(Basalt,.394,.827);
const Surface darkSilver=Surface(0x9fadb1,.232,.827,.091).map(Rust,.467,.691,1.87,2.33);
const Surface wash=Surface(0x222421,.573,.151,.027).map(Damask,.693,.96,3,1).shape(Robe);
const Surface moonPaper=Surface(0xfdeac7,.442,.061,.214).map(Paper,.791,.78).shape(Plume);
const Surface plinth=Surface(0x889193,.321,.18,.018).map(Stone,.829,.951,3,1);
const Surface row=Surface(0x666776,.226,.267,.016).map(Pavement,.737,.896,2,3);
const Surface southernGold=Surface(0xf7c586,.267,.819,.197).map(BronzeOx,.39,.89,1.38,2);
inline Surface panel(int id,float energy=.76){
    return Surface(0xffedd3,.418,.576,energy).map(StandardPlate,.973,1.113).texUV(Q(.123,.997,id*.125+.001,.001)).shape(Carving);
}
const Batch& standard(int side,int lod){
    return cached("route board "+str(side)+str(lod),[&](Batch&b){
        int sign=side==1?1:0;
        b.put(lod?post:pin,T(0,1.061,0)*S(.043,3.78,.043),lacquer);
        if(lod){
            for(float h:{-.686f,.371f,.681f,2.181f})b.put(post,T(0,h,0)*S(.055,.111,.055),oxide);
            b.put(bladeShape(0),T(0,2.721,0)*S(.59),oxide);
        }
        Mat m=T(0,1.731,0);
        b.put(lod?bevelBox(.042,2):cube,m*S(.694,1.957,.132),lacquer);
        for(int k:{-1,1}){
            Mat a=m*Ry(k==1?0:PI);
            b.put(plane,a*T(0,0,.072)*S(.678,1.949,1),panel(sign,.641));
            b.box(m,V(.341*k,0,.011),V(.063,2.043,.171),oxide);
            b.box(m,V(0,.979*k,.007),V(.817,.069,.187),gilt);
            if(lod){
                for(int j:{-1,1})b.put(pearl,m*T(.311*k,j*.883,.067)*S(.041),gilt);
                Mat tail=m*T(k*.324,-.972,0);
                invocation(b,tail,.087,.787,2,427+k,lod,.81);
            }
        }
        if(lod){
            for(int k:{-1,1}){
                wire(b,"standard hook"+str(k),m,{V(k*.333,.891,0),V(k*.521,.939,0),V(k*.432,1.087,0),V(k*.279,1.073,0),V(k*.137,1.14,0),V(0,1.182,0)},.036,patina,32,7);
                b.orb(point(m,V(k*.333,1.076,0)),.061,gilt,pearl);
            }
        }
    });
}
const Batch& sedan(int lod){
    return cached("covered palanquin"+str(lod),[&](Batch&b){
        // A lacquered palanquin and the two long bars carried by the procession.
        for(int j:{-1,1}){
            b.rod(V(.764*j,-.053,-3.817),V(.764*j,-.053,3.817),.086,ebony,lod?roundPost:pin);
            for(int k:{-1,1}){
                for(float z:{2.263f,3.679f,1.327f})b.put(post,T(.764*j,-.053,k*z)*Rx(1.571)*S(.094,.233,.094),scroll(1,.18));
                b.orb(V(.764*j,-.053,3.834*k),.107,gilt,pearl);
            }
        }
        b.box(V(0,.111,0),V(2.303,.221,3.294),redWood);
        b.box(V(0,.229,0),V(2.388,.051,3.413),gilt);
        b.box(V(0,.284,0),V(2.214,.067,3.106),umber);
        for(int side:{-1,1})for(int end:{-1,1}){
            Mat m=T(side*.951,.287,end*1.313);
            b.put(lod?post:pin,m*T(0,1.029,0)*S(.079,2.064,.079),lacquer);
            if(lod)for(float h:{.234f,1.703f,1.869f})setFret(b,m*T(0,h,0),.101,.11,lod);
            b.put(post,m*T(0,.241,0)*S(.137,.441,.137),oxide);
            b.add(lampSet(lod,0),m*T(side*.449,1.31,end*.362)*S(.486),1.19);
            if(lod){
                b.rod(point(m,V(.431*side,1.327,.347*end)),point(m,V(.45*side,1.859,.347*end)),.012,oxide);
                Mat sash=m*T(.439*side,.98,.334*end);
                invocation(b,sash,.147,.781,3,91+7*side+end,lod,.53);
            }
        }
        for(int k=0;k<4;k++){
            int main=1-k%2;
            float w=main?1.829:2.606;
            Mat face=Ry(k*PI*.5)*T(0,.286,main?1.323:.959);
            b.box(face,V(0,.373,0),V(w,.749,.113),umber);
            b.box(face,V(0,.426,.066),V(w,.533,.027),scroll(w*.685,.593,.367));
            b.box(face,V(0,1.931,0),V(w+.42,.314,.16),teal);
            b.box(face,V(0,1.873,.083),V(w+.311,.137,.027),trim(w*.423,.317));
            b.box(face,V(0,.784,0),V(w+.114,.052,.177),gilt);
            b.put(plane,face*T(0,1.24,-.041)*S(w,1.149,1),Surface(0x561011,.53,.03,2.57).map(Paper,.391,.76).shape(FrameWindow,Q(.412,.454,1,0)).texUV(Q(3+2*(1-main),1,0,0)));
            if(lod){
                b.add(windowLattice(lod),face*T(0,1.246,.014)*S(w,1.179,1));
                for(int side:{-1,1})invocation(b,face*T((w*.5-.134)*side,1.839,.119),.214,1.791,2,1307+4*k+side,1,.48);
                b.box(face,V(0,2.057,.029),V(w+.328,.083,.191),gilt);
            }
        }
        b.add(Roof(1.691,2.041,.937,lod,true,1.239).all(),T(0,2.317,0),1.29);
        b.put(post,T(0,3.303,0)*S(.324,.184,.324),patina);
        b.put(lod?ball:pearl,T(0,3.511,0)*S(.216,.259,.216),jade);
        b.put(bladeShape(0),T(0,3.673,0)*S(.821),gilt);
    });
}
void cortege(Show&s,float t,int detail=1){
    auto& b=s.b;
    float speed=1.17f;
    // An eight-beat lateral sway. A walking cycle spans two steps.
    float r=t*.897f;
    Mat root=T(0,0,-9.71+speed*t);
    float rise=.033*sinf(r*TAU*2),rock=.021*cosf(r*TAU);
    auto throne=root*T(0,1.526+rise,0)*Rz(rock)*Rx(.013*sinf(r*TAU));
    b.add(sedan(detail),throne);
    Random rng(521);
    for(int k:{-1,1}){
        for(int i:{-1,1}){
            int lod=detail&&i>0?1:0;
            Actor bearer{Mourner,lod,k*i*37+61};
            bearer.walk=.946;bearer.nod=.166;bearer.step=r+(k>0?.5:0);
            bearer.reach[k<0]=V(-k*.203,1.343,.217);
            walk(s,root*T(.994*k,0,i*2.836)*S(1.078),bearer);
            if(detail){
                s.lamp(point(throne,V(k*1.291,1.63,i*1.647)),0xff4c0e,1.261,.186,4.693);
            }
        }
        // Front runners carry the inscribed order boards.
        auto signRoot=root*T(k*1.597,0,6.171)*Ry(-.036*k);
        float bend=sin(r*TAU+k*.5);
        Actor warden{Clerk,detail,313+k};
        warden.step=r+.43*k;warden.walk=.86;warden.nod=.149;warden.lean=.097;
        warden.reach[k>0]=V(k*.336,1.259,.307);
        warden.reach[k<0]=V(k*.186,.959,.317);
        walk(s,signRoot*S(1.127),warden);
        auto m=signRoot*T(.326*k,1.163+.027*bend,.363)*Rz(k*-.127+.045*bend)*Ry(-.11*k)*S(1.12);
        b.add(standard(k,min(detail,1)),m);
        if(detail){
            s.lamp(point(m,V(k*-.467,1.331,1.321)),0xff7026,2.316,.227,4.66);
            s.lamp(point(m,V(k*.487,2.031,-.746)),0x49ddff,2.849,.146,4.87);
        }
        for(int q=0;q<14;q++){
            float z=4.71-2.41*q+rng.range(-.401,.401);
            float x=3.241+rng.range(-.23,.29);
            bool tall=q%3==0;
            int lod=detail&&q<3?1:0;
            int role=tall?Penitent:q%2?Drifter:Widow;
            Actor a{role,lod,83+k+21*q};
            a.step=r+rng.f();a.walk=.846;a.lean=.12;a.nod=.173;a.yaw=-.078*k;
            if(tall)a.reach[k>0]=V(.337*k,1.19,.271);
            else if(q%2)a.light=1;
            else a.umbrella=0;
            a.casts=false;
            Mat place=root*T(k*x,0,z);
            walk(s,place*S(1.076),a);
            if(tall){
                Mat m=place*T(k*.361,1.061,.26)*Rz(-.113*k+.044*cos(a.step*TAU));
                b.put(pin,m*T(0,1.621,0)*S(.041,4.713,.041),patina);
                b.put(bladeShape(0),m*T(0,3.977,0)*S(.553),gilt);
                invocation(b,m*T(0,3.688,.056),.879,2.318,q%2?4:0,804+q+k,lod,.741);
            }
        }
        for(int j=0;j<18;j++){
            float z=-32.72+j*2.785+rng.range(-.86,.439);
            Actor a{j%3==1?Widow:j%3==0?Traveller:Mourner,detail>1&&z>0&&z<14?1:0,j+153+k};
            a.nod=.133;a.lean=.061;
            if(j%5==3)a.umbrella=0;
            if(j%4==0){a.light=0;a.casts=false;}
            walk(s,T(k*5.383,0,z)*Ry(k*-1.4+rng.range(-.37,.59))*S(rng.range(.91,1.119)),a);
        }
    }
}
inline void claret(Show&s,float dense=1,float ev=1){
    fengduAtmosphere(s,dense,ev);s.water=false;
    s.w.haze=Q(.013,.053,.079,.00591*dense);
    s.w.fog=Q(.0151*dense,11.87,.51,2.13);
    s.w.wind=Q(1.419,.027,-1.191,423);
    s.w.custom[4]=Q(1.57,1.84,0,0);
    s.w.sun=vec4(norm(V(.269,.276,-.923)),.0271);
    s.w.key=Q(.467,1.192,1.914,ev);
    s.w.dome=Q(.051,.119,.153,0);
    s.w.soil=Q(.088,.043,.039,0);
    s.w.grade=Q(1.034,.993,1.02,1.043);
    s.w.bloom=Q(.249,.079,.291,.207);
    cloudBank(s,.0197*dense,.74,4.471,V(.027,.091,.112),1.296);
    darkMoon(s,-.046,.407,.181,1.12,.214);
}
const Batch& avenue(int lod){
    return cached("avenue"+str(lod),[&](Batch&b){
        b.box(V(0,-.361,-29),V(29,.731,173),row.texUV(Q(6,48,0,0)));
        for(int k:{-1,1}){
            b.box(V(k*6.462,.103,-29),V(.863,.21,174),cap.texUV(Q(1,47,0,0)));
            b.box(V(k*6.73,.736,-29),V(.16,1.467,174),timber);
            b.box(V(k*5.781,.016,-29),V(.25,.019,174),trim(1,54,.163));
            b.box(V(k*3.217,.016,-29),V(.286,.019,174),patina.texUV(Q(1,412,0,0)));
            for(int j=-4;j<=12;j++){
                float z=-8.264*j-4.123;
                Mat middle=T(k*6.889,0,z);
                Mat root=T(k*8.188,0,z)*Ry(-k*PI*.5);
                int h=lod&&abs(j)<5?1:0;
                b.put(post,middle*T(0,7.461,0)*S(.183,15.074,.183),lacquer);
                b.put(post,middle*T(0,.479,0)*S(.369,.927,.369),plinth);
                b.put(post,middle*T(0,.981,0)*S(.414,.162,.414),goldTrim);
                b.put(pin,middle*T(0,13.266,0)*S(.217,.688,.217),oxide);
                b.put(bladeShape(0),middle*T(0,15.13,0)*S(1.11),gilt);
                b.box(middle,V(0,14.333,.031),V(3.913,.233,.201),teal);
                for(int l:{-1,1}){
                    b.put(post,middle*T(l*1.354,13.63,.006)*S(.034,1.212,.034),oxide);
                    b.add(lampSet(h,l*k<0?0:1),middle*T(l*1.354,12.97,.017)*S(1.341),1.239);
                    invocation(b,middle*T(l*1.354,11.588,.04),1.473,8.461,j%2?1:0,434+(j+5)*17+l+k,h,.874);
                }
                b.add(stoneLantern(h),middle*T(k*-.417,.28,1.73)*S(1.13),.938);
                b.box(root,V(0,.057,-7.198),V(8.27,.521,15.19),barrage);
                b.box(root,V(.017,10.1,-3.173),V(8.259,20.24,4.58),wall.texUV(Q(2,5,0,0)));
                for(int floor=0;floor<3;floor++){
                    float y=.411+floor*6.71;
                    b.box(root,V(.013,y+3.529,-.836),V(8.267,6.687,.372),umber);
                    b.put(plane,root*T(0,y+4.73,-.62)*S(8.23,3.19,1),windowGlass.texUV(Q(8,2,0,0)).seedAt(j*4+floor+k).emit(1.12));
                    b.box(root,V(.012,y+6.313,-.153),V(8.261,.351,1.679),teal);
                    b.add(shop((j+12+floor)%6,h&&floor==0?1:0),root*T(0,y,-1.46)*S(1.79,3.36/(1+(j+12+floor)%6/3),1.51),floor==1?.51:1.016);
                    if((j&1)==0)b.add(hall(0,1),root*T(0,y+6.863,-8.981)*S(1.137),.732);
                }
                if(j%3==0){
                    b.add(pagoda(5+(j+6)%2,0),root*T(3.187,17.736,-15.241)*S(2.651),.618);
                }
            }
        }
        for(int j=-3;j<13;j++){
            float z=-j*8.264;
            if(j%3==2)b.add(pailou(1,lod&&j<6?1:0),T(0,.041,z)*S(1.691),.997);
            if(j%3==1){
                lightBridge(b,V(-8.413,17.849,z),V(8.413,17.849,z+.47),3.781,11,1.077,1,j+41);
                b.box(V(0,24.217,z-3.317),V(33,.681,5.27),bluestone);
                b.add(hall(0,3),T(0,24.38,z-3.317)*S(1.264,.92,1.13),.793);
            }
        }
        b.add(hall(1,0,true),T(0,4.037,-117.681)*S(2.771),1.036);
        stepped(b,T(0,.07,-86.416),36.4,4.31,12,16,1);
    });
}
void torches(Show&s,float z,float g=1){
    for(int k:{-1,1}){
        for(int i=-2;i<=2;i++){
            float pos=8.264*int(z/8.264)+i*8.264;
            s.lamp(V(k*5.46,2.233,pos-2.41),(i+k)%3?0xff5616:0x4cddff,9.76*g,.426,12.84);
            s.lamp(V(k*5.973,10.977,pos-4.1),i%2==0?0xff2806:0x5ce3ff,18.521*g,1.16,14.47);
        }
    }
    s.lamp(V(-.761,7.221,z-18.13),0x3dc4f7,146.487,.681,28);
    s.lamp(V(.386,18.116,z-33.184),0xff5d1b,246.738,3.126,44);
}
}
