#pragma once
#import <Metal/Metal.h>
#import <CoreGraphics/CoreGraphics.h>
#import <ImageIO/ImageIO.h>
#import <Foundation/Foundation.h>
#include "scene.h"
#include <sys/stat.h>
#include <set>
#include <random>
#include <filesystem>

using Device=id<MTLDevice>;using Queue=id<MTLCommandQueue>;
using Tex=id<MTLTexture>;using Buffer=id<MTLBuffer>;using Cmd=id<MTLCommandBuffer>;
using Pipe=id<MTLRenderPipelineState>;using Kernel=id<MTLComputePipelineState>;
using Encoder=id<MTLRenderCommandEncoder>;
using CE=id<MTLComputeCommandEncoder>;
using DS=id<MTLDepthStencilState>;
using Stamp=std::chrono::steady_clock;
static double now(){return std::chrono::duration<double>(Stamp::now().time_since_epoch()).count();}
static NSString* NS(const string& s){return [NSString stringWithUTF8String:s.c_str()];}
static string str(int n,int pad=0){string t=std::to_string(n);return string(max(0,pad-(int)t.size()),'0')+t;}
static void ensure(bool c,const string& s){if(!c){fprintf(stderr,"Error: %s\n",s.c_str());exit(2);}}
static void check(NSError* e){if(e){fprintf(stderr,"Metal: %s\n",e.localizedDescription.UTF8String);exit(2);}}
static void wait(Cmd c){
    [c waitUntilCompleted];
    if(c.status==MTLCommandBufferStatusError)check(c.error);
}
static Tex texture(Device d,MTLPixelFormat pix,int w,int h,int slices=1,bool mips=false,bool gpuOnly=true,bool compute=false){
    MTLTextureDescriptor *p=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:pix width:w height:h mipmapped:mips];
    if(slices>1){p.textureType=MTLTextureType2DArray;p.arrayLength=slices;}
    p.usage=MTLTextureUsageShaderRead|(slices>1?MTLTextureUsagePixelFormatView:0)|(gpuOnly?MTLTextureUsageRenderTarget:0)|(compute?MTLTextureUsageShaderWrite:0);
    p.storageMode=gpuOnly?MTLStorageModePrivate:MTLStorageModeShared;
    Tex ret=[d newTextureWithDescriptor:p];ensure(bool(ret),"texture allocation "+str(w)+" x "+str(h)+" / "+str(slices));
    return ret;
}
inline void mip(Cmd cmd,Tex x){
    auto blit=[cmd blitCommandEncoder];[blit generateMipmapsForTexture:x];[blit endEncoding];
}
using Bytes=vector<uint8_t>;
static Bytes readBitmap(string path,int w,int h,bool straight=false){
    auto url=[NSURL fileURLWithPath:NS(path)];
    CGImageSourceRef src=CGImageSourceCreateWithURL((__bridge CFURLRef)url,nullptr);
    if(!src)return {};
    CGImageRef img=CGImageSourceCreateImageAtIndex(src,0,nullptr);CFRelease(src);
    if(!img)return {};
    Bytes data(size_t(w)*h*4);
    CGColorSpaceRef space=CGColorSpaceCreateWithName(kCGColorSpaceSRGB);
    CGContextRef ctx=CGBitmapContextCreate(data.data(),w,h,8,w*4,space,kCGBitmapByteOrder32Big|kCGImageAlphaPremultipliedLast);
    CGContextSetInterpolationQuality(ctx,kCGInterpolationHigh);
    CGContextDrawImage(ctx,CGRectMake(0,0,w,h),img);
    CGContextRelease(ctx);CGColorSpaceRelease(space);CGImageRelease(img);
    if(straight)for(int i=0;i<w*h*4;i+=4){int a=data[i+3];if(a>0&&a!=255)for(int k=0;k<3;k++)data[i+k]=min(255,(data[i+k]*255)/a);}
    return data;
}
static void pngWrite(const string& file,const uint8_t* data,int w,int h){
    CGColorSpaceRef space=CGColorSpaceCreateWithName(kCGColorSpaceSRGB);
    auto p=CGDataProviderCreateWithData(nullptr,data,w*h*4,nullptr);
    auto img=CGImageCreate(w,h,8,32,w*4,space,CGBitmapInfo(kCGBitmapByteOrder32Big|kCGImageAlphaNoneSkipLast),p,nullptr,false,kCGRenderingIntentDefault);
    auto dst=CGImageDestinationCreateWithURL((__bridge CFURLRef)[NSURL fileURLWithPath:NS(file)],CFSTR("public.png"),1,nullptr);
    ensure(dst,"Could not write "+file);
    CGImageDestinationAddImage(dst,img,nullptr);
    ensure(CGImageDestinationFinalize(dst),"PNG export");
    CFRelease(dst);CGImageRelease(img);CGDataProviderRelease(p);CGColorSpaceRelease(space);
}
struct Maps {
    Device dev; Queue q;
    Tex color,packed,env,field,ripple,caption;
    int size=1024;
    std::set<int> ready,skyReady,titles;
    vector<Tex> dirty;
    string names[TexCount]={"","dark_rock_02","rock_face_03","slate_floor_02","japanese_stone_wall","fine_grained_wood","dark_wood","wood_peeling_paint_weathered","grey_roof_tiles","concrete_layers_02","brushed_concrete_03","quatrefoil_jacquard_fabric","rusty_metal_05","marble_rock_01","mossy_rock","marble_cliff_02","castle_brick_07","old_wood_floor","slate_floor","green_metal_rust","raw_wooden_floor_01","cliff_side","marble_01",
    "art/taotie","art/family","art/phoenix","geo/head","detail/paper","detail/letter","detail/signs","detail/frieze","detail/filigree","art/dragon","detail/ward","detail/lantern","detail/seal","detail/facade","detail/manuscript","detail/cranepaper","detail/brocade","detail/wood","detail/env","detail/mirror","detail/fabric","geo/horse","geo/bull","detail/record","detail/standard","detail/cobalt","detail/calendar","detail/indigo"};
    string horizons[EcoMax]={"","city","fengdu","harvest","harvest","fengdu","fengdu","harvest","city","city"};
    void setup(Device d,Queue Q,int s){
        dev=d;q=Q;size=s;
        color=texture(dev,MTLPixelFormatRGBA8Unorm_sRGB,size,size,TexCount,true,false);
        packed=texture(dev,MTLPixelFormatRGBA8Unorm,size,size,TexCount,true,false);
        env=texture(dev,MTLPixelFormatRGBA8Unorm_sRGB,2048,1024,EcoMax,true,false);
        caption=texture(dev,MTLPixelFormatRGBA8Unorm,2400,1000,10,true,false);
        buildField();buildRipples();
    }
    void add(Tex tex,int slice,const Bytes& bytes){
        int w=tex.width,h=tex.height;
        [tex replaceRegion:MTLRegionMake2D(0,0,w,h) mipmapLevel:0 slice:slice withBytes:bytes.data() bytesPerRow:w*4 bytesPerImage:w*h*4];
        Tex view=[tex newTextureViewWithPixelFormat:tex.pixelFormat textureType:MTLTextureType2D levels:NSMakeRange(0,tex.mipmapLevelCount) slices:NSMakeRange(slice,1)];
        if(view)dirty.push_back(view);else dirty.push_back(tex);
    }
    void setMap(int id){
        if(id==0||ready.contains(id))return;
        ready.insert(id);int w=size;
        string cache="cache/map_"+str(w)+"_"+str(id)+".bin";
        string path="assets/"+(id<=Marble?"material/"+names[id]+"_diff.jpg":names[id]+".png");
        struct stat s1{},s2{};bool valid=stat(path.c_str(),&s1)==0;
        if(!valid)fprintf(stderr,"Missing texture %s\n",path.c_str());
        bool saved=valid && stat(cache.c_str(),&s2)==0 && s1.st_mtime<s2.st_mtime && s2.st_size==w*w*8;
        Bytes c(w*w*4),m(w*w*4);
        if(saved){
            std::ifstream f(cache,std::ios::binary);f.read((char*)c.data(),c.size());f.read((char*)m.data(),m.size());
        }else{
            c=readBitmap(path,w,w);
            if(c.empty())c.resize(w*w*4,255);
            if(id<=Marble){
                string pref="assets/material/"+names[id];
                Bytes n=readBitmap(pref+"_nor_gl.jpg",w,w),arm=readBitmap(pref+"_arm.jpg",w,w);
                for(int k=0;k<w*w*4;k+=4){
                    m[k]=n.empty()?128:n[k];m[k+1]=n.empty()?128:n[k+1];
                    m[k+2]=arm.empty()?127:arm[k+1];m[k+3]=arm.empty()?255:arm[k];
                }
            }else{
                auto l=[&](int i,int j){uint k=4*((j+w)%w*w+(i+w)%w);return .54f*c[k]+.32f*c[k+1]+.14f*c[k+2];};
                for(int y=0;y<w;y++)for(int x=0;x<w;x++){
                    int k=(y*w+x)*4;float f=(id==Face?.065f:id==Taotie?.78f:.48f);
                    float dx=f*(l(x-1,y)-l(x+1,y)),dy=f*(l(x,y+1)-l(x,y-1));
                    m[k]=std::clamp(128+int(dx),0,255);m[k+1]=std::clamp(128+int(dy),0,255);
                    m[k+2]=std::clamp(158-int(l(x,y)*.25f),0,255);m[k+3]=255;
                }
            }
            if(valid){
                std::ofstream out(cache,std::ios::binary);
                out.write((char*)c.data(),c.size());out.write((char*)m.data(),m.size());
            }
        }
        add(color,id,c);add(packed,id,m);
    }
    void stage(Show& s){
        int sky=int(s.w.env.x+.001f);
        if(sky>0&&!skyReady.contains(sky)){
            string name="assets/art/"+horizons[sky]+".png";
            auto bytes=readBitmap(name,2048,1024);
            ensure(!bytes.empty(),name);add(env,sky,bytes);skyReady.insert(sky);
        }
        if(s.w.custom[0].w>0&&!skyReady.contains(Lunar)){
            auto b=readBitmap("assets/geo/lunar.jpg",2048,1024);
            ensure(!b.empty(),"LROC texture");add(env,Lunar,b);skyReady.insert(Lunar);
        }
        int title=int(s.w.filter.x+.001f);
        if(s.w.filter.y>.0001&&!titles.contains(title)){
            auto b=readBitmap("assets/detail/card"+str(title)+".png",2400,1000,true);
            ensure(!b.empty(),"card"+str(title));add(caption,title,b);titles.insert(title);
        }
        for(auto&e:s.b.items)setMap(int(e.ob.tint.w));
        if(!dirty.empty()){
            Cmd cmd=[q commandBuffer];for(Tex tex:dirty)mip(cmd,tex);dirty.clear();[cmd commit];wait(cmd);
        }
    }
    void buildField(){
        int f=128;
        auto p=[MTLTextureDescriptor new];p.textureType=MTLTextureType3D;p.width=f;p.height=f;p.depth=f;p.mipmapLevelCount=8;
        p.pixelFormat=MTLPixelFormatRGBA8Unorm;p.usage=MTLTextureUsageShaderRead;p.storageMode=MTLStorageModeShared;
        field=[dev newTextureWithDescriptor:p];
        Bytes m(f*f*f*4);
        for(int k=0;k<4;k++){
            int n=8<<k;vector<float> samples(n*n*n);
            for(int i=0;i<n*n*n;i++)samples[i]=rnd(225423*k+i);
            auto v=[&](int i,int j,int h){return samples[((h&(n-1))*n+(j&(n-1)))*n+(i&(n-1))];};
            for(int z=0;z<f;z++)for(int y=0;y<f;y++)for(int x=0;x<f;x++){
                float fx=float(x*n)/f,fy=float(y*n)/f,fz=float(z*n)/f;
                int i=fx,j=fy,h=fz;float u=ease(fx-i),b=ease(fy-j),w=ease(fz-h);
                auto zplane=[&](int l){return mix(mix(v(i,j,l),v(i+1,j,l),u),mix(v(i,j+1,l),v(i+1,j+1,l),u),b);};
                m[4*((z*f+y)*f+x)+k]=uint8_t(255*mix(zplane(h),zplane(h+1),w));
            }
        }
        [field replaceRegion:MTLRegionMake3D(0,0,0,f,f,f) mipmapLevel:0 slice:0 withBytes:m.data() bytesPerRow:4*f bytesPerImage:4*f*f];dirty.push_back(field);
    }
    void buildRipples(){
        const int w=1024;
        ripple=texture(dev,MTLPixelFormatRG16Snorm,w,w,1,true,false);
        vector<int16_t> a(w*w*2);
        std::ifstream in("assets/geo/waves.bin",std::ios::binary);
        if(in)in.read((char*)a.data(),a.size()*2);
        else for(int i=0;i<w*w;i++){a[i*2]=int(1800*(rnd(i)-.5));a[i*2+1]=int(1800*(rnd(i+100)-.5));}
        [ripple replaceRegion:MTLRegionMake2D(0,0,w,w) mipmapLevel:0 withBytes:a.data() bytesPerRow:w*4];dirty.push_back(ripple);
    }
};
