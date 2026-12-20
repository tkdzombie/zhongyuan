#pragma once
// This view builds exactly the same scene graph as the feature's current working source.
// Sealed reel revisions remain available separately via replay.py.
#import <Cocoa/Cocoa.h>
#import <UniformTypeIdentifiers/UniformTypeIdentifiers.h>
#include <atomic>
#define main commandlineFilmEntry
#include "../poster/circle.mm"
#undef main
namespace studio {
enum Format {Feature=0, Sky=1, Portrait=2};
struct Pose {
    float yaw=0,pitch=0,zoom=1;
    v3 center=V(0,0,1);
    bool free() const{return fabs(yaw)+fabs(pitch)+fabs(zoom-1)+len(center-Z)>1e-5f;}
    void turn(float x,float y){
        yaw=std::remainder(yaw-3.97f*x,TAU);
        pitch=std::clamp(pitch+3.97f*y,-1.52f,1.52f);
    }
    void dolly(float step){zoom=std::clamp(zoom*expf(step),.021f,16.f);}
    void pan(float dx,float dy,float focal){
        v3 h=V(cosf(yaw),0,-sinf(yaw));
        v3 v=V(-sinf(yaw)*sinf(pitch),cosf(pitch),-cosf(yaw)*sinf(pitch));
        center+=(-dx*h+dy*v)*zoom*2.f*focal;
    }
};
struct Lighting {
    float azimuth=0,elevation=0,keyStops=0,lampStops=0,mist=1;
    bool embers=true;
    void place(Show& s)const{
        auto& g=s.w;
        if(fabs(azimuth)+fabs(elevation)>.001f){
            auto a=g.sun.xyz;
            float phi=atan2f(a.z,a.x)+azimuth*DEG;
            float h=std::clamp(asinf(std::clamp(a.y,-1.f,1.f))+elevation*DEG,-1.52f,1.52f);
            g.sun.xyz=V(cosf(phi)*cosf(h),sinf(h),sinf(phi)*cosf(h));
            s.shadow(g.shC.xyz,g.shC.w,1.f/max(1.e-7f,len(g.shZ.xyz)));
        }
        g.key.xyz*=exp2f(keyStops);
        for(int i=0;i<g.nlight;i++)g.lights[i].rgb.xyz*=exp2f(lampStops);
        g.fog.x*=mist;
        if(!embers)s.dust.clear();
    }
};
struct Frame {
    int group=Feature,f=9915,mode=0;
    Pose pose;
    float ev=0;
    bool allSharp=false,compare=false,moving=false;
    float split=.48f;
    Lighting light;
};
struct Lens {
    v3 origin,r,u,n,eye,right,up,front;
    float unit,near,halfTangent,aspect,focus,curvature;
    void apply(Show& s,const Frame& choice,int width,int height,int nSamples){
        const auto& p=choice.pose;
        aspect=float(width)/height;
        origin=s.eye;n=norm(s.target-s.eye);
        v3 a=norm(cross(n,s.vertical)),b=cross(a,n);
        float ang=s.roll*DEG;r=a*cosf(ang)+b*sinf(ang);u=b*cosf(ang)-a*sinf(ang);
        near=s.near;
        unit=max(near*2.f,s.focus>.0001f?s.focus:len(s.target-s.eye));
        if(p.free()){
            v3 d=n*cosf(p.yaw)+r*sinf(p.yaw);
            right=r*cosf(p.yaw)-n*sinf(p.yaw);
            front=d*cosf(p.pitch)+u*sinf(p.pitch);
            up=cross(right,front);
            s.target=origin+(r*p.center.x+u*p.center.y+n*p.center.z)*unit;
            s.focus=max(1.5f*near,unit*p.zoom);
            s.eye=s.target-front*s.focus;
            s.roll=0;
            s.vertical=up;
            s.w.filter.y=0;     // Remove screen-locked title plates in a free camera.
            s.master=1;
            s.lensRadius*=min(1.f,p.zoom);
            s.w.lens.y*=min(1.f,p.zoom);
        }else{right=r;up=u;front=n;}
        eye=s.eye;focus=s.focus>0?s.focus:len(s.target-s.eye);
        halfTangent=tanf(s.fov*DEG*.5f);
        curvature=s.w.lens.w;
        if(choice.mode>=3||choice.allSharp){
            s.lensRadius=0;s.w.lens.y=0;
        }else if(nSamples<=1)s.lensRadius=0;
        if(choice.mode>=3)s.w.fog.x=0;
        s.w.key.w=(choice.mode?1.f:s.w.key.w)*exp2f(choice.ev);
    }
    v3 toLocal(v3 v) const{return V(dot(v,r),dot(v,u),dot(v,n))/unit;}
};
struct Image {
    int w=0,h=0,samples=0;
    float hfov=0;
    int64_t tris=0,instances=0;
    double seconds=0;
    Lens lens;
    Frame chosen;
    std::shared_ptr<Image> layer;
    Bytes rgba;
    vector<float> z;
    bool aim(float x,float y,Pose& p)const{
        if(z.empty())return false;
        float a=2*x-1,b=1-2*y;
        float f=1+lens.curvature*(a*a+b*b*.78f*.78f-1.61f);
        a*=f;b*=f;
        int i=std::clamp(int((a+1)*w*.5f),0,w-1),j=std::clamp(int((1-b)*h*.5f),0,h-1);
        float depth=z[j*w+i];
        if(!(depth>1e-7f&&depth<=1.00001f))return false;
        float dist=lens.near/depth;
        if(!(dist>lens.near&&dist/lens.unit<200))return false;
        v3 hit=lens.eye+dist*(lens.front+lens.halfTangent*(lens.right*a+lens.up*(b/lens.aspect)));
        p.center=lens.toLocal(hit-lens.origin);
        p.zoom=std::clamp(dist/lens.unit,.021f,16.f);
        return true;
    }
    // Preserve the render's sRGB values and precision. No NSView contents enter an export.
    CGImageRef copyImage(bool sixteen)const{
        CGColorSpaceRef space=CGColorSpaceCreateWithName(kCGColorSpaceSRGB);
        auto d=CFDataCreate(nullptr,rgba.data(),rgba.size());
        auto provider=CGDataProviderCreateWithCFData(d);
        auto flags=CGBitmapInfo((sixteen?kCGBitmapByteOrder16Little:kCGBitmapByteOrder32Big)|kCGImageAlphaNoneSkipLast);
        auto result=CGImageCreate(w,h,sixteen?16:8,sixteen?64:32,w*(sixteen?8:4),space,flags,provider,nullptr,true,kCGRenderingIntentDefault);
        CGDataProviderRelease(provider);CFRelease(d);CGColorSpaceRelease(space);
        return result;
    }
    bool exportPNG(NSURL* dest,bool sixteen=true) const{
        auto result=copyImage(sixteen);
        if(!result)return false;
        auto mem=[NSMutableData data];
        auto out=CGImageDestinationCreateWithData((__bridge CFMutableDataRef)mem,CFSTR("public.png"),1,nullptr);
        if(!out){CGImageRelease(result);return false;}
        CGImageDestinationAddImage(out,result,nullptr);
        bool ok=CGImageDestinationFinalize(out);
        CFRelease(out);CGImageRelease(result);
        return ok && [mem writeToURL:dest options:NSDataWritingAtomic error:nil];
    }
    NSImage* ns()const{
        auto pic=copyImage(false);
        NSImage* result=[[NSImage alloc]initWithCGImage:pic size:NSMakeSize(w,h)];
        CGImageRelease(pic);return result;
    }
};
using Photo=std::shared_ptr<Image>;
struct Engine {
    Raster r;
    bool loaded=false;
    void size(int w,int h,bool sixteen,int sm,int vol,int tex){
        if(!loaded){
            primitives();
            r.setup(w,h,tex,sm,sixteen,vol);loaded=true;
            return;
        }
        r.vsteps=vol;
        if(w==r.width&&h==r.height&&sixteen==r.render16&&r.ss==sm)return;
        r.width=w;r.height=h;r.ss=sm;r.render16=sixteen;
        auto d=r.dev;
        auto rgb=r.HDR,z=r.Depth;
        if(r.shadowDepth.width!=sm)r.shadowDepth=texture(d,z,sm,sm);
        r.coneDepth[0]=r.coneDepth[1]=nil;
        r.innerView=r.innerDepth=r.ghostView=r.ghostDepth=nil;
        int rw=int(w*.66),rh=int(h*.66);
        r.reflect=texture(d,rgb,rw,rh,1,true);r.rd=texture(d,z,rw,rh);
        r.render=texture(d,rgb,w,h);r.depth=texture(d,z,w,h);
        r.bloom=texture(d,rgb,w/2,h/2,1,true,true,true);
        r.scattering=texture(d,rgb,w/3,h/3,1,false,true,true);
        r.average=texture(d,rgb,w,h,1,false,true,true);
        r.beauty=texture(d,rgb,w,h,1,false,true,true);
        r.out=texture(d,sixteen?MTLPixelFormatRGBA16Unorm:MTLPixelFormatRGBA8Unorm,w,h,1,false,false,true);
    }
    enum Tier {Card=0,Active=1,Polish=2,Print=3};
    Photo draw(Frame choice,Tier tier,const std::function<bool(int,int)>& tick={},int quality=0){
        double begin=now();
        if(choice.compare){
            Frame left=choice;left.compare=false;left.mode=0;
            Frame right=left;right.mode=choice.mode?choice.mode:3;
            auto a=draw(left,tier,[&](int i,int n){return !tick||tick(i,n*2);},quality);
            if(!a)return {};
            auto b=draw(right,tier,[&](int i,int n){return !tick||tick(i+n,n*2);},quality);
            if(!b)return {};
            a->chosen=choice;
            if(tier==Print||choice.moving){
                int x=int(round(choice.split*a->w));
                size_t step=tier==Print?8:4;
                for(int i=0;i<a->h;i++){
                    size_t off=(i*a->w+x)*step;
                    memcpy(a->rgba.data()+off,b->rgba.data()+off,(a->w-x)*step);
                }
            }else a->layer=b;
            a->seconds=now()-begin;
            return a;
        }
        const bool high=tier==Print, card=tier==Card;
        int w[]={480,1280,1920,3840},h[]={201,536,804,1608},sm[]={1024,2048,3072,5120},vol[]={12,20,40,72},samples[]={3,1,16,64};
        int width=w[tier],height=h[tier];
        if(choice.group!=Feature){
            height=width*9/16;
            if(choice.group==Portrait)std::swap(width,height);
        }
        int count=quality>0?quality:samples[tier];
        if(choice.mode&&tier!=Print&&!choice.moving)count=min(6,count);
        if(tick&&!tick(0,count))return {};
        size(width,height,high,sm[tier],vol[tier],card?768:1024);
        auto out=std::make_shared<Image>();
        out->chosen=choice;out->w=width;out->h=height;out->samples=count;
        auto stageFrame=[&](Show& s,float time){
            if(choice.group==Sky)orbit::take(s,time);
            else if(choice.group==Portrait)beaconStage(s,time);
            else featureStage(s,time);
            choice.light.place(s);
            out->hfov=s.fov;
            out->lens.apply(s,choice,width,height,count);
        };
        Show s;stageFrame(s,(choice.f+(choice.moving?0.f:.2f))/24.f);
        const double shutter=s.shutter;
        if(choice.moving)s=Show{};
        if(tick&&!tick(0,count))return {};
        for(int k=0;k<count;k++)@autoreleasepool{
            if(choice.moving){
                Show timed;
                stageFrame(timed,float((choice.f+(k+.5)*shutter/count)/24.));
                wait(r.submit(timed,k,count,choice.mode));
            }else wait(r.submit(s,k,count,choice.mode));
            if(tick&&!tick(k+1,count))return {};
        }
        out->instances=r.instances;out->tris=r.triangles;
        out->rgba=r.fetch();
        if(!choice.moving&&tier!=Print&&tier!=Card){
            // Read the real reversed depth buffer. Staging rows must be 256-byte aligned.
            const size_t stride=(size_t(width)*4+255)&~255UL;
            id<MTLBuffer> buffer=[r.dev newBufferWithLength:stride*height options:MTLResourceStorageModeShared];
            auto cmd=[r.q commandBuffer];
            auto b=[cmd blitCommandEncoder];
            [b copyFromTexture:r.depth sourceSlice:0 sourceLevel:0 sourceOrigin:MTLOriginMake(0,0,0)
              sourceSize:MTLSizeMake(width,height,1) toBuffer:buffer destinationOffset:0
              destinationBytesPerRow:stride destinationBytesPerImage:stride*height];
            [b endEncoding];[cmd commit];wait(cmd);
            out->z.resize(width*height);
            for(int y=0;y<height;++y)memcpy(&out->z[y*width],(const char*)buffer.contents+stride*y,width*4);
        }
        out->seconds=now()-begin;
        return out;
    }
};
}
