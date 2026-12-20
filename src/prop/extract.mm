// Use the archived C01 identities rather than a reconstructed approximation.
#include "../../production/reels/02_c3/metal.h"
#include "../../production/reels/02_c3/shots.h"
#include <map>
#include <iostream>
using namespace std;
string surface(const Object&o,int index){
    int k=int(o.origin.w),tex=int(o.tint.w);
    if(k==PaperArt){
        if(o.data.x<0)return "Silk"+str(lround(o.data.y));
        if(o.data.x>0)return "Vermilion";
        return o.data.w>.01?"Wing":"Paper";
    }
    if(k==Plume)return "Dew";
    if(k==Flame)return "Fire";
    if(k==Emitter)return "Ember";
    if(k==Rice)return o.param.x>.34?"Wax":"WaxBeads";
    if(tex==Teak&&index==0)return "Wood";
    if(tex==BronzeOx)return "Brass";
    if(tex==Rust)return o.param.y>.71?"Leaf":"Bamboo";
    if(o.param.z>.24&&o.param.y>.45)return "Filigree";
    return o.param.z>0?"Knot":"Wick";
}
int main(int argc,const char**argv){
    @autoreleasepool{
        primitives();
        Show s;
        film::clock(s,1963.f/24.f);
        quay::original(s,T(0,.0025,0)*Ry(.131),.947f,2,true);
        map<string,Mesh> groups;
        map<string,Object> mats;map<string,int> count;
        int j=0;
        for(auto &e:s.b.items){
            auto& o=e.ob;
            string id=surface(o,j++);
            auto &group=groups[id];mats[id]=o;count[id]++;
            auto *patch=assets.all[e.mesh];
            Mat m=basis(o.bx.xyz,o.by.xyz,o.bz.xyz,o.origin.xyz);
            int begin=group.idx.size();
            group.append(*patch,m);
            if(simd_determinant(m)<0)for(auto i=begin;i+2<group.idx.size();i+=3)swap(group.idx[i+1],group.idx[i+2]);
        }
        long total=0,verts=0;
        ofstream mfile("cache/prop/materials.tsv");
        for(auto&[name,g]:groups){
            auto &o=mats.at(name);
            auto b="cache/prop/"+name;
            ofstream pos(b+".v",ios::binary),idx(b+".i",ios::binary);
            pos.write((char*)g.v.data(),g.v.size()*sizeof(Vtx));idx.write((char*)g.idx.data(),g.idx.size()*4);
            total+=g.idx.size()/3;verts+=g.v.size();
            mfile<<name<<"\t"<<count[name]<<"\t"<<o.tint.x<<"\t"<<o.tint.y<<"\t"<<o.tint.z<<"\t"<<o.param.x<<"\t"<<o.param.y<<"\t"<<o.param.z<<"\t"<<o.data.x<<"\t"<<o.data.y<<"\t"<<o.data.z<<"\t"<<o.data.w<<"\n";
            cerr<<name<<" "<<count[name]<<" entries  "<<g.v.size()<<" verts  "<<g.idx.size()/3<<" triangles\n";
        }
        cerr<<"Included "<<j<<" instances. "<<verts<<" vertices. "<<total<<" triangles.\n";
    }
}
