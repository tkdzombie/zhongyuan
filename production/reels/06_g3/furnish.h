#pragma once
#include "firstcrop.h"
namespace home {
const Batch& table(){
    return cached("southern elm",[](Batch&b){
        auto edge=bevelBox(.055,4),small=bevelBox(.069,2);
        auto varnish=Surface(0xc18b64,.271,.037).map(Teak,.729,.344);
        auto amber=Surface(0x9e623e,.302,.036).map(Ashwood,.56,.446);
        Random r(616);
        b.put(edge,T(0,.718,0)*S(1.387,.033,.814),darkPine);
        // Mortised panel in a raised frame. Top at 0.747 m.
        for(int k:{-1,1}){
            b.put(edge,T(0,.730,.438*k)*S(1.484,.034,.071),amber.texUV(Q(1.47,.129,.061,.617)));
            b.put(edge,T(k*.711,.730,0)*Ry(1.571)*S(.81,.034,.062),amber.texUV(Q(.87,.131,.06,.678)));
            b.put(edge,T(k*.667,.689,0)*Ry(1.571)*S(.874,.076,.051),oldPine);
            b.put(edge,T(0,.689,k*.396)*S(1.353,.076,.052),oldPine);
            b.put(edge,T(0,.646,k*.397)*S(1.346,.017,.054),brown);
            for(int j:{-1,1}){
                v3 p=V(.64*k,0,.369*j);
                b.put(edge,T(p)*T(0,.352,0)*S(.066,.704,.066),oldPine);
                b.put(small,T(p)*T(0,.046,0)*S(.07,.091,.07),brown);
                b.put(small,T(p)*T(0,.092,0)*S(.069,.009,.069),gilt);
                for(float y:{.667f,.695f})b.put(roundPost,T(p)*T(0,y,.048*j)*Rx(1.571)*S(.003,.017,.003),maple);
                b.put(edge,T(p)*T(-.058*k,.603,0)*Rz(-.85*k)*S(.037,.142,.042),brown);
                b.put(edge,T(p)*T(0,.61,-.05*j)*Rx(.848*j)*S(.037,.144,.042),brown);
            }
        }
        for(int j=0;j<5;j++){
            float y=.737f+r.range(-.00008,.00008);
            b.put(bevelBox(.0061,4),T(0,y,.161*(j-2))*S(1.364,.02,.1607),varnish.texUV(Q(1.21,.178,.05,.161*j)).scale(r.range(.89,1.071)));
        }
        // very fine lower-contrast scratches in the shellac
        for(int i=0;i<157;i++){
            float d=r.range(.003,.023);
            float k=r.range(.00006,.00018);
            auto p=T(r.range(-.661,.661),.74718,r.range(-.411,.411))*Ry(r.range(-1.1,1.4));
            b.put(cube,p*S(d,.00005,k),r.yes(.51)?amber:brown);
        }
        for(int k:{-1,1}){
            for(int j=0;j<3;j++)b.put(cylinder,T((j-1)*.539,.747,.427*k)*S(.0047,.00073,.0047),brown);
        }
    });
}
const Batch& chair(){
    return cached("bentwood dining chair",[](Batch&b){
        auto edge=bevelBox(.057,3);
        auto color=Surface(0x90532e,.281,.029).map(Teak,.761,.317);
        auto bright=Surface(0xb5703e,.281,.049).map(Ashwood,.533,.391);
        auto cane=Surface(0xcd955b,.49,.016).map(Fabric,.672,.438,2,2);
        b.put(edge,T(0,.433,0)*S(.451,.043,.435),color);
        b.put(bevelBox(.112,5),T(0,.451,.008)*S(.371,.014,.33),cane);
        for(int k:{-1,1}){
            b.put(edge,T(0,.393,.173*k)*S(.392,.054,.031),bright);
            b.put(edge,T(k*.177,.393,0)*S(.033,.056,.398),bright);
            b.put(edge,T(0,.146,.182*k)*S(.392,.034,.031),color);
            b.put(edge,T(.184*k,.183,0)*S(.033,.03,.368),color);
            b.put(edge,T(.183*k,.215,.185)*Rz(.02*k)*Rx(-.027)*S(.049,.431,.049),bright);
            b.put(edge,T(.181*k,.225,-.182)*Rz(.014*k)*Rx(.024)*S(.051,.453,.053),color);
            b.put(edge,T(.182*k,.664,-.206)*Rx(-.122)*S(.041,.456,.043),bright);
            for(float y:{.51f,.712f,.84f})b.put(roundPost,T(.181*k,y,-.169-(y-.49)*.127)*Rx(1.571)*S(.0051,.015,.0051),brown);
        }
        auto rail=assets.make("back rail",[](Mesh&m){
            sweep(m,48,16,[](float u){return V((u-.5)*.463,.88+.021*sin(PI*u),-.189-.057*sin(PI*u));},[](float u){return .0163f+.0041f*cosf(u*TAU);},true);
        });
        b.put(rail,ident(),bright);
        b.put(edge,T(0,.816,-.226)*Rx(-.083)*S(.373,.061,.033),color);
        b.put(edge,T(0,.511,-.188)*Rx(-.083)*S(.361,.017,.034),bright);
        for(int j=-2;j<=2;j++){
            float x=.056*j;
            b.put(edge,T(x,.663,-.205)*Rx(-.124)*S(j==0?.042:.016,.292,.022),j?bright:color);
        }
        auto inlay=Surface(0xefba79,.38,.21).map(Ashwood,.64,.341);
        for(int i=0;i<3;i++)b.put(cylinder,T(0,.82,-.206)*Rx(1.571)*S(.0187-.005*i,.002+.002*i,.0187-.005*i),i%2?brown:inlay);
    });
}
void tea(Batch& b,Mat r,int kind){
    auto g=lathe("bamboo tea",{U(.02,0),U(.023,.0011),U(.024,.006),U(.032,.024),U(.037,.06),U(.041,.071),U(.0411,.073),U(.0381,.073),U(.035,.069),U(.029,.032),U(.023,.015),U(.016,.011),U(0,.011)},64,false,3);
    b.put(g,r,kind==0?blueWhite:jade);
    b.put(cylinder,r*T(0,.051,0)*S(.0337,.0017,.0337),Surface(0x7b330f,.082,.317).shape(Ceramic));
    b.put(ringGeo(.014,96,8),r*T(0,.0728,0)*S(.0403),gilt);
}
void fruit(Batch&b,Mat r,int lod){
    Geo saucer=lathe("plate of dates",{U(.041,.0001),U(.047,.0014),U(.051,.0031),U(.113,.023),U(.118,.028),U(.115,.031),U(.106,.029),U(.061,.014),U(.051,.01),U(0,.009)},76,true,3);
    b.put(saucer,r,blueWhite);
    b.put(ringGeo(.0081,91,7),r*T(0,.029,0)*S(.117),Surface(0x0e3661,.211,.17));
    Random rand(7147);
    auto geo=assets.make("zao",[](Mesh&m){
        m.sheet(32,24,[](float u,float v){
            float a=TAU*u,q=PI*(v-.5);
            float x=powf(max(.0001f,cosf(q)),.894);
            float radius=x*(.957-.14*sin(q)+.031*cos(a*11+6*v)+.017*sin(a*19+9*v))+.017*sin(q*21)*x;
            return circle(a,1.23*sin(q)-.113*expf(-sq(x*4)),radius);
        });
    });
    for(int j=0;j<3;j++){
        int count=j==0?11:j==1?7:3;
        for(int i=0;i<count;i++){
            v3 q=circle(i*TAU/count+j*1.37,.034+.025*j,.074-.028*j)+rand.box(V(.007,.007,.007));
            Mat a=r*T(q)*Ry(rand.f()*TAU)*Rz(rand.range(.634,1.411))*S(rand.range(.0147,.0183));
            b.put(lod?geo:ball,a,Surface(rand.yes(.73)?0xab2014:0xe95721,.263,.034).map(Lava,.27,.96).shape(Rice));
            if(lod)b.put(pin,a*T(0,1.141,0)*S(.097,.239,.097),darkPine);
        }
    }
}
const Batch& offering(int lod){
    return cached("first crop"+str(lod),[&](Batch&b){
        b.add(table());
        b.add(chair(),T(.039,0,-.691)*Ry(.0471));
        b.add(chair(),T(.197,0,.79)*Ry(-2.863));
        b.add(snap(),negative());
        b.add(letterSet(),deskNote());
        b.add(mealBowl(lod),T(bowl1));
        b.add(mealBowl(lod>1?1:lod),T(bowl2)*Ry(1.713));
        b.add(twoSticks(),T(bowl1)*T(-.113,0,-.026)*Ry(PI+.063));
        b.add(twoSticks(),T(bowl2)*T(.127,0,.016)*Ry(.014));
        tea(b,T(-.534,.748,.18)*S(.973),1);
        tea(b,T(.289,.748,-.243),0);
        fruit(b,T(.381,.748,.014),lod);
        for(auto center:{warm,cold}){
            b.put(lathe("lacquer candle saucer",{U(.026,.0001),U(.034,.001),U(.059,.014),U(.058,.017),U(.051,.016),U(.033,.01),U(0,.009)},62,true,3),T(center),brown);
            b.put(ringGeo(.014,71,6),T(center+Y*.0161f)*S(.0586),gilt);
            b.put(cylinder,T(center)*T(0,.034,0)*S(.026,.047,.026),Surface(0xc42213,.336,.013).shape(Rice));
        }
    });
}
void spread(Show&s,Mat room,int lod,float served=9,bool eat=true,bool steam=true,bool candles=true,bool last=true,bool below=true){
    s.b.add(offering(lod),room);
    if(eat){
        s.b.add(dinner(lod,1),room*T(bowl1));
        serve(s.b,room*T(bowl1),served,lod,last);
    }
    if(below){
        s.b.add(dinner(lod>1?1:lod,2),room*T(bowl2));
        serve(s.b,room*T(bowl2),10,lod==2?1:0);
    }
    if(steam){
        float a=len(dir(room,Y));
        s.w.steamPower=Q(eat?1.09:0,below?.51:0,.576,0);
        if(eat)s.w.breath[0]=vec4(point(room,crop()),a);
        if(below)s.w.breath[1]=vec4(point(room,crop(bowl2)),a);
        s.w.breath[2]=vec4(point(room,V(.289,.793,-.243)),a*.514);
    }
    for(auto c:{warm,cold}){
        auto m=room*T(c)*T(0,.056,0)*S(1.36);
        if(candles)candle(s,m,c.x*14,1.31,2,0xdd341b);
        else{
            s.b.put(cylinder,m*T(0,.0235,0)*S(.019,.047,.019),Surface(0xba2914,.361,.033).shape(Rice));
            s.b.put(post,m*T(0,.049,0)*Rz(.137)*S(.0009,.009,.0009),coal);
        }
    }
}
}
