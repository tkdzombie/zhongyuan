#pragma once
#include "landing.h"
#include "oracle.h"
namespace remembrance {
const v3 portal={0,2.816,0};
const float radius=2.217;
const v3 feet={-.496,.036,2.241};
const v3 platform={0,0,.91};
const float body=.934;
const float ceramic=1.213;
const v3 bowl={.139,1.019,1.817};
const Surface gneiss=Surface(0x747d85,.271,.221).map(Slate,.743,.791,2,2);
const Surface mossGold=Surface(0xe9b669,.347,.691,.031).map(BronzeOx,.416,.576);
const Surface basalt=Surface(0x647581,.341,.311).map(Crag,.811,.921,4,1);
const Surface mercury=Surface(0xace8fb,.28,.746,.156).map(BronzeOx,.277,.45);
const Surface candlelight=fire(0xffb454,2.48);
const Surface twilight=fire(0x70dbe7,1.27);
inline Mat lookingGlass(){return T(portal)*S(radius);}
inline Mat elsewhere(){
    // Keep the house in metres, and rotate the room beyond the aperture as one set.
    return T(.216,2.841,-3.197)*Rx(.483)*Ry(-.243)*S(3.281)*T(0,-.911,.036);
}
Mat grandmother(){return T(feet)*Ry(PI-.291)*S(body);}
inline Mat palm(float reach,float nod){
    v3 p=mix(V(-.241,.799,.107),V(-.327,1.261,.616),reach);
    p+=V(.026*sin(reach*4.1),.017*nod+.026*sin(PI*reach),0);
    return T(p)*Ry(.337-.561*reach)*Rx(.741-.877*reach+.043*nod)*Rz(.182-.24*reach)*S(-.1037,.1037,.1037);
}
inline Mat palmWorld(float reach,float nod){return grandmother()*palm(reach,nod);}
inline Mat paper(float reach,float nod){
    return palmWorld(reach,nod)*S(-1,1,1)*T(-.031,.187,.014)*Ry(-1.97)*S(.927);
}
void keeper(Show&s,float reach,float look,float turn,float nod,int lod,bool crane=true){
    using namespace folk;
    Actor old{Grandmother,lod,163};
    old.lean=.109f+.024f*nod;
    old.yaw=.076-.571*turn;
    old.nod=.013-.373*look+.247*nod;
    old.tilt=-.037+.04*turn;
    old.fingers[0]=true;old.palm[0]=palm(reach,nod);
    old.reach[0]=point(old.palm[0],V(0,0,-.733));
    old.reach[1]=V(.224,.791,.114);
    walk(s,grandmother(),old);
    auto m=palmWorld(reach,nod);
    auto silverBracelet=m*T(0,.011,-.889)*Rx(1.571);
    s.b.put(ringGeo(.083,56,9),silverBracelet*S(.337,.291,.294),mercury);
    s.b.put(ringGeo(.057,56,9),silverBracelet*T(0,.067,0)*S(.336,.347,.296),mercury);
    s.b.put(ball,silverBracelet*T(-.164,0,.263)*S(.073),jade);
    if(crane){
        Mat k=paper(reach,nod);
        float f=.53+.059*sin(3.67*s.t);
        ::crane(s.b,k,f,.07,true,1,.113);
        s.lamp(point(k,Y*.77f),0xffb762,.0031,.032,.713);
    }
}
const Batch& ledge(int lod){
    return cached("ritual stand"+str(lod),[&](Batch&b){
        float h=bowl.y;
        auto g=lathe("low column"+str(lod),
            {U(.189,0),U(.196,.024),U(.196,.071),U(.177,.077),U(.153,.124),U(.117,.146),U(.109,.176),U(.081,.239),U(.076,.317),U(.074,.551),U(.081,.716),U(.111,.779),U(.124,.863),U(.154,.894),U(.182,.94),U(.187,.961),U(.191,.981),U(.197,1.012)},lod>1?112:39,true,3);
        b.put(g,ident(),gneiss);
        auto ring=[&](float r,float y,float step,Surface mat){
            b.put(ringGeo(step/r,lod?81:41,lod?11:6),T(0,y,0)*S(r),mat);
        };
        for(float y:{.149f,.184f,.77f,.8f,.864f,.874f})ring(.119,y,.007,mossGold);
        for(float y:{.922f,.947f,.988f,1.003f})ring(.194,y,.007,mossGold);
        auto band=Surface(0xffe3b1,.315,.64,.113).map(Frieze,.94,.715,5,1).shape(Carving);
        b.put(lod?cylinder:roundPost,T(0,.958,0)*S(.191,.077,.191),band);
        b.put(lod?cylinder:roundPost,T(0,1.013,0)*S(.193,.011,.193),Surface(0x4d524c,.289,.321).map(Stone,.719,.431));
        b.put(lod?cylinder:roundPost,T(0,.543,0)*S(.083,.292,.083),band);
        for(int i=0;i<12;i++){
            auto m=Ry(i*TAU/12);
            b.put(lod>1?ball:pearl,m*T(0,.891,.141)*Rx(.42)*S(.029,.059,.019),mossGold);
            if(lod)b.put(lod>1?ball:pearl,m*T(0,.932,.19)*S(.0071),jade);
        }
        b.add(home::mealBowl(lod),T(0,h,0)*S(ceramic));
    });
}
const Batch& roundStage(int lod){
    return cached("platform of memory"+str(lod),[&](Batch&b){
        auto m=T(platform);
        // A polished surface with inset radial channels.
        b.put(lathe("circular plinth",{U(7.296,-1.139),U(7.277,-.739),U(7.416,-.624),U(7.499,-.621),U(7.457,-.49),U(7.099,-.449),U(7.011,-.209),U(7.317,-.118),U(7.341,-.023),U(7.318,.018)},184,true),m,basalt);
        b.put(cylinder,m*T(0,.018,0)*S(7.123,.033,7.123),gneiss.texUV(Q(5.3,5.3,.1,.17)));
        for(float r:{1.67f,1.74f,3.17f,4.54f,4.67f,4.79f,5.471f,5.547f,6.541f,6.711f,7.13f,7.276f}){
            bool fire=r==4.67f||r==6.711f;
            b.put(ringGeo((fire?.007:.019)/r,137,6),m*T(0,.024,0)*S(r),fire?candlelight:mossGold);
        }
        for(int i=0;i<64;i++){
            auto a=m*Ry(TAU*i/64);
            b.box(a,V(0,.0341,5.047),V(i%8==0?.049:.024,.0027,.31),mossGold);
            b.box(a,V(0,-.197,7.217),V(.077,.424,.141),mossGold);
            if(i%4==0){
                b.put(cylinder,a*T(0,.037,6.134)*S(.243,.007,.243),mossGold.scale(.39));
                b.put(ringGeo(.061,31,6),a*T(0,.04,6.134)*S(.237),mossGold);
            }
        }
        for(int k:{-1,1}){
            auto p=m*T(3.973*k,0,-.931);
            b.put(bevelBox(.034,3),p*T(0,.447,0)*S(1.011,.873,.96),gneiss);
            for(float y:{.131f,.791f,.884f})b.box(p,V(0,y,0),V(1.141,.137,1.09),basalt);
            b.put(sculpt("lion"),p*T(0,.956,0)*Ry(k*-.579)*S(1.633),gneiss.scale(1.53));
            for(int j=0;j<5;j++){
                auto root=m*Ry(k*(.58+j*.516))*T(0,0,6.82);
                if(j==4||j==3)continue;
                b.add(du::stoneLantern(lod),root*S(.731),1.34);
            }
        }
        du::plaque(b,T(0,6.794,.187)*S(.679),3,1.317,1);
    });
}
void endStone(Show&s,float intensity,int lod){
    auto c=point(lookingGlass());
    s.b.add(roundStage(lod));
    s.b.add(ledge(lod),T(bowl.x,0,bowl.z));
    for(int k:{-1,1}){
        for(int j=0;j<=2;j++){
            auto root=T(platform)*Ry(k*(.58+j*.516))*T(0,.973,6.82);
            glow(s,point(root),.717,0xff7333,.391);
        }
    }
    s.lamp(V(-2.73,2.13,2.41),0x55c1ff,1.083,.413,7.67);
    s.lamp(V(2.73,3.01,3.117),0xff8747,1.831,.457,8.51);
}
void houseThrough(Show&s,float power,bool rice=true,int detail=1){
    auto room=elsewhere();
    auto& b=s.b;
    Show house;
    house.t=s.t-220;
    house.defaults();
    home::flat(house,room,0,0);
    home::spread(house,room,detail,10,true,false,true,rice);
    house.b.box(room,V(0,1.293,-1.998),V(6.61,5.363,.034),Surface(0x213536,.41,.014,1.81).texUV(Q(12,9,0,0)).shape(Apartment,Q(.364,.278,.39,0)));
    for(auto &e:house.b.items){
        e.ob.origin.w+=100;
        e.ob.param.z*=power;
        b.items.push_back(e);
    }
    float h=len(dir(room,Y));
    s.lamp(point(room,V(-.536,1.131,.321)),0xffad67,.391*power*h*h,.131*h,2.821*h);
    s.lamp(point(room,V(.191,1.761,.271)),0xffcb87,.53*power*h*h,.216*h,2.087*h);
    s.lamp(point(room,V(.63,1.353,-1.137)),0x68cfff,.59*power*h*h,.206*h,2.167*h);
    for(v3 v:{home::warm,home::cold})s.lamp(point(room,v+Y*.139f),0xff963e,.0313*h*h,.046*h,1.761*h);
}
void mirror(Show&s,float time,float reveal,int lod=1,bool rice=true){
    float g=.316+.137*sin(time*.513);
    if(reveal>.0001){
        s.w.custom[13]=vec4(portal,radius*.993);
        houseThrough(s,.983,rice);
    }
    court::oracle(s,lookingGlass(),time,.453+.273*g+reveal*.116,lod,true,-reveal,.337,.616,false);
    s.lamp(portal+V(-.791,.174,.79),0x82faff,3.437,.721,7.619);
    s.lamp(portal+V(.911,-.513,.614),0xff9441,3.713*(.536+reveal),.757,8.19);
}
}
