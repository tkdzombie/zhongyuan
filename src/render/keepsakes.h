#pragma once
#include "furnish.h"
namespace home {
const Surface peppermint=Surface(0x6ca895,.236,.379).map(Flake,.189,.171);
const Surface ochre=Surface(0xc46527,.312,.091).map(BronzeOx,.28,.351);
const Surface ivory=Surface(0xeddeb5,.271,.079).map(Plaster,.251,.191);
const Surface wall=Surface(0xffeed1,.73,.012).map(Plaster,.767,.74,2,2);
const Surface sea=Surface(0x58a289,.691,.017).map(Plaster,.723,.482);
const Surface bottle=Surface(0x1c5355,.239,.471).map(Flake,.31,.391);
const Surface oldRed=Surface(0xbe2716,.317,.121).map(Flake,.196,.386);
const Surface ceramicGreen=Surface(0x7cc1b6,.181,.177).map(Marble,.184,.241).shape(Ceramic);
const Surface cast=Surface(0x384338,.387,.529).map(Rust,.191,.461);
const Batch& thermos(){
    return cached("insulated flask",[](Batch&b){
        auto edge=bevelBox(.087,2);
        auto body=lathe("hot water bottle",{U(.057,.004),U(.065,.007),U(.067,.012),U(.0671,.039),U(.067,.224),U(.065,.246),U(.061,.253),U(.047,.262),U(.037,.287),U(.037,.311)},56,true,3);
        b.put(body,ident(),oldRed);
        for(float y:{.013f,.026f,.218f,.231f,.239f}){
            b.put(ringGeo(.018,48,7),T(0,y,0)*S(.0671),y>.23f?gilt:steel);
        }
        b.put(cylinder,T(0,.015,0)*S(.068,.03,.068),cast);
        b.put(cylinder,T(0,.287,0)*S(.041,.038,.041),steel);
        b.put(cylinder,T(0,.322,0)*S(.049,.065,.049),oldRed);
        b.put(cylinder,T(0,.292,0)*S(.051,.006,.051),gilt);
        for(int i=0;i<9;i++)b.put(ringGeo(.012,48,7),T(0,.303+.0031*i,0)*S(.049),oldRed);
        b.put(plane,T(0,.141,.06713)*S(.066,.078,1),Surface(0xffd3a4,.31,.361).map(Phoenix,.911,.241));
        wire(b,"flask grip",ident(),{V(.056,.21,0),V(.09,.207,0),V(.107,.19,0),V(.102,.139,0),V(.094,.085,0),V(.061,.071,0)},.0087,oldRed,34,10);
        wire(b,"flask handle",ident(),{V(0,.224,-.066),V(-.043,.184,-.08),V(-.105,.113,-.054),V(-.106,.103,0),V(-.089,.127,.059),V(-.043,.172,.081),V(0,.224,.066)},.0023,steel,32,6);
        for(int k:{-1,1})b.put(ball,T(0,.223,.066*k)*S(.0094),gilt);
    });
}
const Batch& fanStand(){
    return cached("fan stand",[](Batch&b){
        auto edge=bevelBox(.127,3);
        b.put(edge,T(0,.011,0)*S(.237,.021,.206),cast);
        b.put(edge,T(0,.029,0)*S(.236,.031,.193),peppermint);
        b.put(edge,T(0,.051,.04)*S(.18,.017,.067),ivory);
        for(int i=0;i<4;i++){
            auto a=T((i-1.5)*.034,.062,.039)*Rx(.177);
            b.put(edge,a*S(.027,.017,.041),i==0?oldRed:peppermint);
        }
        auto stem=lathe("fan pedestal",{U(.061,0),U(.049,.0211),U(.036,.071),U(.031,.17),U(.026,.211),U(.021,.237)},48,true,3);
        b.put(stem,T(0,.037,-.041)*Rx(-.057),peppermint);
        b.put(ball,T(0,.266,-.052)*S(.043,.047,.041),cast);
        b.put(cylinder,T(0,.287,-.052)*S(.031,.061,.031),peppermint);
        wire(b,"lamp cord",T(0,0,-.05),{V(0,.023,0),V(-.063,.003,-.069),V(-.116,.003,-.037),V(-.24,.011,.017),V(-.37,.003,-.1),V(-.387,-.066,-.272)},.0031,coal);
    });
}
const Batch& grille(){
    return cached("wind cage",[](Batch&b){
        auto motor=lathe("wind motor",{U(.046,-.151),U(.061,-.141),U(.067,-.11),U(.069,-.071),U(.053,-.023),U(.034,.011)},48,true,3);
        b.put(motor,Rx(PI*.5),peppermint);
        b.put(post,T(0,.068,-.093)*S(.009,.024,.009),ivory);
        b.put(post,T(0,.086,-.093)*S(.014,.009,.014),cast);
        b.put(cylinder,T(0,0,.013)*Rx(PI*.5)*S(.023,.053,.023),steel);
        Mat face=Rx(PI*.5);
        for(float v:{-.026f,.041f})b.put(ringGeo(.009,96,6),T(0,0,v)*face*S(.187),cast);
        for(float v:{.051f,.13f,.171f}){
            b.put(ringGeo(.00161/v,96,6),T(0,0,.096-.057*v/.18)*face*S(v),steel);
        }
        auto bar=assets.make("fan guard",[](Mesh&m){
            tube(m,23,6,[](float u){return path({V(.017,0,.095),V(.067,0,.081),V(.157,0,.051),V(.187,0,.031),V(.187,0,-.027),V(.134,0,-.044),V(.056,0,-.044)},u);},.00111);
        });
        for(int i=0;i<69;i++){
            auto m=Rz(i*TAU/69);
            b.put(bar,m,steel);
            if(i%23==0)b.put(cube,m*T(.189,0,.007)*S(.007,.023,.077),cast);
        }
        b.put(cylinder,T(0,0,.094)*face*S(.026,.009,.026),peppermint);
        b.put(ringGeo(.029,56,7),T(0,0,.099)*face*S(.023),gilt);
        b.put(ball,T(0,0,.097)*S(.017,.017,.009),bottle);
    });
}
void fan(Show&s,Mat base,float speed){
    s.b.add(fanStand(),base);
    auto m=base*T(0,.349,-.053)*Ry(-.293+.39*cos(.43*speed))*T(0,0,.065)*Rx(-.093);
    s.b.add(grille(),m);
    Geo blade=assets.make("sea breeze",[](Mesh&b){
        b.sheet(24,37,[](float u,float v){
            float x=.079*(u-.5)*(1.04-cos(4.1*v)),y=.013+.156*v-.07*sq(u-.5)*sq(v);
            float a=.82*v;
            return V(x*cos(a)+y*sin(a),y*cos(a)-x*sin(a),.01+.061*(u-.5)+.021*sin(PI*u)*sin(PI*v));
        });
    });
    for(int k=0;k<3;k++)s.b.put(blade,m*Rz(k*TAU/3-7.13*speed),bottle);
    s.b.put(ball,m*T(0,0,.037)*S(.037,.037,.023),peppermint);
}
const Batch& tableLamp(){
    return cached("green lamp",[](Batch&b){
        b.put(lathe("lamp stand",{U(.062,0),U(.071,.003),U(.074,.008),U(.073,.016),U(.061,.023),U(.039,.029),U(.017,.037),U(.011,.041)},61,true,3),ident(),bottle);
        b.put(ringGeo(.013,68,8),T(0,.012,0)*S(.0738),gilt);
        b.put(cylinder,T(0,.048,0)*S(.013,.027,.013),gilt);
        b.put(cylinder,T(.047,.027,.019)*S(.008,.021,.008),ivory);
        auto bend=[](float t){return bez(V(0,.056,0),V(-.097,.571,-.053),V(.073,.513,.013),V(.084,.449,0),t);};
        auto neck=assets.make("lamp coil",[&](Mesh&m){tube(m,73,13,bend,.0067);});
        b.put(neck,ident(),cast);
        for(int k=0;k<87;k++){
            float t=k/89.f;
            b.put(ringGeo(.133,17,6),T(bend(t))*faceY(bend(t+.001)-bend(t-.001))*S(.0068),gilt.scale(.44));
        }
        auto shade=lathe("desk lamp enamel",{U(.109,-.0431),U(.108,-.036),U(.083,-.011),U(.067,.019),U(.043,.042),U(.024,.053),U(.019,.061),U(.021,.076),U(.018,.081)},61,true,4);
        auto inside=lathe("desk lamp inner",{U(.107,-.043),U(.105,-.037),U(.081,-.011),U(.064,.018),U(.04,.041),U(.023,.052)},61,false,3);
        auto m=T(.109,.386,-.013)*Rz(.477)*Rx(.33);
        b.put(shade,m,peppermint);
        b.put(inside,m,ivory.emit(.93));
        b.put(ringGeo(.017,91,7),m*T(0,-.0431,0)*S(.108),gilt);
        b.put(cylinder,m*T(0,.046,0)*S(.023,.04,.023),steel);
        b.put(ball,m*T(0,-.008,0)*S(.031,.041,.031),fire(0xffdb98,3.677));
        wire(b,"braided line",T(0,0,0),{V(-.041,.014,.013),V(-.083,.003,.021),V(-.134,-.017,-.016),V(-.145,-.071,-.013),V(-.097,-.39,-.017),V(-.116,-.744,-.039),V(-.581,-.745,-.097)},.0038,coal);
    });
}
void ceiling(Batch&b,Mat r,float power){
    b.put(cylinder,r*T(0,.596,0)*S(.069,.049,.069),cast);
    b.put(post,r*T(0,.357,0)*S(.004,.473,.004),coal);
    b.put(roundPost,r*T(0,.116,0)*S(.034,.082,.034),ivory);
    auto cover=lathe("ceiling shade",{U(.167,-.019),U(.172,-.011),U(.163,.013),U(.113,.067),U(.051,.093),U(.031,.106)},81,false,3);
    b.put(cover,r,ivory.emit(.717*power));
    b.put(ringGeo(.011,91,7),r*T(0,-.013,0)*S(.171),gilt);
    b.put(ball,r*T(0,.021,0)*S(.054,.067,.054),fire(0xffda96,4.33*power));
}
const Batch& almanac(){
    return cached("tear-off calendar",[](Batch&b){
        b.put(bevelBox(.046,3),T(0,.016,-.011)*S(.298,.397,.02),oldRed);
        b.put(bevelBox(.013,3),T(0,-.018,.009)*S(.246,.311,.021),ivory);
        Geo leaf=assets.make("almanac corners",[](Mesh&m){
            m.sheet(26,26,[](float u,float v){
                return V((u-.5)*.25,(v-.5)*.317,.0221+.023*powf(u*(1-v),9)+.002*sin(PI*u)*(1-v));});
        });
        b.put(leaf,T(0,-.017,0),Surface(0xffffff,.639,.01,.047).map(DayPage,1,.113));
        b.put(bevelBox(.09,3),T(0,.147,.011)*S(.278,.021,.027),gilt);
        for(int k:{-1,1}){
            b.put(ball,T(.109*k,.147,.024)*S(.0034),cast);
            b.rod(V(k*.083,.19,-.011),V(0,.268,-.011),.0014,brown);
        }
        b.put(cylinder,T(0,.268,-.008)*Rx(1.571)*S(.006,.014,.006),iron);
    });
}
}
