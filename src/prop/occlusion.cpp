// Ambient occlusion and soft visibility at both sides of each thin sheet.
#include <cmath>
#include <fstream>
#include <iostream>
#include <algorithm>
#include <numeric>
#include <vector>
#include <simd/simd.h>
#include <dispatch/dispatch.h>
#include <cstdint>
using namespace std;
using Vec=simd_float3;
Vec load(const float *a){return Vec{a[0],a[1],a[2]};}
struct Sample{Vec p,n;};
struct Face{Vec p,a,b,mid;};
struct Tree{Vec lo,hi;int count,start,left,right;};
vector<Tree> bvh;
vector<Face> triangles;
vector<Sample> samplepoints;
struct Term{unsigned char a[8];};
vector<Term> result;
int build(int start,int end){
    int idx=bvh.size();bvh.emplace_back();
    Tree n;
    n.lo={4,4,4};n.hi=-n.lo;n.start=start;n.count=end-start;
    for(int i=start;i<end;++i){
        const auto&t=triangles[i];
        n.lo=simd_min(n.lo,t.p+simd_min(Vec{0,0,0},simd_min(t.a,t.b)));
        n.hi=simd_max(n.hi,t.p+simd_max(Vec{0,0,0},simd_max(t.a,t.b)));
    }
    n.lo-=.0000001f;n.hi+=.0000001f;
    if(n.count>6){
        Vec span=n.hi-n.lo;
        int axis=span.x>span.y?0:1;if(span.z>span[axis])axis=2;
        int m=(start+end)/2;
        nth_element(triangles.begin()+start,triangles.begin()+m,triangles.begin()+end,[axis](auto &a,auto &b){return a.mid[axis]<b.mid[axis];});
        n.count=0;n.left=build(start,m);n.right=build(m,end);
    }
    bvh[idx]=n;
    return idx;
}
inline float trace(Vec o,Vec dir,float end){
    Vec inv=1.f/(dir+Vec{1.4e-12f,1.6e-12f,1.71e-12f});
    int stk[48],top=0;stk[top++]=0;
    while(top){
        const Tree&n=bvh[stk[--top]];
        Vec a=(n.lo-o)*inv,b=(n.hi-o)*inv;
        Vec lo=simd_min(a,b),hi=simd_max(a,b);
        if(max(max(lo.x,lo.y),max(0.f,lo.z))>min(min(hi.x,hi.y),min(end,hi.z)))continue;
        if(n.count==0){stk[top++]=n.left;stk[top++]=n.right;continue;}
        for(int i=n.start;i<n.start+n.count;i++){
            auto&t=triangles[i];
            Vec p=simd_cross(dir,t.b);
            float det=simd_dot(t.a,p);
            if(fabsf(det)<1.e-15f)continue;
            Vec s=o-t.p;
            float u=simd_dot(s,p)/det;
            if(u>1||u<0)continue;
            Vec q=simd_cross(s,t.a);
            float v=simd_dot(dir,q)/det;
            if(v<0||u+v>1)continue;
            float h=simd_dot(t.b,q)/det;
            if(h>1.1e-5f&&h<end)end=h;
        }
    }
    return end;
}
unsigned char quantize(float x){return (unsigned char)(clamp(x,0.f,1.f)*255.f+.5f);}
static Vec disk[192];
void evaluate(int i){
    Sample V=samplepoints[i];
    for(int f=0;f<2;f++){
        Vec N=V.n*(f?-1.f:1.f);
        Vec up=fabsf(N.y)>.95f?Vec{1,0,0}:Vec{0,1,0};
        Vec T=simd_normalize(simd_cross(up,N)),B=simd_cross(N,T);
        Vec O=V.p+N*3.7e-5f;
        float total=0;
        for(auto d:disk){
            Vec r=T*d.x+B*d.y+N*d.z;
            float z=trace(O,r,.105f);
            float w=z/.105f;
            total+=sqrtf(w)*(1.818f-.818f*w);
        }
        result[i].a[f*4]=quantize(total/192.f);
        auto light=[&](Vec P,float radius){
            float v=0;
            for(int k=0;k<28;k++){
                Vec q=disk[(k*127+36)%192];
                Vec L=(P+radius*q*Vec{1.f,1.3f,k%2==0?1.f:-1.f})-O;
                float d=simd_length(L);
                if(simd_dot(L,N)<-1.e-5f)continue;
                v+=trace(O,L/d,d)>.9987f*d?1.f:0.f;
            }
            return quantize(v/28.f);
        };
        result[i].a[f*4+1]=light(Vec{0,.123f,0},.0081f);
        result[i].a[f*4+2]=light(Vec{-.38f,.54f,.34f},.102f);
        result[i].a[f*4+3]=light(Vec{.21f,.407f,-.56f},.119f);
    }
}
int main(){
    ifstream s("cache/prop/trace.in",ios::binary);
    unsigned counts[2];s.read((char*)counts,8);
    for(unsigned i=0;i<counts[0];i++){
        float v[6];s.read((char*)v,sizeof(v));
        samplepoints.push_back({load(v),load(v+3)});
    }
    for(unsigned i=0;i<counts[1];i++){
        unsigned elem[3];s.read((char*)elem,12);
        auto a=samplepoints.at(elem[0]).p,b=samplepoints.at(elem[1]).p,c=samplepoints.at(elem[2]).p;
        triangles.push_back({a,b-a,c-a,(a+b+c)/3.f});
    }
    if(!s||samplepoints.empty()||triangles.empty())return 1;
    build(0,triangles.size());
    result.resize(samplepoints.size());
    for(int k=0;k<192;k++){
        float w=(k+.5f)/192.f;
        float t=k*2.3999632f;
        disk[k]={sqrtf(w)*cosf(t),sqrtf(w)*sinf(t),sqrtf(1-w)};
    }
    cerr<<"Trace "<<samplepoints.size()<<" vertices and "<<triangles.size()<<" faces on "<<bvh.size()<<" nodes\n";
    dispatch_apply((samplepoints.size()+127)/128,dispatch_get_global_queue(QOS_CLASS_UTILITY,0),^(size_t b){
        for(int i=128*b;i<min(size_t(128*(b+1)),samplepoints.size());i++)evaluate(i);
    });
    ofstream out("cache/prop/shade.bin",ios::binary);
    out.write((char*)result.data(),result.size()*sizeof(Term));
    cerr<<"Complete\n";
}
