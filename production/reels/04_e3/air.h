#pragma once
#include "fortress.h"
namespace du {
inline void cloudBank(Show&s,float density,float base,float thickness,v3 scatter=V(.033,.081,.129),float rate=1){
    s.w.custom[6]=Q(density,base,thickness,rate);
    s.w.custom[8]=vec4(scatter,1);
}
inline void shafts(Show&s,float open,float power=1){
    s.w.custom[7]=Q(ss(open,.0,.186)*1.15,open*11.9-1.74*open*open,2.46*power,1);
}
Geo streamer(int lod,bool horizontal=false){
    return assets.make("shenfan"+str(lod)+str(horizontal),[&](Mesh&m){
        int nx=lod>=2?26:lod?8:3,ny=lod>=2?84:lod?27:9;
        m.sheet(horizontal?ny:nx,horizontal?nx:ny,[&](float u,float v){
            float a=horizontal?u:1-v,b=horizontal?1-v:u;
            float w=.014*sinf(a*5.28+b*11)*a+.023*sinf(b*21)*ss(a,0,.313);
            if(horizontal)return V(a,v-.5,w);
            return V(u-.5,v-1,w);
        });
    });
}
void invocation(Batch&b,Mat m,float width,float length,int style,int seed,int lod=1,float gust=1){
    // Long silk is fastened to a wooden cross-bar; split strips trail behind the panels.
    float a=seed*.172;float z=width*1.83;
    bool white=style==1||style==4;
    Surface material=white?
      Surface(0xe0c9a6,.614,.022,.144).map((style==1?Manuscript:Ward),.858,.871).shape(Charm):
      style==2?Surface(0x9b2721,.529,.06,.102).map(Damask,.658,.628,1,1).shape(Banner):
      style==3?Surface(0xffc36e,.516,.11,.14).map(Frieze,.877,.67).shape(Banner):woven.shape(Banner);
    auto moving=material.move(7,a).shape(material.kind,Q(gust,1.916+seed%13*.087,.223f*gust,style==4?.061:.593));
    b.put(streamer(lod),m*S(width,length,z),moving);
    b.put(lod?post:pin,m*Rz(1.57)*S(width*.044,width*1.27,width*.044),brass);
    if(lod){
        b.box(m,V(0,-width*.076,0),V(width,.131*width,.086*width),scroll(.61,.089));
        for(int j:{-1,1}){
            b.put(pearl,m*T(.642*width*j,0,0)*S(.062*width),gilt);
            b.put(streamer(max(0,lod-1)),m*T(.493*width*j,-.085*width,.068*width)*S(.086*width,length*1.185,z),
             Surface(white?0xc12512:0xf6b84c,.453,.22,.121).map(Damask,.539,.691).move(7,a+.37*j).shape(Banner,Q(gust*1.231,1.916+seed%13*.087,2.66*gust,.628)));
        }
    }
}
void silkenTail(Batch&b,Mat m,float width,float length,int color,int seed,int lod=1,float wave=1){
    Surface c=Surface(color,.48,.13,.174).map(Damask,.41,.81).move(8,seed*.211f).shape(Cloth,Q(1.31*wave,2.38+.157*(seed%5),0,0));
    b.put(streamer(lod,true),m*S(length,width,width*3.79),c);
}
Geo moneyPiece(int roll,int lod){
    return assets.make("qian"+str(roll)+"L"+str(lod),[&](Mesh&m){
        int n=lod>=2?51:lod==1?19:10;
        auto p=[&](float u,float v){
            float a=roll+u*5.4+v*2.38;
            return V(u-.5,v-.5,.063*sin(a)+.04*sin(u*6.45-v*4.+roll)+.094*sq(u-.5f));
        };
        uint z=m.vert(p(.5,.5),Z,.5,.5);
        for(int j=0;j<=n;j++){
            float a=TAU*j/n;float u=.5+.5*cosf(a),v=.5+.5*sinf(a);
            v3 P=p(u,v);
            auto x=norm(cross(p(u+.001,v)-P,p(u,v+.001)-P));
            uint q=m.vert(P,x,u,v);
            if(j)m.tri(z,q-1,q);
        }
    });
}
Geo receipt(int lod){
    return assets.make("rectangle"+str(lod),[&](Mesh&m){
        m.sheet(lod?5:2,lod?12:3,[&](float u,float v){
            return V(u-.5,v-.5,.22*sq(u-.5)+.083*sin(3*u+v*6)+.154*sq(v-.5));
        });
    });
}
void oblation(Batch&b,Mat m,bool rectangle,int seed,float energy=1,int lod=1){
    bool a=seed%3==1;
    auto stock=Surface(a?0xffb950:0xffe1ad,.67,.043,energy*(a?.344:.223)).shape(PaperCoin).map(Paper,.828,1.11);
    if(rectangle){
        auto c=Surface(0xffcd7e,.591,.096,.24*energy).map(seed%4?Manuscript:Ward,.92,.862).shape(PaperArt);
        b.put(receipt(lod),m*S(.597,1.167,1),c);
    }else b.put(moneyPiece(seed%6,lod),m,stock);
}
void fallPaper(Show&s,Mat root,v3 dims,int count,float scale=1,float speed=1,float shift=0,int seed=671,float strength=1,bool coins=true,float t=-1e4){
    if(t< -9999)t=s.t;
    Random r(seed);
    for(int j=0;j<count;j++){
        float k=r.f()*TAU,z=r.range(.38,1.162),v=speed*z;
        float y=frac(r.f()-v*t/dims.y);
        float w=2.17*t*z+k;
        v3 p=V(r.f()-.5,y-.5,r.f()-.5)*dims;
        float radius=scale*r.range(.51,1.71);bool bill=!coins||r.yes(.397f);
        p.x+=radius*(2.83*cosf(w)+.85*sinf(w*1.83))+shift*speed*t;
        p.x-=dims.x*floorf(.5+p.x/dims.x);p.y+=radius*.81*sinf(k+t*3);
        p.z+=radius*2.08*sinf(k+t);
        radius*=fade(y,0,.024,.974,1);
        if(radius<.001)continue;
        v3 world=point(root,p);
        if(len(world-s.eye)<radius*1.284)continue;
        Mat m=root*T(p)*Ry(w*.71)*Rx(w*1.93+k)*Rz(w*1.267+sin(w))*S(radius);
        oblation(s.b,m,bill,j+seed,strength,radius/len(world-s.eye)>.061?2:1);
    }
}
// Vertical trails of warm ash from a bottomless fissure. Soft additive particles shine
// above opaque debris; their colours turn from yellow to crimson as they cool.
void embers(Show&s,v3 origin,v3 width,int n,float radius,float speed,float energy,int seed=476,float swirl=0){
    Random r(seed);
    for(int j=0;j<n;j++){
        float ph=r.range(0,TAU),v=r.range(.63,2.21)*speed;
        float y=frac(r.f()+v*s.t/width.y);
        float rad=radius*r.range(.217,1.059);
        v3 p=V(r.range(-.5,.5),y-.5,r.range(-.5,.5))*width;
        float a=swirl*(s.t*.86+2*y);
        p=dir(Ry(a),p);
        float t=s.t*1.39+ph+p.y*.046;
        p+=V(.516*sin(t)+.23*sin(2.476*t),.084*cos(t*.917),.363*cos(t))*(speed*.427f)+origin;
        if(len(s.eye-p)<radius*6)rad*=.03;
        float burn=energy*fade(y,0,.076,.79,1)*(.673+.347*sinf(ph+s.t*4))*(.649+r.f()*.736);
        v3 color=mix(V(1,.32,.043),V(.91,.047,.004),y);
        if(v>.56f&&r.yes(.55))s.mote(p,rad,color*burn,1,3,V(.21*cos(t),1,.18*sin(t))*max(rad*4.f,v*.026f));
        else s.mote(p,rad,color*burn);
        if(j%9==1)glow(s,p,rad*9.473,0xff3a04,burn*.14f);
    }
}
}
namespace du {
void battlement(Batch& b,Mat m,int lod){
    // Weight of the lock chains is taken by isolated towers in the river.
    b.box(m,V(0,.277,0),V(19.381,5.781,19.38),brickwork);
    for(int j=0;j<3;j++){
        float s=18.69-j*1.58;
        b.box(m,V(0,3.29+j*.79,0),V(s,1.26,s),j==1?scroll(2.49,.201):tumbled);
    }
    b.box(m,V(0,12.861,0),V(12.684,16.245,12.706),brickwork.texUV(Q(2.687,3,0,0)));
    for(float h:{6.337f,11.861f,19.307f,22.014f}){
        b.box(m,V(0,h,0),V(13.063,.923,13.063),bluestone);
        b.box(m,V(0,h+.54,0),V(13.632,.202,13.632),oxide);
    }
    b.box(m,V(0,21.715,0),V(15.81,1.966,15.81),tumbled);
    b.box(m,V(0,23.027,0),V(16.437,.591,16.437),bluestone);
    b.box(m,V(0,23.47,0),V(16.736,.24,16.736),oxide);
    b.add(hall(lod,1,false),m*T(0,24.12,0)*S(1.086),.687);
    b.put(roundPost,m*T(0,34.141,0)*S(.286,30.113,.286),lacquer);
    b.put(post,m*T(0,46.891,0)*S(.442,4.199,.442),scroll(.557,1));
    b.put(bladeShape(0),m*T(0,49.443,0)*S(6.141),sunGold);
    for(int k:{-1,1}){
        b.box(m,V(k*3.763,46.87,0),V(7.82,.427,.471),umber);
        b.put(post,m*T(k*6.964,46.879,0)*Rz(PI*.5)*S(.456,.935,.456),patina);
        b.box(m,V(k*6.059,13.824,6.041),V(1.561,18.431,1.531),bluestone);
        for(int r:{-1,1}){
            b.add(stoneLantern(lod),m*T(6.99*k,23.5,7.12*r)*S(1.841));
            b.add(stoneLantern(0),m*T(8*k,5.37,7.94*r)*S(1.52),.951);
        }
        invocation(b,m*T(4.19*k,46.64,0),4.82,14.33,0,k+4,lod,.67);
    }
    b.put(ringGeo(.192,44,9),m*T(-5.734,23.681,-5.631)*Ry(.67)*Rx(PI*.5)*S(2.238),lead);
}
const Batch& gateTail(int lod){
    return cached("gateTail"+str(lod),[&](Batch&b){
        Random r(2352);
        for(int k:{-1,1}){
            b.add(cached("chain-pier"+str(lod),[&](Batch&b){battlement(b,ident(),lod);}),T(k*48.23,0,72.649)*S(k,1,1));
            for(int j:{-1,1}){
                
                // Chevrons along the rear wall and three short strings of votive flags.
                invocation(b,T((29.86+5.83*j)*k,54.616,14.53),3.117,32.71,j<0?1:0,418+13*j+8*k,lod,.71);
                invocation(b,T((46.36+4.971*j)*k,58.783,16.447),3.674,37.31,j<0?0:1,112+j+5*k,lod,.717);
                if(j>0)invocation(b,T(18.69*k,45.185,14.529),2.301,19.61,0,194+12*k,lod,.54);
                // Stanchions behind the guardians. The chains physically wrap through both eyes.
                b.put(ringGeo(.254,41,10),T(k*19.943,j>0?40.173:9.39,13.87)*Rx(PI*.5)*S(1.363),patina);
            }
            b.put(ringGeo(.243,42,9),T(k*51.21,49.349,68.583)*Ry(.614*k)*Rx(PI*.5)*S(1.829),oxide);
            b.rod(V(k*51.21,49.349,68.583),V(k*48.231,46.77,72.649),.452,lead);
            for(int j=1;j<4;j+=2){
                v3 l=V(k*(23.261+7.24*j),53.83+j*4.47,14.98),h=V(k*(47.14+2.19*j),43.86+j*3.3,68.71);
                auto line=[&](float u){return mix(l,h,u)-Y*(4*u*(1-u)*(j*.741f+9.19f));};
                int n=23;
                for(int z=0;z<n;z++){
                    v3 a=line(float(z)/n),c=line((z+1.f)/n);
                    b.rod(a,c,.049,oxide,pin);
                    Mat t=T(mix(a,c,.5))*faceZ(cross(c-a,Y))*Rz(.073*sinf(z*1.09));
                    b.put(streamer(0),t*S(r.range(.564,1.471),r.range(1.69,4.45),2.89),
                        Surface(r.yes(.62)?0xf0c893:0xda2a1b,.64,.017,.183).map(r.yes(.51)?Ward:Manuscript,.754,.794).move(7,r.f()*6.f).shape(Charm,Q(1.1,1.92,.424,.37)));
                }
            }
        }
    });
}
void sparksInGate(Show&s,float opening,float heat,float flash,float pulse,int lod){
    s.b.add(gateTail(lod));
    for(int k:{-1,1}){
        s.lamp(V(46.7*k,27.226,79.932),0xff6023,413.3,2.8,27);
        s.lamp(V(39.17*k,13.73,77.44),0xff5719,133.8,1.86,32);
        s.lamp(V(33.683*k,7.365,70.22),0x528fff,193,2.6,32);
        for(int j=0;j<28;j++){
            float t=s.t+TAU*rnd(j*14+456),h=rnd(j+k+394);
            v3 p=V(k*(11+3.993*sinf(t*.406)+rnd(j*12+99)*11),1.061+h*3,20.35+61*rnd(j*7));
            s.mote(p,rnd(21+j)*7+4.5,V(.065,.182,.213),.137+h*.119,5);
        }
    }
    if(heat>0){
        float a=sat(heat+.35*pulse),x=16.111*opening*(1.-.068*opening);
        for(int k:{-1,1}){
            v3 n=point(doorRoot(k,opening),V(k*.061,22,1.321));
            s.mote(n,.217+.877*pulse,V(1,.192,.012)*1.86f*a,1,3,Y*43.11f);
            s.mote(n,1.14f+2.04f*pulse,V(1,.136,.014)*.58f*a,1,3,Y*43.11f);
            embers(s,V(n.x,18.938,n.z+2),V(2.04,37.93,5.09),656,.061,4.211,1.3+1.817*pulse,182+k);
        }
    }
    for(int k:{-1,1}){
        embers(s,V(k*23.04,23.13,29.21),V(11.71,45.63,12.45),1401,.061,2.06,1.497+heat,2371+k);
    }
    s.w.custom[4]=Q(1.769,3.17,0,0);
    shafts(s,opening,.61+.97*pulse);
    cloudBank(s,.026+flash*.013,.843,2.389,V(.026,.062,.104),1.44);
}
}
