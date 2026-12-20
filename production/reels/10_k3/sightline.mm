#include "maps.h"
#include "shots.h"
// Preflight the centre ray through the original meshes, before wind/cloth shaders.
// Used to catch collision with the architecture on very fast crane moves.
static void probeRay(const Show&s,float x){
    auto e=s.eye;
    auto d=norm(s.target-s.eye);
    float nearest=1e7;
    int id=-1;v3 org=O;
    for(auto& entry:s.b.items){
        auto g=assets.all[entry.mesh];
        auto& ob=entry.ob;
        if(ob.origin.w>199.9&&ob.origin.w<300||ob.origin.w>399.9)continue;
        auto base=ob.origin.xyz;
        auto scale=max(len(ob.bx.xyz),max(len(ob.by.xyz),len(ob.bz.xyz)));
        if(!std::isfinite(scale)||scale<.00001)continue;
        Mat m=basis(ob.bx.xyz,ob.by.xyz,ob.bz.xyz,base);
        auto c=point(m,g->center)-e;
        float along=dot(d,c);
        float radius=g->radius*scale;
        if(along+radius<0||along-radius>nearest||dot(c,c)-along*along>radius*radius+.003)continue;
        auto& idx=g->idx;
        for(int j=0;j+2<idx.size();j+=3){
            auto a=point(m,g->v[idx[j]].pos.xyz);
            auto ab=point(m,g->v[idx[j+1]].pos.xyz)-a;
            auto ac=point(m,g->v[idx[j+2]].pos.xyz)-a;
            auto normal=cross(ab,ac);
            float det=dot(normal,d);
            if(fabsf(det)<.0000001)continue;
            auto ray=a-e;
            float z=dot(ray,normal)/det;
            if(z<.0001||z>nearest)continue;
            auto q=cross(d,ray);
            float v=dot(q,ab)/det;
            float u=-dot(q,ac)/det;
            if(v<0||u<0||u+v>1)continue;
            nearest=z;id=entry.mesh;org=base;
        }
    }
    string key;
    if(id!=-1)for(auto& k:assets.pool)if(k.second->id==id)key=k.first;
    printf("%.2f %9.4f   %8.2f %8.2f %8.2f   %-17s   %8.2f %8.2f %8.2f\n",x,nearest,e.x,e.y,e.z,key.c_str(),org.x,org.y,org.z);
}
int main(int argc,const char**argv){
    primitives();
    float a=atof(argv[1]),b=argc>2?atof(argv[2]):a,inc=argc>3?atof(argv[3]):1;
    for(float i=a;i<=b;i+=inc){
        Show s;
        stage(s,(i+.19)/24.f);
        probeRay(s,i);
    }
}
