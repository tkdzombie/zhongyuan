#pragma once
#include "common.h"
#include <string>
#include <cstring>
#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <cstdint>
#include <algorithm>
#include <utility>
#include <unordered_map>
#include <map>
#include <vector>
#include <array>
#include <functional>
#include <fstream>
#include <sstream>
#include <type_traits>
#include <numeric>
#include <cassert>
#include <chrono>
#include <memory>

using std::string;
using std::vector;
using std::array;
using std::map;
using std::max;
using std::min;
using v2=float2;
using v3=float3;
using v4=float4;
using Mat=simd_float4x4;
constexpr float PI=3.14159265359f, TAU=2*PI, DEG=PI/180.f;
constexpr v3 X={1,0,0},Y={0,1,0},Z={0,0,1},O={0,0,0},White={1,1,1};
inline float sat(float x){return std::clamp(x,0.f,1.f);}
inline float frac(float x){return x-floorf(x);}
inline float sq(float x){return x*x;}
inline float cu(float x){return x*x*x;}
inline float ease(float t){t=sat(t);return t*t*(3-2*t);}
inline float ss(float x,float a,float b){return ease((x-a)/(b-a));}
inline float fade(float x,float a,float b,float c,float d){return ss(x,a,b)*ss(x,d,c);}
inline float pulse(float x,float a,float w){return expf(-sq((x-a)/w));}
template<class T> inline T mix(T a,T b,float t){return a+(b-a)*t;}
inline v3 mix(v3 a,v3 b,float t){return a+(b-a)*t;}
inline v3 vec(float f){return White*f;}
inline v4 vec4(v3 a,float b){return simd_make_float4(a,b);}
inline float dot(v3 a,v3 b){return simd_dot(a,b);}
inline v3 cross(v3 a,v3 b){return simd_cross(a,b);}
inline float len(v3 a){return simd_length(a);}
inline v3 norm(v3 a){float d2=dot(a,a);return d2<1e-18f?Y:a*simd_rsqrt(d2);}
inline v3 rgb(unsigned c){return v3{float((c>>16)&255),float((c>>8)&255),float(c&255)}/255.f;}
inline v3 lin(unsigned c){auto a=rgb(c);return a*a*(.74f+.26f*a);}
inline uint hash1(uint a){a^=a>>16;a*=0x7feb352dU;a^=a>>15;a*=0x846ca68bU;return a^(a>>16);}
inline float rnd(uint k){return float(hash1(k)>>8)*(1.f/16777216.f);}
struct Random {
    uint x;
    explicit Random(uint s=123):x(s){}
    float f(){return rnd(++x);}
    float range(float a,float b){return mix(a,b,f());}
    int rint(int n){return int(f()*n);}
    bool yes(float a){return f()<a;}
    v3 box(v3 size){return v3{f()-.5f,f()-.5f,f()-.5f}*size;}
    v3 ball(){float a=TAU*f(),y=range(-1,1);return v3{cosf(a),0,sinf(a)}*sqrtf(1-y*y)+Y*y;}
};
inline float hnoise(float x,float y,int seed=0){
    int i=floorf(x),j=floorf(y);
    float u=ease(x-i),v=ease(y-j);uint m=uint(i)*17747U+uint(j)*37U+seed;
    return mix(mix(rnd(m),rnd(m+17747),u),mix(rnd(m+37),rnd(m+17784),u),v);
}
inline float fbm(float x,float y,int n=5,int seed=0){
    float s=0,a=.5;
    for(int i=0;i<n;++i){s+=hnoise(x,y,seed)*a;a*=.51f;float b=1.62f*x+1.26f*y;y=1.62f*y-1.26f*x+3.83f;x=b+6.3f;}
    return s;
}
inline Mat operator*(Mat a,Mat b){return simd_mul(a,b);}
inline v4 operator*(Mat a,v4 b){return simd_mul(a,b);}
inline Mat ident(){return matrix_identity_float4x4;}
inline Mat basis(v3 x,v3 y,v3 z,v3 p=O){return Mat{vec4(x,0),vec4(y,0),vec4(z,0),vec4(p,1)};}
inline Mat T(v3 p){return basis(X,Y,Z,p);}
inline Mat T(float x,float y,float z){return T(v3{x,y,z});}
inline Mat S(v3 s){return basis(s.x*X,s.y*Y,s.z*Z);}
inline Mat S(float x,float y,float z){return S(v3{x,y,z});}
inline Mat S(float s){return S(vec(s));}
inline Mat Rx(float a){float c=cosf(a),s=sinf(a);return basis(X,Y*c+Z*s,Z*c-Y*s);}
inline Mat Ry(float a){float c=cosf(a),s=sinf(a);return basis(X*c-Z*s,Y,Z*c+X*s);}
inline Mat Rz(float a){float c=cosf(a),s=sinf(a);return basis(X*c+Y*s,Y*c-X*s,Z);}
inline Mat axis(v3 axis,float a){return simd_matrix4x4(simd_quaternion(a,norm(axis)));}
inline v3 point(Mat m,v3 v=O){return (m*vec4(v,1)).xyz;}
inline v3 dir(Mat m,v3 v){return (m*vec4(v,0)).xyz;}
inline Mat faceZ(v3 z,v3 up=Y){z=norm(z);v3 x=norm(cross(fabsf(dot(z,up))>.999f?X:up,z));return basis(x,cross(z,x),z);}
inline Mat faceY(v3 y){y=norm(y);v3 x=norm(cross(y,fabsf(y.z)>.998f?X:Z));return basis(x,y,cross(x,y));}
template<class T> T bez(T a,T b,T c,T d,float t){float u=1-t;return a*cu(u)+3*b*sq(u)*t+3*c*u*sq(t)+d*cu(t);}
template<typename Q> Q spline(const vector<Q>& p,float t){
    if(p.size()==1)return p[0];
    float a=sat(t)*(p.size()-1);int j=min(int(p.size()-2),int(a));float u=a-j;
    Q b=p[j],c=p[j+1],m=j==0?c-b:(c-p[j-1])*.5f,n=j+2==p.size()?c-b:(p[j+2]-b)*.5f;
    return b+(m+(3*(c-b)-2*m-n+(2*(b-c)+m+n)*u)*u)*u;
}
inline v3 path(std::initializer_list<v3> p,float t){return spline(vector<v3>(p),t);}
struct Surface {
    v3 tint;
    float rough=.54f,metal=0,glow=0,bump=.65f;
    int tex=0,kind=0,anim=0;
    float blend=1.f,seed=0;
    v4 uv={1,1,0,0},data={0,0,0,0};
    Surface(unsigned col=0xffffff,float rough=.54,float metal=0,float glow=0):tint(lin(col)),rough(rough),metal(metal),glow(glow){}
    Surface(v3 col,float rough=.54,float metal=0,float glow=0):tint(col),rough(rough),metal(metal),glow(glow){}
    Surface map(int t,float r=1,float b=.65,float u=1,float v=1)const{auto m=*this;m.tex=t;m.blend=r;m.bump=b;m.uv={u,v,0,0};return m;}
    Surface shape(int k,v4 p={0,0,0,0})const{auto m=*this;m.kind=k;m.data=p;return m;}
    Surface move(int a,float s=0)const{auto m=*this;m.anim=a;m.seed=s;return m;}
    Surface emit(float g)const{auto m=*this;m.glow=g;return m;}
    Surface seedAt(float s)const{auto m=*this;m.seed=s;return m;}
    Surface texUV(v4 p)const{auto m=*this;m.uv=p;return m;}
    Surface scale(float f)const{auto m=*this;m.tint*=f;return m;}
    Surface hue(v3 f)const{auto m=*this;m.tint*=f;return m;}
};
inline Surface fire(unsigned col,float s){return Surface(col,1,0,s).shape(Emitter);}
const Surface gold=Surface(0xffc375,.29,.89).map(Rust,.24,.34);
const Surface brass=Surface(0xdf8e43,.37,.83).map(BronzeOx,.31,.55);
const Surface iron=Surface(0x545b60,.36,.86).map(Rust,.35,.73);
const Surface black=Surface(0x19171a,.37,.34).map(Basalt,.22,.34);
const Surface jade=Surface(0x438077,.20,.29).map(Marble,.36,.31);
const Surface redWood=Surface(0xbe3920,.37,.18).map(Flake,.39,.41);
const Surface timber=Surface(0x8c5334,.42,.02).map(Teak,.47,.49);
const Surface granite=Surface(0xc7c4b7,.51,.07).map(Stone,.8,.68);
struct Mesh {
    vector<Vtx> v;
    vector<uint> idx;
    v3 center=O;
    float radius=0;
    int id=-1;
    void bounds(){
        v3 lo=vec(1e10f),hi=-lo;
        for(auto &a:v){lo=simd_min(lo,a.pos.xyz);hi=simd_max(hi,a.pos.xyz);}
        center=(lo+hi)*.5f;radius=len(hi-lo)*.5f;
    }
    uint vert(v3 p,v3 n,float u,float w){v.push_back({vec4(p,u),vec4(n,w)});return uint(v.size()-1);}
    void tri(uint a,uint b,uint c){idx.push_back(a);idx.push_back(b);idx.push_back(c);}
    void quad(uint a,uint b,uint c,uint d){tri(a,b,c);tri(a,c,d);}
    void plane(v3 a,v3 b,v3 c,v3 d,float u=1,float w=1){
        v3 n=norm(cross(b-a,d-a));uint k=vert(a,n,0,w);vert(b,n,u,w);vert(c,n,u,0);vert(d,n,0,0);
        quad(k,k+1,k+2,k+3);
    }
    void flatTri(v3 a,v3 b,v3 c,v2 ta={0,0},v2 tb={1,0},v2 tc={.5f,1}){
        v3 n=norm(cross(b-a,c-a));uint k=vert(a,n,ta.x,ta.y);vert(b,n,tb.x,tb.y);vert(c,n,tc.x,tc.y);tri(k,k+1,k+2);
    }
    // A surface is parameterised left-to-right, then bottom-to-top.
    template<class F> void sheet(int nx,int ny,F fn,float us=1,float vs=1,bool invert=false){
        uint k=v.size();v.reserve(k+(nx+1)*(ny+1));idx.reserve(idx.size()+nx*ny*6);
        for(int j=0;j<=ny;j++)for(int i=0;i<=nx;i++){
            float u=float(i)/nx,w=float(j)/ny;v3 p=fn(u,w);
            uint t=vert(p,O,u*us,(1-w)*vs);
            if(i*j){uint a=t-nx-2;if(invert)quad(a,t-1,t,a+1);else quad(a,a+1,t,t-1);}
        }
        for(int j=0;j<=ny;j++)for(int i=0;i<=nx;i++){
            uint q=k+j*(nx+1)+i;
            v3 dx=v[q+(i<nx)].pos.xyz-v[q-(i>0)].pos.xyz;
            v3 dy=v[q+(j<ny)*(nx+1)].pos.xyz-v[q-(j>0)*(nx+1)].pos.xyz;
            v[q].normal.xyz=norm(cross(dx,dy))*(invert?-1.f:1.f);
        }
    }
    void append(const Mesh& other, Mat m){
        uint b=v.size();
        auto im=simd_transpose(simd_inverse(m));
        for(auto a:other.v)vert(point(m,a.pos.xyz),norm(dir(im,a.normal.xyz)),a.pos.w,a.normal.w);
        for(auto i:other.idx)idx.push_back(b+i);
    }
};
using Geo=Mesh*;
struct Assets {
    std::unordered_map<string,std::unique_ptr<Mesh>> pool;
    vector<Geo> all;
    Geo make(const string& key,std::function<void(Mesh&)> func){
        auto &h=pool[key];if(h)return h.get();
        h=std::make_unique<Mesh>();func(*h);h->bounds();h->id=all.size();all.push_back(h.get());return h.get();
    }
} assets;
Geo cube,plane,disk,sph,ball,pearl,roundPost,post,pin,cylinder,torus;
Geo makeBall(int n){
    return assets.make("sphere"+std::to_string(n),[&](Mesh&m){
        int h=max(3,n/2);
        for(int j=0;j<=h;j++)for(int i=0;i<=n;i++){
            float u=float(i)/n,w=float(j)/h,a=(u-.5f)*TAU,b=(w-.5f)*PI;
            v3 pos={sinf(a)*cosf(b),sinf(b),cosf(a)*cosf(b)};
            uint q=m.vert(pos,pos,u,1-w);
            if(i*j)m.quad(q-n-2,q-n-1,q,q-1);
        }
    });
}
Geo lathe(const string& key,const vector<v2>& params,int n=48,bool closed=false,int smooth=1){
    return assets.make(key,[&](Mesh&m){
        vector<v2> p=params;
        if(smooth>1){p.clear();int count=smooth*(params.size()-1);for(int i=0;i<=count;i++)p.push_back(spline(params,float(i)/count));}
        vector<float> arcs(p.size());for(int j=1;j<p.size();j++)arcs[j]=arcs[j-1]+simd_length(p[j]-p[j-1]);
        for(int j=0;j<p.size();j++){
            auto r=p[j];
            auto tan=simd_normalize(p[min(j+1,int(p.size())-1)]-p[max(j-1,0)]);
            for(int i=0;i<=n;i++){
                float u=float(i)/n,a=(u-.5f)*TAU;v3 h={sinf(a),0,cosf(a)};
                uint q=m.vert(r.x*h+r.y*Y,h*tan.y-Y*tan.x,u,1-arcs[j]/arcs.back());
                if(i*j)m.quad(q-n-2,q-n-1,q,q-1);
            }
        }
        if(closed)for(int j=0;j<2;j++){
            v2 t=j?p.back():p.front();v3 nrm=j?Y:-Y;
            uint a=m.vert(t.y*Y,nrm,.5,.5);
            for(int i=0;i<=n;i++){float b=TAU*i/n;v3 h={sinf(b),0,cosf(b)};uint q=m.vert(h*t.x+Y*t.y,nrm,.5+.5*h.x,.5+.5*h.z);if(i)m.tri(a,q-j,q-1+j);}
        }
    });
}
Geo ringGeo(float r,int sides=64,int n=10){
    return assets.make("ring"+std::to_string(r)+"s"+std::to_string(sides)+"n"+std::to_string(n),[&](Mesh&m){
        m.sheet(sides,n,[&](float u,float v){float a=u*TAU,b=v*TAU;return v3{sinf(a),0,cosf(a)}*(1+r*cosf(b))+Y*(r*sinf(b));});
    });
}
template<class P,class R> void sweep(Mesh&m,int seg,int sides,P fun,R rad,bool cap=false,float repeat=1){
    v3 e=O;
    for(int i=0;i<=seg;i++){
        float t=float(i)/seg,d=1.f/(seg*2);
        v3 p=fun(t),a=norm(fun(min(1.f,t+d))-fun(max(0.f,t-d)));
        if(!i)e=norm(cross(a,fabsf(dot(a,Z))>.995f?Y:Z));
        e=norm(e-a*dot(a,e));v3 b=cross(e,a);
        for(int j=0;j<=sides;j++){
            float u=float(j)/sides,k=u*TAU;
            v3 nm=sinf(k)*e+cosf(k)*b;
            uint q=m.vert(p+nm*rad(t),nm,u,(1-t)*repeat);
            if(i*j)m.quad(q-sides-2,q-sides-1,q,q-1);
        }
        if(i==0&&cap){for(int j=1;j<sides-1;j++){uint q=m.v.size()-sides-1;m.tri(q,q+j+1,q+j);}}
        if(i==seg&&cap){for(int j=1;j<sides-1;j++){uint q=m.v.size()-sides-1;m.tri(q,q+j,q+j+1);}}
    }
}
template<class P> void tube(Mesh&m,int seg,int sides,P fn,float r){sweep(m,seg,sides,fn,[=](float){return r;});}
void primitives(){
    cube=assets.make("_cube",[](Mesh&m){
        for(v3 n:{X,-X,Y,-Y,Z,-Z}){
            v3 x=norm(cross(fabsf(n.y)>.9f?Z:Y,n)),y=cross(n,x);
            m.plane((n-x-y)*.5f,(n+x-y)*.5f,(n+x+y)*.5f,(n-x+y)*.5f);
        }
    });
    plane=assets.make("_plane",[](Mesh&m){m.plane({-.5,-.5,0},{.5,-.5,0},{.5,.5,0},{-.5,.5,0});});
    sph=makeBall(64);ball=makeBall(22);pearl=makeBall(10);
    pin=lathe("_pin",{v2{1,-.5},v2{1,.5}},6,true);
    post=lathe("_post",{v2{1,-.5},v2{1,.5}},14,true);
    roundPost=lathe("_roundPost",{v2{1,-.5},v2{1,.5}},32,true);
    cylinder=lathe("_cyl",{v2{.96,-.5},v2{.99,-.497},v2{1,-.49},v2{1,.49},v2{.99,.497},v2{.96,.5}},64,true);
    disk=lathe("_disk",{v2{1,-.5},v2{1,.5}},64,true);
    torus=ringGeo(.055f);
}
struct Entry {int mesh;Object ob;};
struct Batch {
    vector<Entry> items;
    void put(Geo mesh,Mat m,Surface s){
        Object p;
        p.bx=vec4(m.columns[0].xyz,s.blend);p.by=vec4(m.columns[1].xyz,s.seed);p.bz=vec4(m.columns[2].xyz,float(s.anim));p.origin=vec4(m.columns[3].xyz,float(s.kind));
        p.tint=vec4(s.tint,float(s.tex));p.param={s.rough,s.metal,s.glow,s.bump};p.tile=s.uv;p.data=s.data;
        items.push_back({mesh->id,p});
    }
    void add(const Batch& other,Mat m=ident(),float power=1,float opacity=1){
        for(auto &ent:other.items){
            Object p=ent.ob;
            p.bx.xyz=dir(m,p.bx.xyz);p.by.xyz=dir(m,p.by.xyz);p.bz.xyz=dir(m,p.bz.xyz);
            p.origin.xyz=point(m,p.origin.xyz);p.param.z*=power;p.tint.xyz*=opacity;
            items.push_back({ent.mesh,p});
        }
    }
    void box(v3 c,v3 size,Surface s){put(cube,T(c)*S(size),s);}
    void box(Mat m,v3 c,v3 size,Surface s){put(cube,m*T(c)*S(size),s);}
    void orb(v3 c,float size,Surface s,Geo g=nullptr){put(g?g:ball,T(c)*S(size),s);}
    void rod(v3 a,v3 b,float r,Surface s,Geo g=nullptr){
        v3 d=b-a;if(dot(d,d)<1.e-10f)return;
        put(g?g:post,T((a+b)*.5f)*faceY(d)*S(r,len(d),r),s);
    }
    void beam(v3 a,v3 b,float w,float h,Surface s){
        v3 d=b-a;if(dot(d,d)<1.e-10f)return;
        put(cube,T((a+b)*.5f)*faceZ(d)*S(w,h,len(d)),s);
    }
    void hoop(v3 c,float r,float thickness,Surface s,int steps=64,int sides=8){
        put(ringGeo(thickness,steps,sides),T(c)*S(r),s);
    }
};
struct Show {
    int shot=0,act=0;
    float t=0,dur=1,local=0,u=0,beat=0,master=1,shake=0;
    uint frame=0;
    v3 eye={0,1,4},target={0,1,0},vertical=Y;
    float fov=62,roll=0,focus=0,lensRadius=0,near=.035f;
    float shutter=.46f;
    World w{};
    Batch b;
    vector<Mote> dust;
    bool water=false;
    void lamp(v3 p,v3 color,float power,float minRadius,float range=0){
        if(w.nlight>=MAXLIGHTS)return;
        w.lights[w.nlight++]={vec4(p,minRadius),vec4(color*power,range>0?range:sqrtf(power/.01f))};
    }
    void lamp(v3 p,unsigned col,float power,float minRadius,float range=0){lamp(p,lin(col),power,minRadius,range);}
    void cone(int slot,int id,v3 toward,float halfTan,float radius,float nearClip=.09f,float strength=1){
        if(slot<0||slot>1||id<0||id>=w.nlight)return;
        v3 p=w.lights[id].pos.xyz;
        v3 z=norm(toward-p),x=norm(cross(fabsf(z.y)>.99?Z:Y,z)),y=cross(z,x);
        w.practical[slot]={vec4(p,id+1),vec4(x/halfTan,nearClip),vec4(y/halfTan,radius),vec4(z,strength)};
    }
    void mote(v3 p,float r,v3 col,float opacity=1,int type=0,v3 vec=O){
        dust.push_back({vec4(p,r),vec4(vec,float(type)),vec4(col,opacity)});
    }
    void look(v3 p,v3 q,float angle=62,float bank=0,float f=0,float aperture=0){
        eye=p;target=q;fov=angle;roll=bank;focus=f;lensRadius=aperture;
    }
    void shadow(v3 p,float span,float depth=0){
        v3 z=norm(w.sun.xyz),x=norm(cross(fabsf(z.y)>.99?Z:Y,z)),y=cross(z,x);
        w.shC=vec4(p,span);w.shX=vec4(x/span,1);w.shY=vec4(y/span,1);w.shZ=vec4(z/(depth>0?depth:span*4),1);
    }
    void defaults(){
        w={};
        w.sun=vec4(norm(v3{-.48f,.57f,-.72f}),.018f);
        w.key={1.21,1.72,2.2,1.04};w.dome={.26,.42,.61,0};w.soil={.044,.048,.066,0};
        w.haze={.047,.10,.158,.0055};w.fog={.058,2,.53,0};
        w.wind={.46,.01,-.28,1};w.env={CityNight,0,1,1};w.sky={.9,.5,.8,0};
        w.zenith={.009,.028,.061,0};w.horizon={.12,.25,.38,0};
        w.water={0,.26,.7,0};w.ocean={1,.84,.55,.67};w.seaColor={.004,.017,.028,1};
        w.grade={1,1,1,1};w.lens={4,0,.68,0};w.bloom={.168,.06,.35,.13};w.film={1,.22,.72,.007};
        w.filter={0,0,0,0};w.storm={0,0,0,0};
        shadow(v3{0,0,0},55);
    }
};
