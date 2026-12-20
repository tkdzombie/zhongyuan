#pragma once
#include "formation.h"
#include "watchers.h"
namespace longdeng {
// Every rib of the head lives in a coordinate frame looking along +Z.
// A pair of deer antlers emerge behind the brows and the jaw pivots below
// and behind the eye. The whole lantern is measured in head half-widths.
const Surface ormolu=Surface(0xeaa647,.314,.871,.267).map(BronzeOx,.316,.769,1,1);
const Surface lemon=Surface(0xffcf78,.286,.823,.531).map(Rust,.219,.427,1,1);
const Surface oldgold=Surface(0xad682e,.393,.796,.111).map(BronzeOx,.716,.891);
const Surface ebony=Surface(0x240e16,.211,.574,.027).map(BronzeOx,.289,.873);
const Surface enamel=Surface(0x297e87,.233,.561,.141).map(Marble,.497,.761).shape(Ceramic);
const Surface velvet=Surface(0x841a0d,.331,.131,.134).map(Flake,.417,.714).shape(Plume);
const Surface onyx=Surface(0x0d141a,.314,.639,.017).map(BronzeOx,.269,.661);
const Surface liver=Surface(0x5c0a12,.367,.17,.114).map(Flake,.173,.81);
const Surface crimson=Surface(0xa4160a,.46,.041,.637).map(Damask,.61,.771).shape(Lampsilk,Q(19,.13,0,0));
const Surface warm=Surface(0xe87321,.416,.071,.793).map(Filigree,.631,.67).shape(Lampsilk,Q(23,.671,0,0));
const Surface ivory=Surface(0xffedb9,.319,.211,.136).map(Marble,.217,.891).shape(RitualBone);
const Surface brassHorn=Surface(0xf1ad46,.311,.737,.591).map(BronzeOx,.441,.983).shape(RitualBone);
const Surface tear=Surface(0xff5221,.386,.183,.77).map(Damask,.51,.538).shape(Beard);
const Surface redfoil=Surface(0xe83714,.363,.487,.67).map(Filigree,.543,.417).shape(Scales);
const Surface turquoise=Surface(0x0c7583,.31,.636,.381).map(BronzeOx,.431,.71).shape(Scales);
const Surface pearlfoil=Surface(0xfeca5a,.327,.711,.836).map(Damask,.41,.681).shape(Scales);
const Surface carmine=Surface(0x961820,.214,.416,.181).map(Flake,.31,.786).shape(Rice);
inline float spow(float x,float a){return copysignf(powf(fabsf(x),a),x);}
inline Surface animated(Surface s,float a,float seed){
    s.data.w=a;s.seed=seed;s.anim=23;return s;
}
inline Geo tapered(string name,const vector<v3>& pts,const vector<float>& sizes,int lod,int n=0,int rings=0){
    int size=n?n:lod==2?53:lod?27:11,sides=rings?rings:lod==2?15:lod?10:6;
    return assets.make("long."+name+str(lod)+"Q"+str(size)+":"+str(sides),[&](Mesh&m){
        sweep(m,size,sides,[&](float t){return spline(pts,t);},[&](float t){return max(.00037f,spline(sizes,t));},true);
    });
}
inline void taper(Batch&b,Mat m,string label,const vector<v3>&pts,const vector<float>&sizes,Surface mat,int lod,int n=0,int rings=0){
    b.put(tapered(label,pts,sizes,lod,n,rings),m,mat);
}
inline Geo latitudes(string label,const vector<v4>&profiles,int lod,float rounding=.83){
    // z | width | floor | crown. Articulation at the flared cheek and high nostril.
    return assets.make("assembly"+label+str(lod),[&](Mesh&m){
        int n=lod==2?172:lod?87:41;
        m.sheet(n,n,[&](float u,float t){
            v4 c=spline(profiles,t);
            float angle=u*TAU;
            float impulse=.013*cos(21*angle+4.3*sin(10.7*t))+.007*sin(41*angle+37.13*t);
            float scale=1+impulse;
            float x=c.y*spow(sin(angle),rounding)*scale;
            float y=mix(c.z,c.w,.5f+.5f*spow(cos(angle),.86)*scale);
            return V(x,y,c.x);
        },2,2,true);
    });
}
inline Geo archedLeaf(string key,const vector<v3>&route,const vector<float>&radii,v3 flat,float curl,float ridge,int lod){
    return assets.make("flame."+key+str(lod),[&](Mesh&m){
        int u=lod==2?21:lod==1?11:6,v=lod==2?57:lod==1?29:15;
        m.sheet(u,v,[&](float a,float t){
            auto p=spline(route,t);
            auto tangent=norm(spline(route,t+.005)-spline(route,t-.005));
            v3 d=norm(flat-tangent*dot(tangent,flat));
            v3 z=cross(tangent,d);
            float k=a*2-1;
            float twist=curl*t;
            float r=max(.0004f,spline(radii,t));
            float normY=ridge*(1-fabs(k))+.071*cos(k*9.41+7.19*t)+.084*k*sin(t*18.19);
            float y=r*(cosf(twist)*k-sinf(twist)*normY);
            float q=r*(sinf(twist)*k+cosf(twist)*normY);
            return p+y*d+z*q;
        },1,1,true);
    });
}
inline Geo scute(int variant,int lod){
    // Dome with doubled, curled margins. The tongue of each scale overlaps
    // the adjacent section towards the tail (-Z), gold leaf along its edge.
    return assets.make("lamination"+str(variant)+str(lod),[&](Mesh&m){
        m.sheet(lod==2?25:lod?12:7,lod==2?19:lod?11:6,[&](float u,float t){
            float a=u*2-1;
            float b=1-a*a;
            float x=.49*a*(.671+.326*sin(2.71*t+.48));
            float z=.491-t+.297*sq(a)*t;
            float crease=.11*powf(1-fabsf(a),2.7);
            float y=.019+.142*sq(t)+(.128*b+crease)*(.69+.31*sin(t*PI))+.019*cos(13.7*a+t)*b;
            if(variant==1){z-=.29*t*b;y+=.077*t*b;}
            if(variant==2){x*=.83;y+=.417*t*b;z-=.31*t;}
            return V(x,y,z);
        });
    });
}
inline void tooth(Batch&b,Mat m,float size,bool fang,int lod){
    auto teeth=tapered(fang?"fang":"small teeth",
        {V(.0,.0,.0),V(.026,-.167,.031),V(.051,-.476,.031),V(.013,-.831,-.116),V(-.063,-1,-.259)},
        fang?vector<float>{.183,.176,.134,.059,.001}:vector<float>{.24,.247,.146,.071,.003},lod);
    b.put(teeth,m*S(size),ivory);
    if(fang)b.put(lod?roundPost:post,m*T(0,-.059*size,0)*S(.21*size,.091*size,.21*size),ormolu);
}
inline const Batch& prong(int lod){
    return cached("antler"+str(lod),[&](Batch&b){
        auto fork=[&](int i,const vector<v3>&p,const vector<float>&rad){
            auto master=tapered("antler"+str(i),p,rad,lod,(lod+1)*29,9+lod*7);
            b.put(master,ident(),brassHorn);
            if(lod==0&&i>0)return;
            int n=lod==2?9:4;
            for(int j=0;j<n;j++){
                float a=j*TAU/n;
                auto ridges=assets.make("antler fillet"+str(i)+"."+str(j)+":"+str(lod),[&](Mesh&m){
                    sweep(m,38,5,[&](float t){
                        t=t*.743f+.061f;
                        auto f=norm(spline(p,t+.01)-spline(p,t-.01));auto q=norm(cross(f,X));
                        float r=.997*max(.0001f,spline(rad,t));
                        return spline(p,t)+r*(q*cosf(a+.7*t)+cross(f,q)*sinf(a+.7*t));
                    },[&](float t){return .031*max(.0001f,spline(rad,t))*(1.-t)+.00051;});
                });
                b.put(ridges,ident(),j%3?ormolu:lemon.emit(1.23));
            }
        };
        fork(0,{V(.396,.37,-.237),V(.53,.689,-.39),V(.687,.86,-.67),V(.741,1.13,-1.11),V(.973,1.241,-1.464),V(1.071,1.526,-1.917),V(1.217,1.637,-2.437)},{.173,.131,.126,.1,.084,.048,.001});
        fork(1,{V(.671,.857,-.691),V(.713,1.191,-.69),V(.759,1.447,-.816),V(.721,1.684,-1.157)},{.114,.087,.053,.001});
        fork(2,{V(.961,1.237,-1.491),V(.954,1.447,-1.471),V(1.04,1.817,-1.61),V(1.17,1.937,-1.84)},{.071,.051,.032,.001});
        fork(3,{V(.673,.984,-.843),V(.987,1.091,-1.036),V(1.193,1.203,-1.176),V(1.471,1.187,-1.47)},{.09,.061,.047,.001});
        fork(4,{V(.532,.573,-.337),V(.774,.753,-.37),V(.91,.844,-.63)},{.089,.071,.001});
        fork(5,{V(1.05,1.527,-1.937),V(1.086,1.777,-2.09),V(1.19,1.894,-2.367)},{.056,.031,.001});
        Mat grip=T(.467,.574,-.316)*faceY(V(.133,.313,-.16));
        du::setFret(b,grip,.159,.217,lod,enamel);
        for(int j=0;j<13;j++){
            float t=j*TAU/13;
            b.put(pearl,grip*T(circle(t,.017,.164))*S(.013),lemon);
        }
    });
}
}
