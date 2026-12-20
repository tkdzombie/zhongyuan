#pragma once
#include "city.h"
#include "director.h"

namespace city {
namespace brake {
const Surface steelBlue=Surface(0x818b8c,.273,.809).map(Rust,.223,.494,3,1);
const Surface cast=Surface(0x706d67,.416,.693).map(Rust,.791,1.07,2,1);
const Surface aluminium=Surface(0xc2bdb5,.209,.904).map(Flake,.26,.311,6,2);
const Surface ironBlue=Surface(0x46484a,.437,.531).map(Basalt,.449,.77,1,2);
const Surface contact=Surface(0xa59179,.317,.689).map(Rust,.524,.763,.25,3);
const Surface brassDust=Surface(0xb68d43,.357,.631).map(Rust,.711,.53,1,2);
const Surface chalk=Surface(0xe3c19f,.55,.13,.087).map(Rust,.534,.616);
Geo fastener(){
    return lathe("flanged screw",{U(.46,-.47),U(.813,-.47),U(.986,-.34),U(.986,.417),U(.861,.53),U(.331,.53),U(.21,.49)},6,true,1);
}
const Batch& wheel(){
    return cached("brake rotor",[](Batch&b){
        auto tread=lathe("1:40 coned steel tyre",{U(.397,-.108),U(.483,-.107),U(.499,-.103),U(.501,-.096),U(.501,-.084),U(.481,-.072),U(.468,-.056),U(.465,-.031),U(.462,.047),U(.457,.068),U(.451,.071),U(.387,.071),U(.376,.061),U(.376,.043),U(.361,.031)},137,false,2);
        auto plate=lathe("train wheel",{U(.411,-.07),U(.424,-.018),U(.383,.049),U(.347,.026),U(.322,-.009),U(.317,-.017),U(.297,-.019),U(.224,-.019),U(.178,.014),U(.161,.046),U(.158,.091),U(.144,.126),U(.123,.136),U(.104,.134),U(.09,.121)},123,true,2);
        b.put(tread,ident(),aluminium);
        b.put(plate,ident(),cast);
        for(float r:{.378f,.389f,.412f,.431f,.441f,.447f})b.put(ringGeo(.0026,129,4),T(0,.071,0)*S(r),contact);
        b.put(cylinder,T(0,.061,0)*S(.318,.081,.318),cast);
        b.put(cylinder,T(0,.113,0)*S(.247,.075,.247),steelBlue);
        b.put(cylinder,T(0,.159,0)*S(.184,.059,.184),contact);
        for(float r:{.321f,.271f,.267f,.251f,.227f,.182f})b.put(ringGeo(.017,84,6),T(0,r>.247?.101:.149,0)*S(r),ironBlue);
        for(int j=0;j<12;j++){
            Mat k=Ry(j*TAU/12);
            b.put(fastener(),k*T(.219,.164,.023)*S(.017,.027,.017),aluminium);
            b.put(post,k*T(.286,.103,0)*S(.014,.019,.014),black);
            b.put(post,k*T(.286,.103,.041)*S(.014,.019,.014),black);
            if(j%4==0)b.box(k,V(.415,.072,.05),V(.063,.003,.036),chalk);
        }
        for(int j=0;j<6;j++){
            Mat k=Ry(j*TAU/6);
            b.put(fastener(),k*T(.138,.196,.001)*S(.018,.022,.018),aluminium);
        }
        b.put(cylinder,T(0,.191,0)*S(.089,.032,.089),cast);
        b.put(cylinder,T(0,.209,0)*S(.063,.011,.063),brassDust);
    });
}
const Batch& springs(){
    return cached("twinned primary suspension",[](Batch&b){
        for(int k:{-1,1}){
            b.box(V(k*.575,-.102,.061),V(.292,.106,.315),cast);
            b.box(V(k*.582,.372,.086),V(.382,.081,.291),ironBlue);
            auto coil=assets.make("axle springs",[](Mesh&m){
                tube(m,136,10,[](float q){return circle(q*TAU*7.5,.384*q,.104);},.025);
            });
            b.put(coil,T(k*.579,-.063,.076),steelBlue);
            b.put(roundPost,T(k*.579,.13,.076)*S(.055,.487,.055),black);
            b.beam(V(k*.358,.241,.157),V(k*.431,-.177,.157),.117,.061,cast);
            for(int j=-1;j<=1;j+=2)b.put(fastener(),T(k*.386,j*.164+.02,.226)*Rx(1.51)*S(.022,.025,.022),aluminium);
        }
        auto pipe=assets.make("brake tube",[](Mesh&m){
            tube(m,38,10,[](float q){return V(-.713+q*1.276,.197+.104*sin(q*5.63-.411),.244+.021*cos(13*q));},.024);
        });
        b.put(pipe,ident(),ironBlue);
        b.put(pipe,T(0,.064,.012),cast);
        b.box(V(0,.397,.141),V(1.431,.163,.319),ironBlue);
        b.box(V(0,.365,.29),V(1.41,.039,.073),brassDust);
        for(int j=-4;j<=4;j++)b.put(fastener(),T(.16*j,.426,.307)*Rx(PI*.5)*S(.028,.025,.028),steelBlue);
    });
}
const Batch& railBase(){
    return cached("ballastless slab",[](Batch&b){
        for(int k:{-1,1}){
            float z=2.72+k*.72;
            b.box(V(1,37.327,z),V(101,.039,.156),aluminium);
            b.box(V(1,37.261,z),V(101,.075,.171),contact);
            b.box(V(1,37.114,z),V(101,.042,.243),cast);
            for(int i=-46;i<45;i++){
                float x=i*.82;
                b.box(V(x,37.101,z),V(.261,.056,.437),cast);
                for(int l:{-1,1}){
                    b.put(fastener(),T(x,37.151,z+.178*l)*S(.038,.056,.038),aluminium);
                    b.put(ringGeo(.323,14,5),T(x,37.117,z+.151*l)*Rx(l*-.591)*S(.062),steelBlue);
                }
            }
        }
    });
}
const Batch& observed(){
    return cached("cutaway car",[](Batch&b){
        for(auto& e:carriage(0,1).items)if(e.ob.origin.y>.824&&e.ob.origin.y<4.79)b.items.push_back(e);
        b.box(V(0,.86,0),V(18.74,.312,2.93),cast);
        b.box(V(0,.45,0),V(7.47,.861,2.273),ironBlue);
        b.put(cylinder,T(-1.07,.414,1.21)*Rz(PI*.5)*S(.246,2.801,.246),steelBlue);
        b.box(V(-6.419,.747,0),V(4.044,.331,1.217),cast);
    });
}
inline void wheelSet(Show&s,float x,float t,float speed){
    auto p=V(x,37.345,2.72);
    Mat k=T(p);
    s.b.add(observed(),k);
    for(int j:{-1,1})for(int h:{-1,1}){
        auto bogie=k*T(j*6.36+h*.82,.465,0);
        s.b.put(cylinder,bogie*Rx(PI*.5)*S(.151,1.806,.151),cast);
        for(int l:{-1,1}){
            Mat m=bogie*T(0,0,l*.72)*S(1,1,l);
            s.b.add(wheel(),m*Rz(-speed*t/.465)*Rx(PI*.5));
            s.b.add(springs(),m*T(0,0,.021));
        }
    }
}
inline void spray(Show&s,v3 origin,float t,float speed,float amp,int seed){
    Random r(seed);
    for(int i=0;i<307;i++){
        float a=r.f();
        float age=frac(a+t*r.range(2.5,5.23))*.189;
        v3 v=V(-speed*r.range(.69,1.18),r.range(.39,4.71),r.range(.094,2.41));
        float d=r.range(.00113,.00413);
        float p=r.range(.23,2.56)*(1-age/.189)*amp;
        float y=age*(v.y-age*6.4);
        if(y<0||p<.012)continue;
        v3 x=origin+V(age*v.x,y,age*v.z);
        s.mote(x,d,V(1,.279+.611*r.f()*p*.37,.096)*(p*7.f),1,2,v*r.range(.0007,.0067));
    }
    s.lamp(origin+V(-.083,.073,.141),0xff8833,.087*amp,.109,1.86);
    glow(s,origin+V(0,.014,.103),.171,0xfe710e,.78*amp);
}
}
}
