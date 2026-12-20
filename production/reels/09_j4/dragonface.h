#pragma once
#include "paperdragon.h"
namespace longdeng {
inline Mat orbit(int side){
    return S(side,1,1)*T(.519,.104,.513)*Ry(.65)*Rx(-.127)*Rz(.261);
}
inline const Batch& brow(int lod){
    return cached("paper eyebrow"+str(lod),[&](Batch&b){
        auto sphere=lod==2?sph:ball;
        // Raised socket, eye shadow, cloisonne wave and carved ridges.
        b.put(sphere,T(-.043,0,-.093)*S(.286,.23,.194),oldgold);
        b.put(sphere,T(-.031,.003,-.059)*S(.256,.174,.164),onyx);
        for(int j=0;j<3;j++){
            float scale=j==0?1:j==1?1.16:1.29;
            auto brow=assets.make("lid arch "+str(lod)+":"+str(j),[&](Mesh&m){
                sweep(m,lod==2?79:41,9,[&](float t){
                    float a=t*TAU;
                    return V(scale*.207*cosf(a)+.019,scale*.127*sinf(a)+.017*tanhf(cosf(a)*3),.046-.087*sq(cosf(a))+.011*cos(2*a));
                },[&](float t){return (j==0?.031:j==1?.024:.014)*(.88+.17*sin(t*11));});
            });
            b.put(brow,ident(),j==1?enamel:j==0?lemon:ormolu);
        }
        for(int k=0;k<4;k++){
            Mat m=T(-.011*k,.039*k,-.046*k)*Rz(.067*k);
            taper(b,m,"brow sweep",{V(-.271,.063,-.041),V(-.213,.177,.016),V(-.041,.233,.047),V(.147,.211,.009),
                V(.347,.284,-.127),V(.431,.346,-.327),V(.634,.431,-.481),V(.764,.573,-.931)},
                {.056,.083,.074,.048,.083,.051,.04,.0006},k==0?ormolu:k==1?crimson:k==2?lemon:oldgold,lod);
        }
        taper(b,ident(),"brow flick",{V(-.171,.137,.081),V(-.007,.194,.109),V(.191,.197,.074),V(.314,.264,-.061),V(.427,.437,-.091),V(.481,.653,-.221)},
            {.011,.019,.031,.019,.017,.003},lemon.emit(.957),lod);
        for(int i=0;i<4;i++){
            auto a=T(.016*i,.046*i,-.073*i)*Ry(.317*i);
            auto tip=archedLeaf("brow fire",{V(.011,.204,-.039),V(.274,.261,.017),V(.431,.396,-.066),V(.497,.631,-.347),V(.716,.813,-.41)},
                {.031,.061,.081,.061,.0001},Y,.911,.67,lod);
            b.put(tip,a,i%2?tear:lemon);
        }
        if(lod)for(int j=0;j<14;j++){
            float a=PI*j/13;
            b.put(pearl,T(.239*cosf(a),-.168*sinf(a)-.017,.047-.03*sq(cosf(a)))*S(.011),lemon);
        }
    });
}
inline const Batch& head(int lod){
    return cached("dragon head"+str(lod),[&](Batch&b){
        auto orb=lod==2?sph:ball;
        auto main=latitudes("upper face",{
            Q(-1.017,.131,-.16,.144),Q(-.84,.48,-.391,.371),Q(-.617,.573,-.51,.543),
            Q(-.34,.67,-.531,.591),Q(.013,.653,-.497,.559),Q(.211,.647,-.401,.47),
            Q(.447,.579,-.347,.316),Q(.66,.411,-.237,.236),Q(.816,.334,-.193,.176),Q(1.11,.327,-.151,.161),
            Q(1.347,.459,-.131,.213),Q(1.517,.441,-.114,.274),Q(1.647,.361,-.074,.259),Q(1.718,.071,.064,.211)
        },lod,.861);
        b.put(main,ident(),crimson.emit(.571));
        // Red palate with a dark opening at the hinge.
        auto palate=latitudes("palate",{Q(.161,.347,-.336,-.043),Q(.347,.473,-.346,-.17),Q(.76,.341,-.217,-.137),Q(1.16,.317,-.173,-.11),Q(1.417,.347,-.14,-.07),Q(1.61,.096,-.111,.013)},lod);
        b.put(palate,ident(),liver);
        b.put(orb,T(.0,-.329,.134)*S(.48,.293,.39),ebony);
        for(int k:{-1,1}){
            Mat m=S(k,1,1);
            b.add(prong(lod),m*T(-.03,-.129,-.073)*S(1.097,1.371,1));
            b.add(brow(lod),orbit(k));
            b.put(orb,m*T(.407,-.134,.161)*Ry(.371)*Rz(-.467)*S(.324,.31,.479),crimson);
            // A golden ridge continues from the bridge of the nose to a curled lip.
            for(int q=0;q<3;q++){
                auto lip=m*T(.003*q,-.039*q,.0017*q);
                taper(b,lip,"upper muzzle",{V(.016,-.034,1.697),V(.261,.009,1.659),V(.413,.024,1.524),V(.456,-.043,1.33),V(.381,-.117,1.176),V(.371,-.126,.91),V(.413,-.129,.677),V(.553,-.144,.471),V(.676,-.117,.317),V(.686,-.031,.134),V(.653,.041,.017)},
                    {.047,.063,.057,.053,.038,.031,.034,.061,.066,.043,.003},q==1?carmine:q==0?lemon:ormolu,lod);
            }
            auto nose=m*T(.214,.187,1.53)*Ry(.277)*Rx(-.607)*Rz(.143);
            b.put(orb,nose*S(.251,.158,.217),carmine);
            b.put(orb,nose*T(-.011,.009,.166)*S(.117,.089,.047),ebony);
            b.put(orb,nose*T(-.019,.007,.196)*S(.083,.067,.024),onyx);
            b.put(ringGeo(.22,lod?49:27,10),nose*T(-.013,.003,.18)*Rx(PI*.5)*S(.121,.119,.079),ormolu);
            b.put(ringGeo(.077,lod?46:22,7),nose*T(-.013,.003,.198)*Rx(PI*.5)*S(.094,.116,.063),lemon);
            taper(b,nose,"nostril",{V(-.13,-.06,.131),V(-.156,.036,.113),V(-.113,.093,.116),V(.013,.126,.119),V(.161,.011,.131),V(.217,-.079,.087),V(.36,.017,-.027)},
                {.011,.039,.021,.027,.047,.031,.0017},lemon,lod);
            // Curl beneath the zygomatic plate with a small jade inlay.
            auto cheek=m*T(.598,-.204,.247)*Ry(1.161)*Rx(.47);
            b.put(ringGeo(.147,46,8),cheek*Rx(PI*.5)*S(.167,.12,.111),oldgold);
            b.put(orb,cheek*T(0,0,.049)*S(.127,.097,.067),enamel);
            for(int j=0;j<4;j++){
                float dx=.044*j;
                vector<v3> pts={V(.427,-.049,.701),V(.497,-.061,.561),V(.641,-.137,.451),V(.756,-.114,.264),V(.767,.017,.09),V(.731,.013,-.176)};
                taper(b,m*T(-.014*j,-dx,.0)*Rx(-.137*j),"tear canal",pts,{.011,.036,.039,.037,.023,.001},j==1?enamel:j==3?velvet:lemon,lod);
            }
            tooth(b,m*T(.286,-.146,1.271)*Rz(.117)*Rx(-.246),.416,true,lod);
            tooth(b,m*T(.343,-.193,.761)*Rz(.036)*Rx(.161),.246,true,lod);
            for(int j=0;j<9;j++){
                float z=.451+.081*j;
                float x=.268+.173*sq(1-j*.117);
                float y=-.23+.08*j/9.;
                tooth(b,m*T(x,y,z)*Rx(.21),.121+(.5+.5*sin(4*j))*.04,false,lod);
            }
            for(int j=0;j<3;j++)tooth(b,m*T(.053+.086*j,-.117,1.564-.091*sq(j*.57))*Rx(-.117),.156,false,lod);
            // Armour on the cheeks opens into a paper fan at the ear.
            for(int j=0;j<7;j++){
                float a=j*.584;
                auto d=m*T(.607+.051*sin(a),.37-.121*j,-.093+.171*cos(.67*a))*Ry(-.167)*Rz(-1.34-.139*j)*Rx(-.569);
                b.put(scute(1,lod),d*S(.261,.639,.709),j%3==0?pearlfoil:j%3==2?turquoise:redfoil);
            }
            auto ear=archedLeaf("flying ear",
                {V(.48,.13,-.211),V(.671,.236,-.471),V(.939,.321,-.647),V(1.19,.443,-.817),V(1.26,.551,-1.166)},
                {.031,.181,.237,.131,.001},Y,-.33,.46,lod);
            b.put(ear,m,redfoil);
            b.put(ear,m*T(-.013,.031,.039)*S(1,.79,1),turquoise);
            taper(b,m,"ear fin",{V(.517,.143,-.236),V(.71,.437,-.471),V(1.161,.594,-.731),V(1.26,.551,-1.166)},
                {.067,.051,.037,.001},lemon,lod);
        }
        // Overlapping gold and green plates on the bridge of the nose.
        for(int j=0;j<11;j++){
            float d=j/10.f;
            float z=1.429-1.929*d;
            float h=.116+.427*ss(d,.29,.83)+.097*ss(d,.21,.01);
            auto a=T(0,h,z)*Rx(.287*sinf(4.17*d));
            b.put(scute(j>5?1:0,lod),a*S(.224+.113*d,.297+.111*d,.366+.194*d),j%2?pearlfoil:turquoise);
        }
        b.put(orb,T(0,.196,1.569)*S(.091,.13,.163),ormolu);
        b.put(orb,T(0,.481,.31)*S(.081,.138,.074),lemon);
        b.put(orb,T(0,.491,.367)*S(.059,.11,.046),enamel);
    });
}
inline const Batch& mandible(int lod){
    return cached("dragon jaw"+str(lod),[&](Batch&b){
        b.put(latitudes("chin",{Q(-.41,.237,-.503,-.36),Q(-.073,.417,-.627,-.271),Q(.471,.463,-.66,-.371),Q(.837,.373,-.552,-.339),Q(1.116,.359,-.493,-.254),Q(1.374,.344,-.466,-.237),Q(1.571,.207,-.371,-.196),Q(1.607,.04,-.331,-.211)},lod),S(1),crimson);
        b.put(latitudes("tongue",{Q(.113,.171,-.57,-.361),Q(.637,.312,-.481,-.319),Q(1.011,.26,-.411,-.237),Q(1.347,.167,-.37,-.217),Q(1.461,.04,-.29,-.231)},lod),S(1),liver);
        for(int j:{-1,1}){
            auto m=S(j,1,1);
            for(int i=0;i<3;i++){
                auto loc=m*T(0,-.041*i,0);
                taper(b,loc,"lower lip",{V(.0,-.19,1.568),V(.207,-.173,1.537),V(.327,-.204,1.391),V(.347,-.263,1.187),V(.357,-.319,.913),V(.493,-.364,.53),V(.526,-.331,.171),V(.58,-.369,.011)},
                    {.057,.04,.046,.044,.031,.031,.056,.037},i==1?carmine:i?ormolu:lemon,lod);
            }
            tooth(b,m*T(.306,-.271,1.381)*Rx(PI-.211),.293,true,lod);
            for(int i=0;i<8;i++){
                float d=i/8.f;
                tooth(b,m*T(.397-.091*d,-.361+.117*d,.493+.829*d)*Rx(PI-.23),.093+.037*sin(i*3.71),false,lod);
            }
        }
        for(int i=0;i<9;i++){
            float t=i/8.f;
            b.put(scute(0,lod),T(0,-.386-.243*t,1.417-1.311*t)*Rx(-.174)*Rz(PI)*S(.59,.37,.36),i%3==1?turquoise:pearlfoil);
        }
    });
}
inline Mat chinJoint(float open){return T(0,-.29,.17)*Rx(open)*T(0,.29,-.17);}
inline void pupils(Batch&b,Mat root,int lod,float fire,float turn,float blink){
    for(int j:{-1,1}){
        Mat m=root*orbit(j);
        auto sphere=lod?sph:ball;
        auto eye=m*Ry(-.393+j*turn)*Rx(-.041)*S(.169,.147,.161);
        b.put(sphere,eye,Surface(0xf09a34,.126,.461,1.117*fire).shape(InnerEye).seedAt(j));
        b.put(ball,eye*T(-.14,.213,.967)*S(.087),::fire(0xffffff,2.381));
        b.put(pearl,eye*T(.191,-.09,.971)*S(.031),::fire(0xffde87,5.1));
        if(blink>.011){
            for(int k:{-1,1}){
                auto shell=assets.make("blink shell"+str(lod),[&](Mesh&g){
                    g.sheet(41,24,[](float u,float v){
                        float phi=(u-.5)*2.873;
                        float angle=v*1.173;
                        return V(sinf(phi),cosf(phi)*sinf(angle),cosf(phi)*cosf(angle));
                    });
                });
                auto lid=m*S(.183,.169*k,.181)*Rx(-1.353*(1-blink));
                b.put(shell,lid,enamel);
                auto edge=assets.make("blink rim",[](Mesh&g){
                    tube(g,37,9,[](float u){float a=(u-.5)*2.873;return V(sinf(a),0,cosf(a));},.046);
                });
                b.put(edge,lid,lemon);
                b.put(edge,lid*Rx(-.13),ormolu);
            }
        }
    }
}
}
