#pragma once
#include "watchers.h"
namespace du {
// Vertical basalt, broken into irregular columns with joints every few metres.
Geo karst(int variant,int lod,bool floating=false){
    return assets.make("karst"+str(variant)+"L"+str(lod)+str(floating),[&](Mesh&m){
        int n=lod>=3?372:lod==2?146:lod?69:32;
        int q=lod>=3?207:lod==2?85:lod?41:15;
        Random r(246+variant);float a=r.range(0,59),b=r.range(0,38);
        auto ridge=[&](float u,float v){
            float ang=TAU*u,x=sinf(ang),z=cosf(ang);
            float y=v;
            float p=fbm(1.88*x+a+v*.9,1.88*z+b-.81*v,4,13);
            float t=fbm(6.31*x+a+.61*v,6.31*z+b+v*.738,4,81);
            float split=hnoise((x+z*.42)*22.7+(v-.5)*.83+a,(z-x*.52)*27.8+b-v*1.42);
            float k=fbm((x+.417*z)*8.8+a,v*11.77+b,5,862);
            float layer=(.948+.163*k-.086*ss(k,.42,.54)+.023*cosf(v*51.739+z*1.6+x*3));
            float rad=(.71f+.29*ss(v,.84,.0))*layer;
            rad*=(.688f+p*.402f+.173f*ss(t,.31,.71)+.073f*ss(split,.264,.586)+.047f*split);
            rad*=1.03-.117*ss(v,.962,1.f);
            if(floating)rad*=.068+.96*powf(max(.0f,v),.579f);
            float dy=.048*(p-.4f)+.039*(t-.5f)+.018*(k-.51f);
            return V(x*rad+(p-.5)*.138+.135*(1-v),y+dy,z*rad+.117f*(t-.5f));
        };
        // Joined sheets, UV cut on rear arris.
        m.sheet(n,q,[&](float u,float v){return ridge(u,v);},6,4);
        for(int i=0;i<n;i++){
            auto l=ridge(float(i)/n,1),r=ridge(float(i+1)/n,1);
            m.flatTri(l,r,V(0,1.002,0),U(l.x,l.z),U(r.x,r.z),U(0,0));
            if(floating)m.flatTri(ridge(float(i+1)/n,0),ridge(float(i)/n,0),V(.14,-.068,0));
        }
    });
}
void crag(Batch&b,Mat m,int key,int lod=1,bool floating=false,float tone=1.f){
    Surface col=Surface(key%2?0xb6c6cd:0xd9d7ce,.384,.265,.012).map(key%3==1?Cliff:Crag,.887,1.316);
    b.put(karst(key%14,lod,floating),m,col.scale(tone));
}
void floe(Batch&b,Mat m,int seed,int detail=1){
    crag(b,m,seed,detail,true);
    Random r(3217+seed);
    for(int j=0;j<(detail?29:10);j++){
        float a=r.f()*TAU,t=r.range(.054,.292),h=r.range(.19,.938);
        v3 p=circle(a,.977+.02*r.f()-h,r.range(.417,.694));
        crag(b,m*T(p)*Ry(a)*Rz(r.range(-.086,.086))*S(t,h,t),j,0,true);
    }
}
void stepped(Batch&b,Mat m,float width,float height,float depth,int n,int lod=1){
    // Local front (+Z) at zero elevation, top at z=-depth.
    for(int i=0;i<n;i++){
        float y=height*(i+1)/n,d=depth/n;
        Mat t=m*T(0,y,(.5+i)*-d);
        b.box(t,V(0,-.5*y-.57,0),V(width,y+1.13,d+.006),brickwork.texUV(Q(width/7.4,max(y*.229f,.097f),.061*i,.13)));
        b.box(t,V(0,-.049,.045),V(width+.036,.129,d+.087),basalt.texUV(Q(width*.335,.19,i*.06,.35)));
        if(lod>=1){
            b.box(t,V(0,-.086,d*.5+.113),V(width+.041,.118,.087),bluestone.texUV(Q(width*.28,.041,.35,i*.017)));
            if(lod>=2)b.box(t,V(0,-.166,d*.5+.096),V(width,.036,.037),patina);
        }
    }
}
const Batch& pedestal(int lod){
    return cached("pedestal"+str(lod),[&](Batch&b){
        b.box(V(0,.77,0),V(25,4.89,25),brickwork);
        b.box(V(0,3.071,0),V(25.77,.768,25.77),bluestone);
        b.box(V(0,3.64,0),V(25.95,.476,25.95),trim(4,.097,.144));
        b.box(V(0,4.106,0),V(26.672,.551,26.672),tumbled);
        b.box(V(0,4.55,0),V(26.82,.387,26.82),bluestone);
        b.box(V(0,4.87,0),V(27.32,.25,27.32),oxide);
        if(lod>0){
            for(int k=0;k<4;k++){
                Mat m=Ry(PI*k*.5);
                rails(b,m*T(0,5,12.76)*S(1.8),14.41,lod-1,true);
                for(int j=-2;j<=2;j++){
                    float u=j*4.67;
                    b.box(m,V(u,1.678,12.6),V(3.91,2.067,.39),scroll(.832,.462,.151));
                    b.box(m,V(u-2.31,1.25,12.76),V(.658,3.728,.941),tumbled);
                    b.box(m,V(u-2.31,2.81,12.73),V(.88,.317,1.09),oxide);
                }
            }
        }
    });
}
const Batch& stoneLantern(int lod,bool still=true){
    return cached("ishidoro"+str(lod)+str(still),[&](Batch&b){
        auto postA=lathe("stone lantern"+str(lod),{U(.349,-.09),U(.341,.16),U(.272,.19),U(.253,.246),U(.116,.31),U(.105,.896),U(.181,.957),U(.236,1.073),U(.321,1.107),U(.291,1.15)},lod?8:5,true);
        b.put(postA,ident(),granite);
        b.box(V(0,1.173,0),V(.672,.091,.672),bluestone);
        b.box(V(0,1.43,0),V(.406,.47,.403),still?Surface(0xff8b26,.44,.14,2.98).shape(Lantern):Surface(0x59efff,.41,.08,2.4).shape(Lantern));
        for(int k:{-1,1})for(int j:{-1,1})b.box(V(.215*k,1.49,.215*j),V(.064,.587,.064),bluestone);
        b.box(V(0,1.747,0),V(.594,.083,.594),oxide);
        auto hat=lathe("cap",{U(.536,1.77),U(.551,1.824),U(.403,1.854),U(.178,1.971),U(.04,2.047)},4,true);
        b.put(hat,Ry(.7854),bluestone);
        b.orb(V(0,2.038,0),.094,cutgold,pearl);
        if(lod>=1){
            for(int i=0;i<4;i++){
                Mat a=Ry(i*PI*.5);
                b.box(a,V(0,1.475,.221),V(.511,.029,.027),umber);
                b.box(a,V(0,1.475,.221),V(.028,.58,.027),umber);
                b.box(a*T(0,1.464,.222)*Rz(.785),O,V(.216,.216,.024),oxide);
            }
        }
    });
}
const Batch& gateStairs(int lod){
    return cached("gateSteps"+str(lod),[&](Batch&b){
        // Drowned processional stair. Elevation rises to the threshold +0.44.
        b.box(V(0,-.739,15.81),V(42,2.234,11.71),bluestone.texUV(Q(15,5,0,0)));
        stepped(b,T(0,-3.646,64),29.47,4.028,42.46,25,lod);
        for(int k:{-1,1}){
            Mat m=T(14.54*k,-3.545,64)*Rx(.0943);
            b.box(m,V(0,-.17,-21.31),V(1.53,.873,42.93),granite.texUV(Q(1,5,0,0)));
            rails(b,m*T(0,.271,-21.32)*Ry(PI*.5)*S(2.31),18.576,min(lod,1),true);
            for(int j=0;j<6;j++){
                Mat a=m*T(k*1.68,.06,-41.34+j*7.1);
                b.box(a,V(0,-.96,0),V(3.09,2.94,3.311),brickwork);
                b.box(a,V(0,.632,0),V(3.473,.298,3.539),tumbled);
                b.add(stoneLantern(lod,false),a*T(0,.77,0)*S(2.177),1.56);
            }
            if(lod>=1){
                for(int j=0;j<9;j++){
                    b.box( V(k*(.93+1.71*j),.382,15.66),V(1.672,.059,11.15),Surface(0x625e5c,.187,.51).map(Slate,.58,.71,1,6).texUV(Q(1,6,rnd(j+1),rnd(j*42))));
                }
            }
        }
    });
}
const Batch& wallBase(int lod){
    return cached("gateWall"+str(lod),[&](Batch& b){
        b.box(V(0,50.1,-1),V(39,13.4,22),brickwork);
        b.box(V(0,57.038,-1),V(124,1.241,24.671),bluestone);
        b.box(V(0,57.78,-1),V(124.83,.241,25.537),oxide);
        b.box(V(0,58.196,-1),V(125.94,.817,26.381),tumbled);
        b.box(V(0,58.698,-1),V(126.368,.326,26.861),trim(11,.058,.227));
        b.box(V(0,59.16,-1),V(127.46,.73,27.62),bluestone.texUV(Q(20,3,0,0)));
        for(int j:{-1,1}){
            Mat m=S(j,1,1);
            b.box(m,V(38.69,26.61,-1),V(45.134,60.023,22.06),brickwork.texUV(Q(5,7,0,0)));
            b.box(m,V(38.87,25.883,8.61),V(43.64,57.71,3.981),brickwork.texUV(Q(5,7,0,0)));
            b.box(m,V(38.87,7.63,9.361),V(43.64,21.28,4.71),bluestone.texUV(Q(8,4,0,0)));
            b.box(m,V(17.709,21.38,.06),V(3.211,44.448,24.17),basalt.texUV(Q(1.41,9,0,0)));
            b.box(m,V(17.323,21.38,12.203),V(2.18,44.448,.27),trim(.43,9,.105));
            for(float x:{16.149f,18.314f})b.box(m,V(x,21.42,12.324),V(.173,44.48,.212),cutgold);
            b.box(m,V(16.236,24.71,-2.402),V(.71,42.412,8.52),scroll(.939,3.71,.116));
            for(int i=0;i<5;i++){
                float h=1.17+i*10.34;
                b.box(m,V(17.749,h,0),V(3.817,.766,25.113),bluestone);
                b.box(m,V(17.79,h+.385,0),V(3.717,.191,25.31),patina);
                b.put(post,m*T(17.767,h+2.441,12.697)*Rx(PI*.5)*S(.564,.37,.564),sunGold);
                b.put(pearl,m*T(17.767,h+2.441,12.866)*S(.341),oxide);
                b.add(lampSet(lod>0?1:0,3),m*T(20.493,h+2.83,13.82)*S(2.162),1.56);
            }
            for(int n=0;n<6;n++){
                Mat a=m*T(22.946+n*6.85,0,11.281);
                b.box(a,V(0,27.91,0),V(1.681,57.11,3.36),basalt.texUV(Q(.661,14,0,0)));
                b.box(a,V(0,54.88,.617),V(2.197,1.154,3.687),oxide);
                if(n%2==0)b.add(stoneLantern(0),a*T(0,55.371,1.147)*S(.95));
            }
            for(int q=0;q<2;q++){
                Mat tower=m*T(51.31+q*15.72,0,-1.56-q*4.6);
                b.box(tower,V(0,27.876,0),V(14.51,61.493,29.69),brickwork.texUV(Q(3,8,0,0)));
                b.box(tower,V(0,58.724,0),V(16.089,2.114,31.38),bluestone);
                b.box(tower,V(0,60.011,0),V(17.091,.637,32.119),patina);
                b.box(tower,V(0,53.614,0),V(15.941,1.216,31.17),scroll(2.34,.15,.188));
                if(!q)b.add(pagoda(5,max(0,lod-1)),tower*T(0,60.877,1.91)*S(1.663));
                else b.add(hall(max(0,lod-1),1,false),tower*T(0,60.169,7.84)*S(1.32));
            }
            for(int q=0;q<4;q++){
                Mat a=m*T(83+32*q,0,-1-5.1*q);
                b.box(a,V(0,21-q*1.75,0),V(34,51,24),brickwork.texUV(Q(5,5,0,0)));
                b.box(a,V(0,46.1-q*1.75,0),V(34,1.61,26),bluestone.texUV(Q(5,.4,0,0)));
                b.add(hall(0,q%2?1:3),a*T(0,47.17-q*1.75,6.28)*S(1.5637));
            }
            // Red pillars carry the floor above the passage.
            for(float x:{22.31f,42.31f}){
                b.put(roundPost,m*T(x,27.83,10.989)*S(2.29,56,2.29),lacquer.texUV(Q(4,9,x,1)));
                for(float h:{4.39f,39.83f,51.061f,54.626f}) setFret(b,m*T(x,h,10.989),2.71,1.713,lod);
                b.add(brackets(lod>=2?2:1),m*T(x,53,11)*S(3.3));
            }
            b.add(pedestal(max(0,lod-1)),m*T(36.71,0,26.26)*S(1.087,1.151,1.067));
            b.add(guard(j<0?0:1,lod),T(j*36.71,5.718,26.26)*Ry(-j*.326)*S(j<0?1:-1,1,1)*S(10.659));
            for(int q=0;q<6;q++){
                Mat t=T((24.31+4.01*q)*j,51.246,13.213);
                b.add(lampSet(max(0,lod-1),q%2?0:1),t*S(1.81));
                b.put(pin,t*T(0,2.876,0)*S(.049,5.533,.049),oxide);
            }
            chain(b,ident(),V(j*18.219,51.52,14),V(j*50.77,62.1,15),11.2,1,max(0,lod-1),.081,cutgold);
        }
        b.box(V(0,43.951,-.517),V(39.803,.998,25.674),granite);
        b.box(V(0,44.612,.062),V(41.054,.397,26.312),oxide);
        b.box(V(0,45.433,11.707),V(42,1.134,2.81),scroll(6,.148,.193));
        b.box(V(0,54.024,11.78),V(44,1.272,3.09),scroll(6,.144,.193));
        b.box(V(0,54.972,11.76),V(46.38,.671,4.186),bluestone);
        b.box(V(0,55.389,11.72),V(47.083,.237,4.611),gilt);
        b.box(V(0,49.489,10.522),V(44,8.185,1.576),lacquer.texUV(Q(6,1,0,0)));
        for(int j:{-1,1})b.add(brackets(lod>1?2:1),T(j*17.436,46.436,10.979)*S(3.218,5.691,2.38));
        plaque(b,T(0,49.674,12.852)*S(5.931),0,1.28,lod);
        rails(b,T(0,59.376,12.064)*S(2.68),46,lod>=2?1:0,true);
        b.add(hall(lod,0,true),T(0,60.108,-1)*S(2.983,2.659,2.126),.774);
        plaque(b,T(0,74.811,14.432)*S(3.39),1,.97,lod);
        for(int j:{-1,1}){
            b.add(hall(max(0,lod-1),4),T(j*32.82,59.675,-.8)*S(1.643),.86);
            for(int i=0;i<4;i++){
                b.add(stoneLantern(0),T(j*(6+6.861*i),59.529,11.184)*S(1.79),.86);
            }
        }
    });
}
const Batch& ravine(int lod){
    return cached("ravine"+str(lod),[&](Batch&b){
        Random r(13847);
        for(int j:{-1,1}){
            for(int n=0;n<24;n++){
                float z=r.range(-183,260),x=r.range(91,264),w=r.range(16,67),h=r.range(79,263);
                float y=-r.range(13,41);
                Mat m=T(j*x,y,z)*Ry(r.f()*TAU);
                crag(b,m*S(w,h,w*r.range(.79,1.74)),r.rint(14),n<9?min(lod,1):0);
                if(n%4==1)b.add(pagoda(3+r.rint(5),0),T(j*x,y+h,z)*S(r.range(.83,1.67)),.74);
                for(int q=0;q<6;q++){
                    float h1=r.range(.53,1.02),s=r.range(4.73,16);
                    crag(b,m*T(r.range(-.78,.78)*w,0,r.range(-.94,.94)*w)*S(s,h*h1,s),q,0);
                }
            }
            // Through-passage, an abyss opens past the stone throat.
            for(int i=0;i<13;i++){
                float z=-22-i*13.91f,w=r.range(6.7,22.11),h=r.range(72,121);
                v3 p=V(j*(w+r.range(9.51,16.13)),-48,z);
                crag(b,T(p)*S(w,h,r.range(13,33)),i,lod?1:0);
                b.add(stoneLantern(0),T(j*14.12,-1.82,z)*S(3.077),1.28);
                b.box(V(j*15.64,-6.453,z),V(8.7,9.51,12.61),brickwork);
            }
        }
    });
}
void gateLighting(Show&s,Mat root,float wake,float flash){
    float k=len(dir(root,X));
    auto l=[&](v3 u,unsigned col,float power,float r,float d){
        s.lamp(point(root,u),col,power*k*k,r*k,d*k);
    };
    for(int j:{-1,1}){
        l(V(j*30.61,38.338,36.42),0xff7a21,196+234*wake,2.57,42);
        l(V(j*44.891,46.323,23.214),0x56c0ff,482+971*flash,2.87,44);
        l(V(j*32.24,14.726,41.672),0xff4813,498,3.37,42.36);
        l(V(j*18.976,46.741,20.21),0xff7636,293,2.33,32);
        l(V(j*22.81,70.34,16.67),0xff6b1b,538,2.38,26);
        l(V(j*15.692,3.471,31.39),0x34beff,116,1.35,18.49);
        l(V(j*20.35,23.791,17.92),0xff5514,116,1.393,20);
        l(V(j*47.588,69.253,16.183),0xff5915,457,2.14,22);
    }
    l(V(1.93,48.29,21.04),0xffb36c,138,1.65,23);
    l(V(-4.09,67.17,18.491),0xffad34,271,1.96,26);
    l(V(-16.137,27.147,18.174),0x51bffd,391,1.67,29);
    l(V(8.883,17.44,17.628),0xffb26a,59,1.21,16.72);
    l(V(.29,6.962,13.637),0xff7525,109,1.68,19);
}
void citadel(Show&s,Mat root,float opening,float heat,float swing,int lod=1,float flash=0,float power=1,bool illum=true,bool full=true){
    if(full){
        s.b.add(wallBase(lod),root,power);
        s.b.add(gateStairs(lod),root,power);
        if(illum)gateLighting(s,root,heat,flash);
    }
    doors(s,root,opening,heat,swing,lod,illum);
    if(illum&&opening>.001){
        float k=len(dir(root,X)),a=ss(opening,0,.16),p=a*(1+1.38*flash);
        s.lamp(point(root,V(0,21,5.07-opening*11)),0xff6617,721*k*k*p,k*4.659,k*61);
        for(int j:{-1,1})s.lamp(point(root,V(4.47*j,16,-2)),0xff2b0c,398*k*k*p,k*3,k*38);
    }
}
}
