#pragma once
#include "oracle.h"
namespace court {
const Surface archivePaper=Surface(0xffdea2,.523,.04,.214).map(Paper,.91,1.184).shape(Rice);
const Surface inked=Surface(0xffe6b9,.547,.036,.177).map(RecordPage,.932,.816).shape(Plume);
const Surface string0=Surface(0xaa2c15,.473,.149,.204).map(Damask,.534,.724).shape(Robe);
const Surface binding=Surface(0x263850,.417,.31,.061).map(Damask,.54,.836,1,2).shape(Robe);
const Surface inkStone=Surface(0x191719,.276,.327,.027).map(Basalt,.654,.783);
const Surface stain=Surface(0xa13111,.483,.106,.173).map(Plaster,.235,.91);
Geo folioCover(int lod){
    return lod?bevelBox(.017,2):cube;
}
const Batch& closedBook(int lod,int type){
    return cached("volumes "+str(lod)+str(type%6),[&](Batch&b){
        // Stab-bound volumes tied on the right. Long edge is parallel to Z.
        Surface col=(type%3==0?binding:type%3==1?Surface(0x664022,.427,.17,.086).map(Teak,.761,.873):ebony);
        b.put(cube,T(0,.056,0)*S(.616,.109,1.018),Surface(0xe4c7a0,.614,.013,.163).map(Paper,.891,.58).shape(VolumePaper,Q(38,0,0,0)));
        b.box(V(.301,.054,0),V(.052,.118,1.026),col);
        for(int j:{0,1})b.put(folioCover(lod),T(0,.117*j,0)*S(.651,.0174,1.05),col);
        b.box(V(.18,.129,-.142),V(.139,.006,.593),archivePaper);
        b.put(plane,T(.18,.134,-.142)*Rx(-PI*.5)*S(.127,.571,1),panel((type+3)%8,.66));
        b.box(V(-.13,.014,.508),V(.293,.079,.026),Surface(0xe9d49c,.539,.029,.136).map(Paper,.746,.851));
        if(lod){
            for(int i=-2;i<=2;i++){
                float z=i*.231;
                b.rod(V(.271,.139,z),V(.336,.139,z),.0041,cord,pin);
                b.rod(V(.336,.139,z),V(.336,-.011,z),.0041,cord,pin);
                b.rod(V(.27,.137,z),V(.27,-.009,z),.0061,oxide,pin);
            }
            b.rod(V(.267,.138,-.506),V(.267,.138,.506),.0034,cord,pin);
            if(type%2){
                b.put(plane,T(-.173,.132,.271)*Rx(-PI*.5)*Rz(-.019)*S(.126,.125,1),Surface(0xefaf72,.39,.349,.314).map(Seal,.953,.7));
            }
        }
    });
}
const Batch& boundScroll(int lod,int type){
    return cached("roll "+str(lod)+str(type%4),[&](Batch&b){
        Surface c=(type%2?archivePaper:woven);
        auto g=lod?roundPost:pin;
        b.put(g,Rz(PI*.5)*S(.087,.861,.087),c);
        b.rod(X*-.511f,X*.511f,.033,wood,g);
        for(int k:{-1,1}){
            b.put(g,T(k*.469,0,0)*Rz(PI*.5)*S(.039,.084,.039),oxide);
            if(lod){
                b.put(post,T(k*.41,0,0)*Rz(PI*.5)*S(.089,.032,.089),trim(1,.431,.19));
                b.put(pearl,T(k*.516,0,0)*S(.03),jade);
            }
        }
        b.put(g,Rz(PI*.5)*S(.091,.088,.091),lacquer);
        if(lod){
            for(int i:{-1,1})b.put(ringGeo(.036,42,6),T(i*.051,0,0)*Rz(PI*.5)*S(.089),cord);
            wire(b,"book cord",ident(),{V(.01,.091,0),V(.057,.117,-.034),V(.108,.126,.013),V(.043,.111,.033),V(.01,.098,0),V(-.027,.149,-.017),V(-.127,.128,-.031),V(-.074,.108,.037),V(.014,.101,0)},.0066,cord,52,6);
        }
    });
}
inline v3 pageFn(float u,float v){
    float side=u*2.-1.;float a=fabsf(side);
    float y=.141+.082*(1.f-exp(-a*9.7))-.043*a+.017*sinf(PI*v)+.004*sinf(11*a-2*v);
    return V(.67*side,y,.547-1.093*v+.008*sin(PI*u));
}
const Batch& folio(int lod){
    return cached("imperial register "+str(lod),[&](Batch&b){
        auto page=assets.make("open register"+str(lod),[&](Mesh&m){
            m.sheet(lod==2?127:49,lod==2?65:14,[&](float u,float v){return pageFn(u,v);});
        });
        for(int k:{-1,1}){
            b.put(folioCover(lod),T(.343*k,.029,0)*Rz(k*.019)*S(.674,.051,1.163),binding);
            b.box(V(.343*k,.09,0),V(.653,.086,1.086),archivePaper);
            for(int j:{-1,1}){
                auto g=assets.make("title edges "+str(k)+str(j),[&](Mesh&m){
                    m.sheet(44,2,[&](float u,float v){
                        return mix(V(k*u*.67,.044,(-j)*.5465),pageFn(.5+.5*k*u,j<0?0:1),v);
                    });
                });
                b.put(g,ident(),Surface(0xdab78f,.547,.054,.187).map(Paper,.887,.739).shape(VolumePaper,Q(46,0,0,0)));
            }
            auto edge=assets.make("foreedge"+str(k),[&](Mesh&m){
                m.sheet(51,2,[&](float u,float v){return mix(V(k*.67,.041,.5465-1.093*u),pageFn(k>0?1:0,u),v);});
            });
            b.put(edge,ident(),Surface(0xdbb984,.563,.039,.177).map(Paper,.897,.851).shape(VolumePaper,Q(41,0,0,0)));
        }
        b.put(page,ident(),inked);
        if(lod==2){
            for(int i=0;i<8;i++){
                b.put(page,T(0,-.0054-i*.006,0)*Ry(.0039*i-.014)*S(1.-.001*i,1,1),archivePaper);
            }
            auto ribbon=assets.make("reading ribbon",[](Mesh&m){
                m.sheet(3,49,[&](float u,float v){
                    float a=ss(v,.831,.972);
                    return V(.013*(u-.5)-.192*ss(v,.62,1),.166+.044*sinf(PI*v)-.173*a,-.537+1.318*v-.067*sinf(a*PI));
                });
            });
            b.put(ribbon,ident(),cord);
        }
    });
}
inline void leaves(Show&s,Mat m,float time,float amount=1){
    // Turning sheets rotate about the spine and progressively unfurl at their tips.
    for(int i=0;i<16;i++){
        float q=(time-.072*i)/.688;
        if(q<0||q>1.09)continue;
        float v=ease(q),swing=PI*(1.0-v);
        Mat p=m*T(0,.156+(i%4)*.003,0)*Rz(swing)*S(.674,.48,1.091);
        auto page=assets.make("turning pages",[](Mesh&m){
            m.sheet(34,24,[](float u,float v){
                return V(u,.119*sin(u*PI)*sin(v*PI),.5-v);
            });
        });
        auto mat=inked.texUV(Q(.5,1,(i%2)*.5,0));
        mat.data=Q(q,amount,0,0);
        s.b.put(page,p,mat.move(12,i*2.314));
    }
}
const Batch& vermilionSeal(int lod){
    return cached("chop"+str(lod),[&](Batch&b){
        b.put(folioCover(1),T(0,.061,0)*S(.231,.117,.231),Surface(0x76a98e,.271,.17,.127).map(Marble,.4,.879).shape(Rice));
        b.box(V(0,.131,0),V(.252,.024,.252),gilt);
        b.put(plane,T(0,.001,0)*Rx(PI*.5)*S(.227,.227,1),Surface(0xab1e0b,.43,.214,.17).map(Seal,.99,1.1));
        b.put(sculpt("lion"),T(.001,.149,-.021)*S(.359),jade);
        for(int k:{-1,1}){
            b.put(ringGeo(.071,34,6),T(0,.193,.118*k)*Rx(1.571)*S(.047),brass);
        }
        return;
    });
}
const Batch& writingTable(int lod){
    return cached("writing desk"+str(lod),[&](Batch&b){
        b.put(lod?bevelBox(.033,3):cube,T(0,-.092,0)*S(5.133,.184,2.47),Surface(0x893527,.273,.212,.091).map(Ashwood,.634,.81,2,1));
        b.box(V(0,-.231,0),V(5.071,.14,2.44),trim(7,.571,.279));
        for(int k:{-1,1}){
            for(int j:{-1,1}){
                Mat m=T(k*2.263,-1.187,j*.938);
                b.box(m,V(0,.471,0),V(.237,1.186,.21),lacquer);
                b.box(m,V(0,.123,0),V(.307,.217,.297),oxide);
                if(lod){
                    b.box(m,V(0,.789,0),V(.289,.171,.293),trim(.391,.641,.18));
                    b.box(m*Rz(-k*.47),V(-.233,.63,0),V(.117,.827,.149),wood);
                    b.box(m,V(k*-.13,.817,0),V(.379,.261,.261),ebony);
                }
            }
            b.box(V(0,-1.017,k*.94),V(4.534,.123,.138),ebony);
            b.box(V(0,-.416,k*1.046),V(4.416,.404,.094),scroll(4,.331,.191));
            b.box(V(k*2.479,.084,0),V(.166,.114,2.43),oxide);
        }
        b.box(V(0,.006,0),V(3.066,.012,1.761),binding);
        for(int k:{-1,1})b.box(V(0,.013,k*.869),V(3.07,.004,.031),scroll(5,.431));
        if(lod){
            for(int i=0;i<4;i++)b.add(closedBook(1,i),T(-1.539,.021+i*.134,-.11)*Ry(.136+.08*sin(i*2.091)));
            b.add(boundScroll(1,1),T(.611,.117,-.94)*Ry(.144));
            b.add(boundScroll(1,0),T(-1.367,.12,.66)*Ry(-.05));
            Mat stone=T(1.018,.054,-.241)*Ry(.211);
            b.put(bevelBox(.151,3),stone*S(.421,.082,.651),inkStone);
            b.put(ball,stone*T(0,.037,-.08)*S(.181,.029,.217),Surface(0x111111,.157,.264));
            b.put(bevelBox(.143,3),stone*T(0,.057,.183)*S(.21,.037,.127),inkStone);
            auto pot=lathe("brush bucket",{U(.149,.007),U(.141,.026),U(.172,.407),U(.183,.466),U(.157,.469),U(.149,.397),U(.132,.053)},36,false,2);
            Mat p=T(1.611,.018,-.367);
            b.put(pot,p,patina);
            for(int i=0;i<4;i++){
                Mat q=p*Ry(2.43*i)*Rx(.169+.097*sin(i));
                b.put(post,q*T(0,.436,0)*S(.023,.861,.023),timber);
                b.put(post,q*T(0,.841,0)*S(.029,.096,.029),gilt);
                auto nib=lathe("brush",{U(.021,0),U(.028,.04),U(.021,.084),U(.002,.149)},19,true,3);
                b.put(nib,q*T(0,.871,0),blackPearl);
            }
            for(int k:{-1,1}){
                b.put(post,T(2.114*k,.056,.174)*S(.184,.106,.184),patina);
                b.put(post,T(2.114*k,.316,.174)*S(.056,.511,.056),brass);
                b.put(roundPost,T(2.114*k,.596,.174)*S(.191,.047,.191),gilt);
            }
        }
    });
}
}
