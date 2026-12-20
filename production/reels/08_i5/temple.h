#pragma once
#include "props.h"
namespace du {
// Architecture for the capital of the dead. Widths are measured to the hanging eave.
const Surface lacquer=Surface(0xab3521,.316,.19,.036).map(Flake,.48,.57,1,2);
const Surface umber=Surface(0x5d2419,.41,.18,.018).map(Ashwood,.64,.78,1,3);
const Surface vermilion=Surface(0xc34728,.412,.38,.087).map(Flake,.593,1.03,1,2);
const Surface ink=Surface(0x232538,.34,.42,.014).map(Basalt,.41,.61);
const Surface bluestone=Surface(0x888e96,.369,.26).map(Slate,.75,1.32,4,2);
const Surface brickwork=Surface(0xafa797,.48,.18).map(Masonry,.96,1.16,4,2);
const Surface tumbled=Surface(0xd3ccbd,.451,.139).map(Basalt,.89,1.17);
const Surface gilt=Surface(0xf7c080,.249,.89,.13).map(BronzeOx,.27,.42);
const Surface oxide=Surface(0xb7884f,.34,.749,.048).map(BronzeOx,.49,1.07,2,2);
const Surface teal=Surface(0x28635d,.318,.56,.038).map(BronzeOx,.28,.69,2,2);
const Surface inlay=Surface(0xffdda6,.39,.72,.185).map(Filigree,.98,1.1).shape(Carving);
const Surface keyfret=Surface(0xffcc77,.32,.66,.09).map(Frieze,.89,.87).shape(Carving);
const Surface tile=Surface(0x7498ac,.217,.42,.02).map(RoofTile,.71,1,3,1.5);
const Surface wall=Surface(0x9f2f16,.43,.18,.12).map(Plaster,.68,.83,3,1);
const Surface amber=fire(0xff8b25,2.8),redglow=fire(0xff300a,1.78),ember=fire(0xff7315,1.39);
const Surface wick=Surface(0xff4714,.48,.02,1.94).map(Paper,.46,1).shape(Lantern);
const Surface pallid=Surface(0xffdb9e,.48,.02,1.45).map(Paper,.57,.87).shape(Lantern);
const Surface woven=Surface(0xfacf99,.5,.09,.09).map(Phoenix,.97,1.04).shape(Cloth);
inline Surface trim(float u,float v,float power=.265){return keyfret.texUV(Q(u,v,0,0)).emit(power);}
inline Surface scroll(float u,float v,float power=.32){return inlay.texUV(Q(u,v,0,0)).emit(power);}
inline Surface sign(int id,float power=.85f){
    return Surface(0xfff6ed,.343,.36,power*.71f).map(Inscription,1,1.03).texUV(Q(.834,.1246,.083,.125*id+.00021)).shape(Carving);
}
void plaque(Batch&b,Mat m,int name,float energy=1,int lod=1){
    // 4 x 1 plaque, baked lettering from the same hand as the letter home.
    b.box(m,O,V(4.12,1.13,.13),umber);
    for(int i:{-1,1}){
        b.box(m,V(i*2.034,0,.053),V(.086,1.23,.13),gilt);
        b.box(m,V(0,i*.55,.053),V(4.32,.097,.13),gilt);
        if(lod>0){
            b.box(m,V(0,i*.623,0),V(4.48,.067,.13),ink);
            b.box(m,V(0,i*.628,.081),V(4.42,.025,.029),brass);
            b.box(m,V(i*1.94,0,.079),V(.087,1.026,.03),trim(.058,.69));
            for(int j:{-1,1}){
                b.put(ball,m*T(i*1.993,.502*j,.13)*S(.089,.089,.047),gold);
                b.put(cube,m*T(i*1.91,.423*j,.103)*Rz(PI*.25)*S(.125,.125,.047),brass);
            }
        }
    }
    b.put(plane,m*T(0,0,.08)*S(3.989,.998,1),sign(name,energy));
}
const Batch& lampSet(int lod,int style){
    return cached("dong"+str(lod)+"s"+str(style),[&](Batch&b){
        Surface c=style==1?pallid:style==2?wick.hue(V(.13,1.2,6.2)):wick;
        bool tall=style==1||style==3;
        if(!lod){b.put(pin,S(.37,tall?1.12:.72,.37),c);return;}
        int n=lod>=2?56:14;
        auto g=lathe("longlamp"+str(lod)+"t"+str(tall),tall?
          vector<v2>{U(.24,-.62),U(.307,-.57),U(.319,-.49),U(.32,.49),U(.307,.57),U(.24,.62)}:
          vector<v2>{U(.2,-.36),U(.337,-.324),U(.415,-.238),U(.449,-.125),U(.46,0),U(.449,.125),U(.415,.238),U(.337,.324),U(.2,.36)},n,true,lod>=2?3:1);
        b.put(g,ident(),c);
        float h=tall?.625:.36,rad=tall?.24:.196;
        for(int j:{-1,1}){
            b.put(lod>=2?roundPost:pin,T(0,h*j,0)*S(rad+.018,.113,rad+.018),lod>=2?scroll(1.23,.1):brass);
            if(lod>=2){
                b.hoop(Y*(h*j+.053),rad+.024,.037,gold,48);
                b.hoop(Y*(h*j-.053),rad+.024,.037,gold,48);
            }
        }
        b.rod(V(0,-h,0),V(0,-h-.16,0),.031,brass,pin);
        b.rod(V(0,h,0),V(0,h+.61,0),.013,brass,pin);
        if(lod>=2){
            auto ribs=assets.make("gold ribs"+str(tall),[&](Mesh&m){
                for(int i=0;i<16;i++){
                    float a=TAU*i/16;
                    tube(m,28,5,[&](float t){
                        float f=2*t-1;
                        return circle(a,f*h,(tall?.32f-.067f*powf(f,16.f):.463f-.113f*sq(f)-.14f*powf(f,8.f))+.002f);
                    },.0042f);
                }
            });
            b.put(ribs,ident(),brass.emit(.36));
            b.put(ball,T(0,-h-.129,0)*S(.049,.084,.049),gilt.emit(.4));
            b.put(ball,T(0,-h-.219,0)*S(.043),jade);
            auto tassel=assets.make("tassel",[](Mesh&m){Random r(79);for(int i=0;i<46;i++){
                float t=i*TAU/46.f,z=r.range(.5,1),h=r.range(.34,.46);
                tube(m,6,4,[&](float u){return circle(t+.3*sin(u*6+i),-h*u,.016+.07*u*z)+X*(.04f*sq(u));},.007f);
            }});
            b.put(tassel,T(0,-h-.24,0),Surface(0xdd2514,.49,.12,.214).move(4,2.7));
        }else b.rod(-Y*(h+.13f),-Y*(h+.47f),.05,lacquer,pin);
    });
}
void lampion(Show&s,Mat m,int lod=2,int style=0,float energy=1,int seed=394,bool bulb=true){
    float t=s.t+seed*.271f;
    Mat root=m*Rz(.074*sin(t*2.04))*Rx(.05*cos(t*1.83));
    float mag=energy*flutter(t,seed);
    s.b.add(lampSet(lod,style),root,mag);
    v3 p=point(root);float r=len(dir(root,Y));
    glow(s,p,r*1.11f,style==1?0xffd893:0xff3004,.24*mag);
    glow(s,p,r*2.58f,style==1?0xffbc72:0xff2804,.096*mag);
    if(bulb)s.lamp(p,style==1?0xffbd74:0xff4812,4.33*r*r*mag,r*.41,r*5.9);
}
struct Roof {
    float w,d,h,k,rise;
    int lod;
    string key;
    Roof(float W,float D,float H,int L,bool peak=false,float curve=1):
        w(W),d(D),h(H),k(peak?W/D:.739),rise(D*.294*curve),lod(L){
        key="roof"+to_string(w)+"_"+to_string(d)+"c"+to_string(curve)+"h"+to_string(h)+str(lod)+str(peak);
    }
    v3 coord(int side,float u,float v)const{
        float a=u*2.f-1;
        float z=(1-v)*d,x=max(.0001f,w-v*d*k);
        float q=side?d:min(w,d*1.123f);
        float r=(1.f-fabsf(a))*(side?1.f:w/q);
        float y=h*v*(.301f+.699f*v)+rise*powf(sat(1.f-r*.775f),3.25f)*powf(1-v,2.64f);
        return side?V(x,y,-a*z):V(a*x,y,z);
    }
    void build(Batch&b)const{
        int n=lod==3?64:lod==2?36:lod?16:8;
        int t=lod>=2?13:lod?5:3;
        for(int side=0;side<2;side++){
            string name=key+str(side);
            auto surf=assets.make(name+"/top",[&](Mesh&m){
                m.sheet(n,t,[&](float u,float v){return coord(side,u,.99986f*v);},(side?d:w)*.37,d*.24);
            });
            auto fascia=assets.make(name+"/frieze",[&](Mesh&m){
                m.sheet(n,1,[&](float u,float v){
                    return coord(side,u,0)-Y*((1.02f-v)*d*.066f);
                },(side?d:w)/d*2.04,.151);
            });
            auto line=assets.make(name+"/edge",[&](Mesh&m){
                int seg=lod>=2?8:4;
                tube(m,n,seg,[&](float u){return coord(side,u,0)-Y*(.061f*d);},.0114*d);
                if(lod>=1)tube(m,n,seg,[&](float u){return coord(side,u,0)-Y*(.004f*d);},.0096*d);
            });
            Geo joint=nullptr,drops=nullptr,tiles=nullptr,under=nullptr,ornament=nullptr;
            if(lod>=1){
                joint=assets.make(name+"/joint",[&](Mesh&m){
                    for(int k=0;k<=(side?0:1);k++){
                        tube(m,t,lod>=2?10:5,[&](float v){return coord(side,k,.999f*v)+Y*(d*.027f);},.028f*d);
                    }
                });
            }
            if(lod>=2){
                under=assets.make(name+"/under",[&](Mesh&m){
                    m.sheet(n,6,[&](float u,float v){
                        return coord(side,u,.47f*v)-Y*(.062*d+.122*d*v);
                    },(side?d:w)/d*2.8,.57);
                });
                int count=int((side?d:w)*(lod==3?8.6f:5.2f))+1;
                auto rib=[&](float u,float v){
                    // Parallel field tiles stop where they reach the hips.
                    float f=side?sat((.5f-fabsf(u-.5f))*2.f):sat((.5f-fabsf(u-.5f))*w*2/(d*k));
                    float k1=v*f;
                    float u1=.5f+(u-.5f)*(side?1.f/max(.0001f,1.f-k1):w/(w-k1*d*k));
                    return coord(side,u1,k1)+Y*(.008f*d);
                };
                tiles=assets.make(name+"/tiles",[&](Mesh&m){
                    for(int j=0;j<count;j++){
                        float u=(j+.5f)/count;
                        tube(m,lod==3?17:8,lod==3?8:5,[&](float v){return rib(u,v*.999);},d*(lod==3?.0087:.0129));
                    }
                });
                drops=assets.make(name+"/ends",[&](Mesh&m){
                    for(int j=0;j<count;j++){
                        float u=(j+.5f)/count;
                        v3 a=coord(side,u,0),z=side?X:Z;
                        float rad=d*(lod==3?.012f:.016f);
                        m.append(*(lod==3?post:pin),T(a)*faceY(z)*S(rad,rad*1.39f,rad));
                        if(lod==3)m.append(*pearl,T(a+z*rad*.67f)*S(rad*.685f));
                    }
                });
                ornament=assets.make(name+"/corner",[&](Mesh&m){
                    for(int k=0;k<2;k++){
                        v3 a=coord(side,k,0)-Y*d*.064f;
                        v3 inward=coord(side,k?.81:.19,.25);
                        float l=d*.066;
                        inward=norm(inward-a);
                        for(int j=-2;j<=2;j++)tube(m,12,5,[&](float t){
                            return a-inward*(l*t)+Y*(t*t*l*(.33f+abs(j)*.083f))+(side?Z:X)*(j*l*t*.089f);
                        },d*.0057f);
                    }
                });
            }
            for(int j:{0,1}){
                Mat a=Ry(j*PI);
                b.put(surf,a,tile);
                b.put(fascia,a,lod?scroll(1,1,.256):vermilion);
                b.put(line,a,gilt.emit(.33));
                if(joint&&!side)b.put(joint,a,oxide.emit(.28));
                if(lod>=2){
                    b.put(tiles,a,Surface(0x52747e,.26,.66,.085).map(BronzeOx,.41,.49));
                    b.put(drops,a,gilt.emit(.39));
                    b.put(under,a,scroll(1,1,.22));
                    if(!side)b.put(ornament,a,gilt);
                }
            }
        }
        float len=max(0.f,w-d*k);
        if(len>.02){
            b.box(Y*(h+.027f*d),V(len*2.19f,.109*d,.079*d),lod?scroll(len/d*1.25,.087):brass);
            b.box(Y*(h+.087f*d),V(len*2.21f,.017*d,.093*d),gilt.emit(.29));
            if(lod>0){
                for(int k:{-1,1}){
                    Mat m=T(k*len,h,0)*S(k*d,d,d);
                    // Chiwen standing on the ends of the ridge with hooked tails.
                    auto finial=assets.make("chiwei"+str(lod),[&](Mesh&o){
                        sweep(o,lod>=2?38:10,lod>=2?14:6,[&](float v){
                            return bez(V(-.088,.04,0),V(.18,.009,0),V(.07,.222,0),V(.175,.318,0),v);
                        },[&](float v){return .004f+.069f*(1-v)+.011f*sinf(v*PI*1.6f)+.0065f*sinf(v*PI*17)*sinf(v*PI);},true);
                        if(lod>=2){
                            for(int j=0;j<5;j++){
                                tube(o,21,6,[&](float v){
                                    return bez(V(-.094,.053,j*.0045),V(-.12,.153,0),V(.064,.113,0),V(.027+j*.026,.197+j*.016,0),v);
                                },.0089);
                            }
                        }
                    });
                    b.put(finial,m,Surface(0xce9550,.29,.68,.274).map(BronzeOx,.31,.47));
                    if(lod>=2){
                        b.put(sculpt("lion"),m*T(-.035,.011,0)*Ry(-PI*.5)*S(.17),gilt);
                        for(int i=1;i<=6;i++){
                            float u=.075f+i*.092f;
                            for(int z:{-1,1}){
                                v3 p=coord(0,k>0?1:0,u);p.z*=z;
                                Mat s=T(p+Y*(d*.054f))*Ry((z>0?0:PI)+k*.67*z)*S(d*(.096f-.0043f*i));
                                if(lod>=3)b.put(sculpt("lion"),s,gilt);
                                else b.put(pearl,s*T(0,.29,0)*S(.29,.66,.41),gilt);
                            }
                        }
                    }
                }
            }
        }else{
            auto spire=lathe("chata"+str(lod),{U(.101,0),U(.1,.058),U(.051,.089),U(.079,.136),U(.079,.18),U(.021,.263),U(.031,.31),U(.001,.538)},lod>=2?32:8,true);
            b.put(spire,T(0,h,0)*S(d),gilt.emit(.37));
            if(lod)for(int j=0;j<4;j++)b.put(lod>1?post:pin,T(0,h+d*(.21+j*.055),0)*S(.092*d/(1+j*.15),.023*d,.092*d/(1+j*.15)),oxide);
        }
    }
    const Batch& all()const{return cached(key,[&](Batch&b){build(b);});}
};
// The bracket sets open up toward the eaves and sit on the head of each column.
const Batch& brackets(int lod){
    return cached("dougong"+str(lod),[&](Batch& b){
        if(lod==1){
            b.box(V(0,.336,.14),V(.78,.61,.73),teal);
            b.box(V(0,.741,.33),V(1.7,.235,1.26),vermilion);
            b.box(V(0,.919,.36),V(2,.162,1.48),gilt);
        }else{
            b.box(V(0,.123,0),V(.617,.246,.625),vermilion);
            b.box(V(0,.217,0),V(.696,.057,.68),gilt);
            Mat lm=T(.0,.0,.0);
            for(int k=0;k<3;k++){
                bool z=k&1;
                float span=1.16+k*.56f;
                auto arch=assets.make("gong"+str(k),[&](Mesh &m){
                    for(v3 n:{Z,-Z,X,-X,Y,-Y}){
                        v3 x=norm(cross(fabsf(n.y)>.9f?Z:Y,n)),y=cross(n,x);
                        m.sheet(x.x!=0?24:1,y.x!=0?24:1,[&](float u,float v){
                            v3 q=(n+x*(2.f*u-1.f)+y*(2.f*v-1.f))*.5f;
                            return V(q.x*span,q.y*.152f+.126f*powf(fabsf(q.x)*2,2.8f),q.z*.228f);
                        },1,.18);
                    }
                });
                Mat a=lm*T(0,.294+.252*k,.262*k)*Ry(z?PI/2:0);
                b.put(arch,a,k==2?scroll(1,1,.26):k==1?vermilion:teal);
                for(int j:{-1,1}){
                    b.box(a,V(j*span*.392,.169,0),V(.294,.155,.343),j==1?lacquer:teal);
                    b.box(a,V(j*span*.392,.246,0),V(.352,.047,.371),gilt);
                    b.put(pin,a*T(j*span*.392,.17,.181)*Rx(PI/2)*S(.051,.091,.051),gilt.emit(.39));
                }
                if(lod>=3){
                    b.box(a,V(0,.079,0),V(span*.714,.038,.27),brass);
                    b.box(a,V(0,.15,0),V(.226,.286,.31),jade);
                }
            }
            for(int j:{-1,0,1}){
                b.box(T(j*.317,.686,.355)*Rx(-.23),O,V(.148,.178,1.863),j?umber:vermilion);
                b.box(T(j*.317,.686,.355)*Rx(-.23),V(0,0,.95),V(.138,.166,.049),gilt.emit(.56));
            }
        }
    });
}
const Batch& balustrade(int n,int lod,bool stone=false){
    // One-metre-high guard rail, two metre bays, centred on local X.
    return cached("balus"+str(n)+"L"+str(lod)+str(stone),[&](Batch&b){
        Surface rail=stone?granite:vermilion;
        Surface trimCol=stone?bluestone:gilt;
        for(int j:{0,1}){
            b.box(V(0,j?.909:.155,0),V(2*n+.15,j?.136:.175,.18),rail);
            if(lod)b.box(V(0,j?.968:.234,0),V(2*n+.17,.026,.188),trimCol);
        }
        if(lod==0)return;
        for(int i=0;i<=n;i++){
            float x=2*i-n;
            b.box(V(x,.606,0),V(.196,1.22,.193),rail);
            b.box(V(x,1.195,0),V(.285,.178,.285),trimCol);
            if(lod>=2){
                b.put(post,T(x,1.291,0)*S(.128,.169,.128),rail);
                b.orb(V(x,1.4,0),.152,trimCol,pearl);
            }
            if(i==n)continue;
            b.box(V(x+1,.493,0),V(1.91,.372,.079),stone?trim(1.71,.38,.085):scroll(1,.22,.19));
            if(lod>=2){
                b.box(V(x+1,.711,0),V(1.91,.063,.131),rail);
                for(int j:{-1,1}){
                    b.box(V(x+1+j*.52,.51,0),V(.094,.721,.136),rail);
                    b.box(T(x+1,.516,j*.068)*Rz(PI*.25),O,V(.318,.318,.045),trimCol);
                }
            }
        }
    });
}
void rails(Batch& b, Mat m,float width,int lod=1,bool stone=false){
    int n=max(1,int(width*.5+.5));
    b.add(balustrade(n,lod,stone),m*S(width/(2*n),1,1));
}
const Batch& windowLattice(int lod){
    return cached("chuan"+str(lod),[&](Batch&b){
        Surface mullions=Surface(0x482719,.33,.19,.118);
        for(int i:{-1,1}){
            b.box(V(.487*i,0,0),V(.038,1,.044),lacquer);
            b.box(V(0,.43*i,0),V(.991,.027,.038),umber);
        }
        b.box(V(0,-.364,0),V(.919,.147,.021),scroll(.28,.094,.16));
        b.box(V(0,-.286,0),V(.94,.019,.047),brass);
        if(lod>=2){
            for(int j=1;j<7;j++){
                float x=(j-3.5f)/7.f;
                b.box(V(x,.071f,0),V(.014,.691,.017),mullions);
            }
            for(int j=-2;j<=2;j++){
                float y=.079+j*.138;
                b.box(V(0,y+.068,0),V(.958,.011,.02),mullions);
                for(int i:{-1,1}){
                    b.box(V(i*.386,y,.009),V(.135,.039,.014),umber);
                    if(lod>=3){
                        b.box(T(i*.182,y,.013)*Rz(.785),O,V(.065,.065,.013),gilt);
                        b.box(T(i*.182,y,.021)*Rz(.785),O,V(.053,.053,.01),ink);
                    }
                }
            }
        }
    });
}
void elevation(Batch&b,Mat m,float width,float depth,float height,int bays,int lod,int style,int face){
    // The wall is set behind a gallery of round columns.
    float px=width/bays;
    float H=height;
    float offset=lod>=1?1.32f:.84f;
    float reach=lod>=1?2.f:1.12f;
    bool free=style==3;
    Mat front=m*T(0,0,depth);
    float dh=height*.485f;
    if(!free){
        b.box(front,V(0,H*.496,-offset-.13),V(width+.154,H,.23),wall);
        int nx=max(1,int(width/.95)),ny=H>=5?2:1;
        auto shade=Surface(0x7a3119,.289,.26,1.77).shape(FrameWindow,Q(.389,.443,.932,0)).seedAt(face+height+width).texUV(Q(nx,ny,0,0));
        b.put(plane,front*T(0,dh,-offset+.012)*S(width*.958f,H*.648f,1),shade);
        if(lod>=2){
            for(int j=0;j<bays;j++){
                float x=(j+.5f)*px-width*.5f;
                int n=max(2,int(px/1.14));
                for(int i=0;i<n;i++){
                    float x0=x+px*((i+.5f)/n-.5f);
                    b.add(windowLattice(lod),front*T(x0,dh,-offset+.058)*S(px/n,.67f*H,1),.79f+.54f*rnd(j*71+i*13+face*572));
                }
            }
        }
        b.box(front,V(0,.368,-offset),V(width,.45,.225),scroll(width*.18,.095,.123));
    }
    b.box(front,V(0,H-.281,.45),V(width+reach,.45,.977),umber);
    b.box(front,V(0,H-.305,1.28),V(width+reach,.292,.238),scroll(width*.119,.081,.34));
    b.box(front,V(0,H-.133,1.344),V(width+reach+.68,.081,.331),gilt.emit(.279));
    if(lod>=2){
        for(int i=0;i<5*bays+1;i++){
            float x=width*(float(i)/(5*bays)-.5f);
            Mat a=front*T(x,H-.386,1.471)*Rx(.131);
            b.box(a,V(0,0,0),V(.174,.169,.65),umber);
            b.box(a,V(0,0,.357),V(.128,.128,.023),oxide);
        }
        for(int j:{-1,1})for(int i=1;i<7;i++){
            float a=i*PI/14.f;
            Mat corner=front*T(width*j*.5,H-.646,.021)*Ry(j*a)*Rx(-.37);
            b.box(corner,V(0,.05,1.16),V(.168,.231,2.196),teal);
            b.box(corner,V(0,.042,2.26),V(.179,.239,.075),oxide);
        }
    }
    b.box(front,V(0,H-.547,.765),V(width+reach*.42f,.078,.213),gilt);
    b.box(front,V(0,H-1.03,-.148),V(width,.498,.357),teal);
    b.box(front,V(0,H-1.259,.018),V(width,.14,.26),lacquer);
    if(!lod)return;
    for(int j=0;j<=bays;j++){
        float x=(j-bays*.5f)*px;
        if(j==bays&&face>=0)continue;
        Mat p=front*T(x,0,0);
        b.put(lod>=2?roundPost:pin,p*T(0,H*.47,0)*S(.237,H*.94,.237),vermilion);
        b.put(lod>=2?post:pin,p*T(0,.269,0)*S(.366,.537,.366),bluestone);
        b.add(brackets(lod),p*T(0,H-1.362,0)*S(.995,1.09,1.17));
        if(lod>=2){
            b.put(post,p*T(0,.56,0)*S(.27,.12,.27),gilt);
            b.put(post,p*T(0,H-1.53,0)*S(.284,.37,.284),scroll(.5,.088));
            b.put(roundPost,p*T(0,H-1.307,0)*S(.331,.082,.331),gilt);
            b.box(p,V(0,.068,0),V(.885,.136,.875),bluestone);
            if(j<bays)b.add(brackets(max(1,lod-1)),p*T(.5*px,H-1.221,.073)*S(.914,.967,1.03));
        }
        if(j<bays){
            if(style!=2||j%2==0){
                Mat bay=p*T(.5*px,H-1.67,.914);
                b.add(lampSet(max(0,lod-1),style==4?1:0),bay*S(style==1?.817:.65),1.27);
            }
        }
    }
    if(lod>=1&&style!=3){
        if(face%2==0&&style==0){
            float g=(width-px)*.5f;
            for(int j:{-1,1})rails(b,front*T(j*(g+px)*.5f,0,.78),g,lod-1);
        }else rails(b,front*T(0,0,.7),width+1.43f,lod-1);
    }
}
const Batch& hall(int lod,int type=0,bool upper=false){
    // 0 main 7-bay hall / 1 square pavilion / 2 pagoda deck / 3 open gallery / 4 shrine
    return cached("hall"+str(type)+"L"+str(lod)+str(upper),[&](Batch&b){
        bool square=type==2||type==1;
        float w=type==0?13.7:type==4?10.41:type==3?11.1:type==2?6.63:7.849;
        float d=square?w:type==3?3.7:type==4?6.67:7.845;
        float h=type==0?7.44:type==4?5.91:type==2?4.52:5.24;
        float rise=type==0?5.33:type==3?2.51:type==4?4.61:type==2?3.85:5.94;
        float colW=w-2.21,colD=d-(type==3?1.31:2.21);
        b.box(V(0,.084,0),V(w*2-1.47,.379,d*2-1.57),bluestone);
        b.box(V(0,-.237,0),V(w*2-1.84,.37,d*2-2.08),scroll(w*.26,.062));
        b.box(V(0,-.433,0),V(w*2-1.73,.154,d*2-1.87),oxide);
        if(lod==0){
            b.box(V(0,h*.51,0),V(colW*2,h,colD*2),lacquer);
            for(int j=0;j<4;j++){
                float hw=j&1?colD:colW,hd=j&1?colW:colD;
                Mat m=Ry(j*PI*.5)*T(0,h*.51,hd+.017);
                b.put(plane,m*S(hw*1.97,h*.643,1),Surface(0x613219,.37,.12,1.61).shape(FrameWindow,Q(.301,.436,.91,0)).texUV(Q(int(hw*1.78),1,0,0)).seedAt(j+h));
            }
            b.box(V(0,h-.39,0),V(w*2-.93,.581,d*2-.91),vermilion);
            b.box(V(0,h-.619,0),V(w*2-.81,.079,d*2-.81),gilt.emit(.6));
        }else{
            b.box(V(0,h-.795,0),V(colW*2-.46,1.29,colD*2-.46),umber);
            if(type!=3)b.box(V(0,h*.5,0),V(colW*2-2.71,h-1.1,colD*2-2.71),umber);
            int nx=type==0?7:type==4||type==3?5:3,nz=type==3?1:3;
            for(int j=0;j<4;j++){
                float hw=j&1?colD:colW,hd=j&1?colW:colD;
                elevation(b,Ry(j*PI*.5)*T(0,.26,0),hw*2,hd,h-.26,j&1?nz:nx,j!=0&&lod==3?2:lod,type,j);
            }
        }
        Roof roof(w,d,rise,lod,square,1.08);
        b.add(roof.all(),T(0,h,0));
        if(upper){
            // Shorter upper clerestory and a second hipped roof.
            float w2=w*.78,d2=d*.823,h2=h+rise*.965;
            b.box(V(0,(h+h2)*.5,0),V(w2*2-1.59,h2-h,d2*2-1.58),umber);
            for(int j=0;j<4;j++){
                float hw=j&1?d2:w2,hd=j&1?w2:d2;
                Mat m=Ry(j*PI*.5)*T(0,h2,hd-.744);
                b.put(plane,m*T(0,-1.44,0)*S(hw*2.f-1.92f,1.93,1),Surface(0x512c19,.37,.12,1.77).shape(FrameWindow,Q(.315,.439,.94,0)).texUV(Q(int(hw*2.5),1,0,0)).seedAt(j+.34));
                b.box(m,V(0,-.407,.14),V(hw*2-.68,.417,.44),scroll(hw*.43,.113,.51));
                float lay=rise*.68;
                b.box(m,V(0,-2.457,.043),V(hw*2-1.325,.236,.397),teal);
                b.box(m,V(0,-2.58,.073),V(hw*2-1.102,.068,.417),gilt.emit(.42));
                b.box(m,V(0,-2.847,.041),V(hw*2-1.351,.425,.187),scroll(hw*.423,.17,.274));
                b.box(m,V(0,-3.141,.077),V(hw*2-1.11,.176,.42),ink);
                if(lod){
                    int count=j%2==0?6:3;
                    for(int i=-count;i<=count;i++){
                        float a=(hw-.83)*i/count;
                        b.box(m,V(a,-rise*.449,.092),V(.252,rise*.899,.286),lacquer);
                        b.box(m,V(a,-2.574,.099),V(.357,.483,.327),trim(.078,.112,.19));
                        if(lod>1){
                            b.add(brackets(lod-1),m*T(a,-1.048,.098)*S(.591));
                            b.box(m,V(a,-1.38,.224),V(.081,1.858,.053),gilt.emit(.066));
                            if(i!=count){
                                float d=(hw-.83)/count;
                                b.add(windowLattice(lod-1),m*T(a+d*.5,-1.399,.053)*S(d,1.952,1));
                            }
                        }
                    }
                    if(lod>1){
                        rails(b,m*T(0,-2.69,.424)*S(.78,.619,.677),(2*hw-.992)/.78,1);
                        for(int i=-2;i<=2;i++)b.add(lampSet(lod-2,0),m*T((hw-1.76)*i*.428,-1.38,.53)*S(.44),.826f);
                    }
                }
            }
            b.add(Roof(w2,d2,rise*.978,max(0,lod-1),square,1.13).all(),T(0,h2,0));
        }
        if(lod>=1)for(int j:{-1,1})for(int i:{-1,1}){
            float hh=h+roof.rise-.67;
            Mat m=T(j*(w-.079),hh,i*(d-.079));
            b.add(lampSet(max(0,lod-1),type==4?1:0),m*T(0,-.834,0)*S(.967),1.38);
            b.put(pin,m*T(0,-.119,0)*S(.021,1.47,.021),oxide);
        }
    });
}
const Batch& pagoda(int levels,int lod){
    return cached("tower"+str(levels)+"L"+str(lod),[&](Batch&b){
        float y=0,z=1;
        for(int j=0;j<levels;j++){
            b.add(hall(max(0,lod-j/2),j==levels-1?1:2),T(0,y,0)*S(z),.88f+rnd(j+8)*.56f);
            y+=z*6.64f;z*=.922f;
        }
        auto g=lathe("top-pin", {U(.994,-.78),U(1.38,0),U(.785,.739),U(.694,1.43),U(.629,6.44),U(.079,9.65)},lod?24:8,true);
        b.put(g,T(0,y+6.09*z,0)*S(z),gilt);
        for(int j=0;j<8;j++){
            float r=(1.6f-j*.13f)*z;
            b.put(post,T(0,y+(7.31+j*.713)*z,0)*S(r,.216*z,r),gilt.emit(.47));
        }
        b.orb(Y*(y+14.61f*z),.45*z,amber);
    });
}
void riverNight(Show&s,float f=1,float darkness=1){
    s.w.sun=vec4(norm(V(.33,.493,-.837)),.039);
    s.w.key=Q(.44,.927,1.66,1.02f*darkness);s.w.dome=Q(.083,.161,.23,0);s.w.soil=Q(.08,.029,.032,0);
    s.w.haze=Q(.023,.064,.103,.00267*f);s.w.wind=Q(2.47,.038,.53,1190);
    s.w.fog=Q(.0052*f,27,.331,1);s.w.env=Q(DuNight,-.07,2.265,.844);
    s.w.sky=Q(.714,.919,.93,3.63);s.w.zenith=Q(.007,.018,.045,0);s.w.horizon=Q(.038,.085,.117,0);
    s.w.custom[2].x=.369;
    s.w.water=Q(0,.764,.713,.27);s.w.ocean=Q(2.43,.92,.626,.98);
    s.w.seaColor=Q(.007,.021,.039,0);s.w.grade=Q(1.021,.977,1.061,.89);
    s.w.bloom=Q(.206,.049,.414,.145);
    s.w.custom[4]=Q(1.43,2.27,0,0);s.water=true;
}
}
