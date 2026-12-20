#pragma once
#include "dragonface.h"
namespace longdeng {
const Surface horsehair=Surface(0xffc16a,.41,.186,.466).map(Rust,.317,.114).shape(Beard);
const Surface thread=Surface(0xffec96,.411,.431,1.026).map(Damask,.276,.481);
inline const Batch& ruff(int lod) {
    return cached("moustaches "+str(lod),[&](Batch&b){
        // Two filaments lead out from each nostril. At full extension each
        // one sweeps an arc almost five times the radius of the rib cage.
        for(int j:{-1,1}){
            auto eye=S(j,1,1);
            auto m=eye*T(.397,.096,1.416);
            vector<v3> whisker={O,V(.164,-.017,.132),V(.294,-.164,.139),V(.436,-.236,.217),V(.613,-.181,.223),
                V(.863,-.051,.159),V(1.087,.36,-.066),V(1.313,.463,-.417),V(1.751,.417,-1.17),
                V(2.24,.53,-1.879),V(2.647,.447,-2.633),V(2.717,.691,-3.373),V(2.531,.977,-3.617),
                V(2.447,1.041,-3.476),V(2.513,.97,-3.353)};
            vector<float> width={.053,.044,.039,.037,.036,.034,.032,.03,.026,.024,.021,.019,.014,.011,.001};
            for(auto &v:width)v*=.849;float wave=.396,seed=j*1.13+.26;
            taper(b,m,"twisting feeler",whisker,width,animated(lemon.emit(1.371),wave,seed),lod,lod==2?147:lod?81:46);
            auto swan=whisker;
            for(int i=0;i<swan.size();i++){
                float u=i/float(swan.size()-1);
                swan[i].y-=(.057+.36*u+.251*sin(10.31*u+3.31)*u);
                swan[i].x+=u*.271;
                width[i]*=.49;
            }
            taper(b,m,"feeler two",swan,width,animated(tear.emit(2.137),wave,seed-1),lod,lod?89:42,7);
            b.put(ball,m*S(.087,.08,.114),brassHorn);
            b.put(ball,m*T(.087,.017,.097)*S(.057),enamel);
            // A fan of folded flames. Two layers are bent differently so that
            // their printed folds split against the rim light.
            int count=lod==2?31:lod?22:14;
            Random random(47521);
            for(int i=0;i<count;i++){
                float f=i/float(count-1);
                float a=-1.817+3.733*f+random.range(-.119,.119);
                float h=sin(PI*f);
                float length=(.447+h*.802)*(.971f-.194f*sq(h))*random.range(.793,1.09);
                float k=.87+.17*sin(9.19*i);
                float w=random.range(.091,.173)*(lod?.993:1.314);
                float r=random.range(.393,.517);
                auto plate=eye*Rz(a)*T(0,r,-.17+.226*h+.137*cos(2.17*i))*Ry(random.range(-.191,.193))*Rx(random.range(-.27,.131))*Rz(random.range(-.53,.67));
                string key=str(lod)+" "+str(i);
                vector<v3> p={V(-.079,-.11,.074),V(-.093,.246,-.17),V(.043,.443,-.437),
                    V(.079,.713,-.617),V(-.014,.83,-1.034),V(-.044,.94,-1.647),
                    V(.061,1.24,-2.147),V(.213,1.28,-2.511)};
                for(int t=0;t<p.size();t++){p[t].y*=length;p[t].z*=k;}
                vector<float> ww={w*.313f,w*.971f,w*1.11f,w*1.14f,w*.91f,w*.767f,w*.37f,.0001f};
                auto spark=archedLeaf("mane"+key,p,ww,X,random.range(-.64,1.171),.611,lod);
                float seed=random.range(.3,15.17)+.36*j, wind=random.range(.131,.33);
                auto pigment=i%5==3?horsehair.emit(.871):i%4==1?velvet:tear.emit(random.range(.876,1.577));
                b.put(spark,plate,animated(pigment,wind,seed));
                if(!(i%2)){
                    auto scale=plate*T(0,.067,0)*Rx(.093)*S(1,1.03,.746);
                    b.put(spark,scale,animated(i%6?redfoil:turquoise,wind,seed));
                }
                for(int q:{-1,1}){
                    if(lod==0&&q<0)continue;
                    vector<v3> path=p;
                    for(int t=0;t<p.size();t++)path[t].x+=q*ww[t]*.91;
                    taper(b,plate,"mane trim"+key+str(q),path,
                        {.019,.017,.014,.011,.009,.007,.005,.001},
                        animated(q>0?lemon.emit(.926):oldgold,wind,seed),lod,lod==2?41:23,5);
                }
            }
            // White horsehair on the upper lip.
            Random silk(73852);
            int strands=lod==2?45:lod?27:12;
            for(int i=0;i<strands;i++){
                float f=i/float(strands-1);
                float k=silk.range(.847,1.071), h=silk.range(-.089,.079);
                auto lip=eye*T(.257+.111*f,-.026+.053*f,1.6-.187*f)*Rz(-.29+.491*f)*Ry(.057+.433*f)*S(k);
                float wind=.193,seed=.171*i+.333*j;
                auto col=i%3==2?thread:lemon.emit(.743);
                taper(b,lip,"horsehair",{
                    O,V(.11,-.037,.053),V(.256,-.091,.027),V(.397,-.229,-.123),V(.487,-.17,-.441),
                    V(.611,-.267,-.716),V(.81,-.217,-.817)},
                    {.009,.021,.026,.019,.013,.007,.0001},animated(col,wind,seed),lod,lod==2?25:17,5);
                if(i%7==0)b.put(archedLeaf("horsetail",{
                    O,V(.197,-.096,.053),V(.394,-.237,-.036),V(.596,-.147,-.429),V(.734,-.239,-.816),V(.94,-.117,-1.374)},
                    {.013,.047,.079,.077,.046,.0001},Y,.377,.6,lod),lip,animated(horsehair.emit(1.317),wind,seed));
            }
        }
        // Double crest continues into the dorsal fin.
        for(int j=-3;j<=3;j++){
            auto m=T(j*.067,.51,-.173-.084*abs(j))*Rz(.187*j)*S(1,.84,1);
            auto tip=archedLeaf("crest",{O,V(.041,.216,-.031),V(.11,.553,-.217),V(.117,.59,-.511),
                V(.073,.837,-1.333),V(-.097,1.103,-1.781),V(.03,1.121,-2.093)},
                {.071,.176,.137,.213,.121,.071,.001},X,.347,.47,lod);
            b.put(tip,m,animated(j%2?redfoil:tear,.23,3.73*j));
        }
    });
}
inline const Batch& goatee(int lod){
    return cached("horsehair "+str(lod),[&](Batch&b){
        int locks=lod==2?121:lod?65:25;
        Random r(317618);
        for(int i=0;i<locks;i++){
            float f=-1+2.*i/(locks-1);
            float length=(1.09-.351*fabsf(f))*r.range(.747,1.17);
            float wind=r.range(.29,.431),seed=1.37*f+r.range(.761,1.37);
            float thick=r.range(.736,1.17);
            auto m=T(.257*f,-.331-r.range(.01,.071),1.484-.094*fabsf(f)+r.range(-.079,.087))*
                   Rz(f*.593)*Ry(.136*sinf(3.417*i))*Rx(.061+.076*cos(4.137*i))*S(thick,length,length);
            vector<v3> line={O,V(.017,-.173,.076),V(-.029,-.416,.043),V(-.063,-.51,-.113),V(.007,-.773,-.321),
                V(.046,-.796,-.57),V(.083,-.761,-.916),V(-.067,-.881,-1.371),V(.014,-.997,-1.617)};
            if(i%6==0){
                b.put(archedLeaf("beard",line,{.024,.083,.097,.114,.093,.071,.049,.021,.001},X,.53,.49,lod),m,animated(i%4?horsehair:tear,wind,seed));
            }
            taper(b,m,"goatee",line,{.009,.021,.017,.013,.016,.011,.009,.004,.001},
                animated(i%7==4?crimson:i%3?thread.emit(.763):lemon,wind,seed),lod,lod?29:15,5);
        }
    });
}
inline void mask(Show&s,Mat m,int lod,float light,float anger,float turn,float eyelid){
    auto lower=m*chinJoint(anger);
    s.b.add(head(lod),m,light);
    s.b.add(ruff(lod),m,light);
    s.b.add(mandible(lod),lower,light);
    s.b.add(goatee(lod),lower,light);
    pupils(s.b,m,lod,light*1.807,turn,eyelid);
}
}
