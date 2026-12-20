#pragma once
#include "director.h"
namespace home {
const Surface enamel=Surface(0xfff8e8,.156,.037).map(Marble,.081,.071).shape(Ceramic);
const Surface blueWhite=Surface(0xfffffb,.169,.023).map(Cobalt,1,.024).shape(Ceramic);
const Surface lacquer=Surface(0x97351d,.25,.053).map(Ashwood,.49,.241);
const Surface oldPine=Surface(0xbc8658,.33,.064).map(Teak,.714,.481);
const Surface darkPine=Surface(0x6f3d21,.347,.031).map(Ashwood,.611,.313);
const Surface brown=Surface(0x562c1c,.284,.058).map(Teak,.317,.361);
const Surface maple=Surface(0xd4944e,.417,.03).map(Ashwood,.453,.237);
const Surface steel=Surface(0xcbcac5,.224,.916).map(Rust,.114,.266);
const Surface coal=Surface(0x211817,.394,.267).map(Basalt,.194,.376);
const Surface gilt=Surface(0xe7a552,.326,.847).map(BronzeOx,.139,.271);
const Surface cotton=Surface(0xf3e7cf,.761,.01).map(Fabric,.719,.817);
const v3 family={-.356,.7479,-.169};
const v3 letter={-.263,.7474,.079};
const v3 bowl1={.028,.7475,-.176};
const v3 bowl2={.081,.7475,.217};
const v3 warm={-.579,.748,-.083};
const v3 cold={.597,.748,-.254};
inline v3 crop(v3 ctr=bowl1){return ctr+Y*.0871f;}
inline Mat negative(){return T(family)*Ry(.326)*Rx(-.136)*T(0,.1349,.0134);}
inline Mat deskNote(){return T(letter)*Ry(-.109);}
const Batch& snap(){
    return cached("picture-frame",[](Batch&b){
        // Local origin on the emulsion. Rounded strips and two sprung brass tangs on the back.
        auto box=bevelBox(.079,5);
        b.put(box,T(0,0,-.0141)*S(.209,.257,.014),brown);
        b.put(box,T(0,0,-.00681)*S(.192,.237,.012),Surface(0xe6cba0,.73).map(Paper,.791,.381));
        b.put(plane,S(.1672,.209,1),Surface(0xfffcfb,.369,.01,.126).map(Family,1,.0091).shape(ImagePrint));
        for(int j=0;j<4;j++){
            int k=j%2;
            auto p=Rz(j*PI*.5);
            float a=k?.1001:.1241;
            float W=k?.239:.196;
            b.put(box,p*T(0,a,-.0071)*S(W+.018,.017,.029),oldPine.texUV(Q(.871,.174,j*.13,j*.18)));
            b.put(box,p*T(0,a-.0094,.0021)*S(W-.004,.00413,.0054),gilt);
            b.put(box,p*T(0,a+.0087,.0027)*S(W+.017,.00311,.0039),brown);
            b.put(box,p*T(0,a-.0043,.0063)*S(W+.013,.0064,.00471),darkPine);
            b.put(box,p*T(0,a-.0016,.00895)*S(W+.011,.000969,.0014),gilt);
            b.put(box,p*T(0,a-.0144,-.00042)*S(W-.02,.000377,.00051),brown);
        }
        for(int k:{-1,1}){
            b.put(cylinder,T(k*.063,.061,-.0216)*Rx(1.571)*S(.0031,.0017,.0031),steel);
            b.put(box,T(k*.061,.083,-.0211)*Rz(.31*k)*S(.0061,.031,.0011),gilt);
        }
        b.put(box,T(0,-.024,-.0749)*Rx(.475)*S(.063,.246,.0091),darkPine);
        b.put(cylinder,T(0,.083,-.0231)*Rz(1.571)*S(.0044,.051,.0044),gilt);
    });
}
const Batch& letterSet(){
    return cached("handnote",[](Batch&b){
        auto paper=assets.make("note curved",[](Mesh&m){
            m.sheet(76,52,[&](float u,float v){
                float x=u-.5,z=.5-v;
                float h=.00086+.0011*sin(PI*u)*cos(1.95*PI*v)+.0004*sin(11.741*u+13.16*v);
                h+=.0037*powf(abs(x)*2,7)*(.51f+z)+.00216*z*z;
                h+=.00081*expf(-sq((.37f-v)*139));
                return V(x*.237,max(.00027f,h),z*.206);
            });
        });
        b.put(paper,ident(),Surface(0xfff2d9,.674,.012).map(Letter,1,.1364));
        b.put(paper,T(.00017,-.00031,.00004),Surface(0xb79b74,.72).map(Paper,.51,.481));
        // A lacquered fountain pen, pushed to the edge of the paper.
        Mat p=T(-.152,.00654,.0027)*Ry(-.251)*Rx(PI*.5);
        b.put(lathe("hero fountain",{U(.0001,-.069),U(.0041,-.067),U(.0051,-.058),U(.00589,-.047),U(.0059,.021),U(.00478,.043),U(.0041,.054)},40,true,2),p,Surface(0x173534,.234,.291).map(Flake,.031,.083));
        b.put(lathe("hero cap",{U(.0061,.015),U(.0064,.0157),U(.00651,.061),U(.0059,.068),U(.0001,.069)},44,true,2),p,brown);
        for(float t:{-.06f,-.049f,.015f,.017f,.061f,.063f})b.put(cylinder,p*T(0,t,0)*S(t<0?.00583:.00661,.00075,t<0?.00583:.00661),gilt);
        b.put(bevelBox(.16,3),p*T(.0011,.049,-.0067)*Rx(-.041)*S(.0024,.037,.00111),gilt);
        b.put(ball,p*T(.0011,.031,-.0068)*S(.00182,.0027,.00104),gilt);
    });
}
const Batch& mealBowl(int lod){
    return cached("blue bowl"+str(lod),[&](Batch&b){
        int n=lod==2?196:lod?96:56;
        auto g=lathe("porcelain bowl"+str(lod),
            {U(.0214,.00057),U(.022,.00011),U(.0247,.00004),U(.0251,.0017),U(.025,.00753),
             U(.0266,.0083),U(.034,.0108),U(.0441,.0164),U(.0523,.0243),U(.0582,.0346),
             U(.0618,.0451),U(.0643,.0567),U(.0664,.0631),U(.0674,.0649),U(.06726,.06582),
             U(.0664,.06664),U(.0651,.06647),U(.0642,.0657),U(.0621,.06021),U(.0587,.0489),
             U(.054,.0359),U(.048,.0268),U(.041,.021),U(.033,.01721),U(.025,.0153),U(.01,.015),U(0,.0154)},n,false,lod==2?5:3);
        b.put(g,ident(),blueWhite);
        b.put(ringGeo(.0119,n,9),T(0,.06573,0)*S(.06691),Surface(0x123461,.178,.119).shape(Ceramic));
        b.put(ringGeo(.041,n,6),T(0,.00099,0)*S(.0238),Surface(0xa78e74,.7).map(Stone,.619,.52));
    });
}
const Batch& twoSticks(){
    return cached("chopsticks",[](Batch&b){
        auto chop=lathe("chopstick",{U(.0012,-.119),U(.00211,-.1187),U(.00219,-.111),U(.00245,-.051),U(.00353,.057),U(.00386,.113),U(.00376,.119),U(.00211,.1197)},24,true,2);
        for(int k:{-1,1}){
            auto root=T(k*.0051,.01153,-.002)*Ry(.011*float(k))*Rx(1.6298);
            b.put(chop,root,Surface(0x602112,.254,.056).map(Ashwood,.447,.28,.24,1.5));
            b.put(cylinder,root*T(0,.085,0)*S(.003866,.052,.003866),lacquer);
            for(float q:{.057f,.0591f,.0715f,.0947f,.11f,.11275f})b.put(roundPost,root*T(0,q,0)*S(.00391,.00092,.00391),gilt);
        }
        auto pillow=assets.make("jade rest",[](Mesh&m){
            sweep(m,56,19,[](float t){return V(.056*(t-.5),.0111+.0031*cos(TAU*t),.000917*sin(TAU*t));},[](float t){return .00671f*(.71f+.27f*cosf(TAU*t)+.367f*powf(sinf(PI*t),17.f));},true);
        });
        b.put(pillow,T(0,.002,-.074),jade);
        for(int k:{-1,1}){
            b.put(ball,T(.019*k,.006,-.074)*S(.0048,.006,.0057),enamel);
            b.put(cylinder,T(.019*k,.001,-.074)*S(.004,.0018,.004),jade);
        }
    });
}
inline float riceHeight(float x,float z){
    float r=std::sqrt(x*x+z*z);
    return .0637+.0217*max(0.f,1.f-sq(r/.0642f))+.0031*(fbm(x*67+13,z*67,4)-.5);
}
Geo riceGrain(int lod){
    return assets.make("rice single"+str(lod),[&](Mesh&m){
        int n=lod>1?24:lod?11:7;
        m.sheet(n,n+2,[](float u,float v){
            float a=TAU*u,q=(v-.5)*PI;
            float radius=powf(max(.0001f,cosf(q)),.683f)*(.967+.05*sin(q*1.7)+.039*sin(5*a+3*v)+.038*sin(a*2.-6*v));
            float d=sin(q);
            float seam=expf(-sq(8.17*(u-.611)))+.161*sin(a*13+1.32*v);
            return V(radius*sinf(a)*(1-.107*seam)+.169*d*d,d,radius*cosf(a)*(1-.068*seam));
        });
    });
}
inline Surface milky(float k,float age=0){
    auto c=mix(lin(0xede4ca),lin(0xfafff7),k);
    return Surface(c,.221+.071*k,.012,.014+.021*k).shape(Rice,Q(1,k,age,0));
}
const Batch& dinner(int lod,int key){
    return cached("freshly steamed"+str(lod)+"_"+str(key),[&](Batch&b){
        auto geo=assets.make("rise bed"+str(lod),[&](Mesh&m){
            m.sheet(128,45,[](float u,float v){
                v3 d=circle(-u*TAU,0,.0632*v);
                return V(d.x,riceHeight(d.x,d.z)-.00226,d.z);
            });
        });
        b.put(geo,ident(),Surface(0xc4a476,.54,.001).shape(Rice));
        Random r(9682+key);
        const int rings=lod==2?23:lod?21:18;
        for(int j=0;j<rings;j++){
            int n=2+int((j+.2)*4.43);
            float phase=r.f()*TAU;
            for(int i=0;i<n;i++){
                float a=i*TAU/n+phase+r.range(-.24,.24)*TAU/n;
                float radius=.0618f*(j+r.range(.07,.869))/rings;
                v3 p=circle(a,0,radius);
                float h=riceHeight(p.x,p.z)+r.range(-.00083,.00149);
                p.y=h;
                float size=r.range(.737,1.144);
                Mat place=T(p)*Ry(a+PI*.5+r.range(-1.57,1.57))*Rx(1.571+r.range(-.481,.481));
                auto ga=riceGrain(lod>1?1:0);
                b.put(ga,place*S(.00146*size,.00338*size,.00135*size),milky(r.range(.13,.831)));
            }
        }
    });
}
inline Mat lastGrain(){
    return T(.0037,.08981,.0143)*Ry(-.671)*Rz(1.061)*Rx(.266)*S(.00146,.00387,.00142);
}
void serve(Batch&b,Mat root,float time,int lod=2,bool last=true){
    // Five small clusters of cooked rice plus a loose grain in the last slow bounce.
    Random r(9013);
    int n=lod?153:81;
    for(int j=0;j<n;j++){
        bool hero=!j;
        float seq=(j-1)%6;
        int bin=j%5;
        float a=r.f()*TAU;
        float h=hero?1.f:r.range(.85,1.13);
        float k=r.range(.113,.937);
        v3 v=hero?point(lastGrain()):circle(a,0,r.range(.003,.0304))+circle(bin*1.316,0,.01581);
        if(j)v.y=riceHeight(v.x,v.z)+r.range(.0023,.00376);
        float land=hero?3.7333:bin*.5416+.684+r.range(-.073,.18);
        float t=time-land;
        bool visible=t>=-1.33 && (!hero||last);
        float phase=r.f()*TAU;
        float scale=(hero?.277:.553)*(.077+.043*k);
        float rebound=t<0.f?1.f:1.f-ss(t,0,.397);
        float rise=t<0?sq(t)*.16-.077*t:abs(sinf(17.96*t))*.0133f*expf(-9.6f*t);
        v3 d=V(-.37+cosf(a),0,-.19+sinf(a));
        v3 offset=Y*rise+d*(scale*min(0.f,t)-max(0.f,t)*.03f*rebound);
        float q=t*rebound;
        Mat body=hero?lastGrain():T(v)*Ry(phase)*Rz(r.range(.849,2.417))*Rx(a*.627)*S(h*.00135,h*.00338,h*.00134);
        float spin=q*(hero?11.1f:r.range(4.2,16.3));
        Mat m=T(offset+v)*Rx(.481*spin)*Rz(spin)*T(-v)*body;
        if(visible)b.put(riceGrain(hero?2:lod>1?1:0),root*m,milky(k));
    }
}
void breath(Show&s,Mat root,float t,float power,int n=13){
    if(power<=0)return;
    Random r(175);
    for(int j=0;j<n;j++){
        float spin=r.f()*TAU;
        float base=r.range(.007,.05);
        float v=r.range(.64,1.371);
        float rot=r.f()*TAU;
        float h=r.range(.161,.27);
        float flow=r.range(.65,1.42);
        int m=35;
        for(int k=0;k<m;k++){
            float u=frac((k+.5f)/m+t*.4161f*v);
            float a=spin+1.89*u*flow+sin(t*2.7-11*u+rot)*.481*u;
            float y=h*u;
            float radius=base+.021*sin(u*6.3-t*1.7+spin)*u;
            float shift=sin(-u*16.7+1.93*t+spin)*.0093*u;
            v3 p=circle(a,.0731+y,radius)+V(.033*u*u,.0017*cos(7.31*u-t),shift);
            float w=.0081+.0119*u+.036*u*u;
            float alpha=fade(u,.028,.186,.39,.997f)*power*(.077-.041*u);
            s.mote(point(root,p),w*len(dir(root,Y)),V(.61,.709,.783),alpha,5);
        }
    }
}
}
