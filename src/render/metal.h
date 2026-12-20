#pragma once
#include "maps.h"
struct Uploaded {Buffer v,idx;int count;};
struct Draw {int id,first,count;};
struct PackedScene {
    Buffer ins,mot;
    vector<Draw> draw;
    int motes=0;
    int64_t tris=0;
};
struct Raster {
    Device dev;
    Queue q;
    id<MTLLibrary> lib;
    Maps maps;
    Pipe base,scene,mote,river,shadow;
    Kernel volume,combine,dof,bright,finish;
    DS normal,test,off;
    Tex coneDepth[2];
    Tex innerView,innerDepth,ghostView,ghostDepth;
    Tex shadowDepth,reflect,rd,render,depth,bloom,scattering,average,beauty,out;
    vector<Uploaded> geo;
    size_t width,height;int quality,ss,samples,vsteps;
    bool render16=false;
    double gpuTime=0;
    int64_t triangles=0,instances=0;
    const MTLPixelFormat HDR=MTLPixelFormatRGBA16Float,Depth=MTLPixelFormatDepth32Float;
    id<MTLFunction> fn(const char *name){auto f=[lib newFunctionWithName:NS(name)];ensure(f!=nil,string("missing shader ")+name);return f;}
    Pipe pipe(const char *vert,const char*frag,bool alpha=false){
        auto p=[MTLRenderPipelineDescriptor new];
        p.vertexFunction=fn(vert);
        p.depthAttachmentPixelFormat=Depth;
        if(frag){
            p.fragmentFunction=fn(frag);
            auto a=p.colorAttachments[0];a.pixelFormat=HDR;
            if(alpha){
                a.blendingEnabled=YES;a.sourceRGBBlendFactor=MTLBlendFactorOne;a.destinationRGBBlendFactor=MTLBlendFactorOneMinusSourceAlpha;
                a.sourceAlphaBlendFactor=MTLBlendFactorOne;a.destinationAlphaBlendFactor=MTLBlendFactorOneMinusSourceAlpha;
            }
        }
        NSError*e=nil;Pipe res=[dev newRenderPipelineStateWithDescriptor:p error:&e];
        if(!res)check(e);return res;
    }
    DS depthTest(bool write,bool test){
        auto d=[MTLDepthStencilDescriptor new];
        d.depthCompareFunction=test?MTLCompareFunctionGreaterEqual:MTLCompareFunctionAlways;
        d.depthWriteEnabled=write;return [dev newDepthStencilStateWithDescriptor:d];
    }
    Kernel kernel(const char*name){
        NSError *e=nil;
        auto r=[dev newComputePipelineStateWithFunction:fn(name) error:&e];
        if(!r)check(e);return r;
    }
    void setup(size_t x,size_t y,int texSize,int sm,bool raw16,int steps){
        double start=now();
        width=x;height=y;ss=sm;render16=raw16;vsteps=steps;
        dev=MTLCreateSystemDefaultDevice();ensure(dev!=nil,"No Metal GPU available");q=[dev newCommandQueue];
        NSError*err=nil;NSMutableString *code=[NSMutableString string];
        for(NSString *f in @[@"common.h",@"core.metal",@"river.metal",@"grade.metal"]){
            NSString *source=[NSString stringWithContentsOfFile:[@"src/render/" stringByAppendingString:f] encoding:NSUTF8StringEncoding error:&err];check(err);
            [code appendString:source];[code appendString:@"\n"];
        }
        lib=[dev newLibraryWithSource:code options:nil error:&err];if(!lib)check(err);
        normal=depthTest(true,true);test=depthTest(false,true);off=depthTest(false,false);
        base=pipe("backVert","backFrag");shadow=pipe("shadowVert",nullptr);scene=pipe("mainVert","mainFrag");
        river=pipe("backVert","riverFrag");mote=pipe("moteVert","moteFrag",true);
        volume=kernel("volPass");combine=kernel("accumulate");dof=kernel("bokeh");bright=kernel("bright");finish=kernel("finish");
        maps.setup(dev,q,texSize);
        shadowDepth=texture(dev,Depth,sm,sm);
        int rw=x*.66,rh=y*.66;
        reflect=texture(dev,HDR,rw,rh,1,true);rd=texture(dev,Depth,rw,rh);
        render=texture(dev,HDR,x,y);depth=texture(dev,Depth,x,y);
        bloom=texture(dev,HDR,x/2,y/2,1,true,true,true);
        scattering=texture(dev,HDR,x/3,y/3,1,false,true,true);
        average=texture(dev,HDR,x,y,1,false,true,true);beauty=texture(dev,HDR,x,y,1,false,true,true);
        out=texture(dev,raw16?MTLPixelFormatRGBA16Unorm:MTLPixelFormatRGBA8Unorm,x,y,1,false,false,true);
        fprintf(stderr,"YIDENG | %s | %zux%zu | materials %d | shadow %d | start %.2fs\n",dev.name.UTF8String,x,y,texSize,sm,now()-start);
    }
    Buffer buffer(const void*data,size_t bytes){
        return [dev newBufferWithBytes:data length:bytes options:MTLResourceStorageModeShared];
    }
    void upload(){
        while(geo.size()<assets.all.size()){
            auto m=assets.all[geo.size()];
            if(!m->idx.size()){geo.push_back({nil,nil,0});continue;}
            geo.push_back({buffer(m->v.data(),m->v.size()*sizeof(Vtx)),buffer(m->idx.data(),m->idx.size()*4),int(m->idx.size())});
        }
    }
    PackedScene prepare(const Show& s){
        PackedScene p;
        vector<int> counters(geo.size(),0),cursor(geo.size(),0);
        for(auto &e:s.b.items)counters[e.mesh]++;
        int nr=0;
        for(int k=0;k<counters.size();k++){
            if(!counters[k])continue;
            cursor[k]=nr;
            p.draw.push_back({k,nr,counters[k]});nr+=counters[k];
            p.tris+=int64_t(counters[k])*geo[k].count/3;
        }
        if(nr>0){
            p.ins=[dev newBufferWithLength:nr*sizeof(Object) options:MTLResourceStorageModeShared];
            auto base=(Object*)p.ins.contents;
            for(auto &e:s.b.items)base[cursor[e.mesh]++]=e.ob;
        }
        p.motes=s.dust.size();if(p.motes)p.mot=buffer(s.dust.data(),s.dust.size()*sizeof(Mote));
        triangles=p.tris;instances=nr;
        return p;
    }
    Encoder open(Cmd c,Tex color,Tex z,bool keep=true){
        auto d=[MTLRenderPassDescriptor renderPassDescriptor];
        if(color){
            auto a=d.colorAttachments[0];a.texture=color;a.loadAction=MTLLoadActionDontCare;a.storeAction=MTLStoreActionStore;
        }
        d.depthAttachment.texture=z;
        d.depthAttachment.clearDepth=0;d.depthAttachment.loadAction=MTLLoadActionClear;
        d.depthAttachment.storeAction=keep?MTLStoreActionStore:MTLStoreActionDontCare;
        return [c renderCommandEncoderWithDescriptor:d];
    }
    void objects(Encoder r,const PackedScene& p){
        if(!p.ins)return;
        [r setVertexBuffer:p.ins offset:0 atIndex:2];
        for(auto &d:p.draw){
            const auto &m=geo[d.id];if(!m.count)continue;
            [r setVertexBuffer:m.v offset:0 atIndex:1];
            [r drawIndexedPrimitives:MTLPrimitiveTypeTriangle indexCount:m.count indexType:MTLIndexTypeUInt32 indexBuffer:m.idx indexBufferOffset:0 instanceCount:d.count baseVertex:0 baseInstance:d.first];
        }
    }
    void drawShadow(Cmd c,World g,const PackedScene&p,int slot=-1){
        if(slot>=0){
            if(!coneDepth[slot]){
                auto n=min(4096U,max(1536U,uint(shadowDepth.width*.692f)));
                coneDepth[slot]=texture(dev,Depth,n,n);
            }
            g.pass=slot+2;
        }
        Encoder r=open(c,nil,slot<0?shadowDepth:coneDepth[slot]);
        [r setRenderPipelineState:shadow];[r setDepthStencilState:normal];
        [r setVertexBytes:&g length:sizeof(g) atIndex:0];
        [r setDepthBias:-1.25 slopeScale:-1.15 clamp:-.00039];
        objects(r,p);[r endEncoding];
    }
    // Render a secondary real set into a square, linear HDR radiance map.
    // Used by small refracting droplets as well as the travelling carriage windows.
    void inner(Cmd c,World g,const PackedScene&p){
        if(!innerView){
            int size=min(3072,max(928,int(width)*5/6));
            innerView=texture(dev,HDR,size,size,1,true);
            innerDepth=texture(dev,Depth,size,size);
        }
        g.pass=4;
        g.cam.xyz=g.custom[18].xyz;
        g.aim=vec4(g.custom[19].xyz,.024f);
        g.right=vec4(g.custom[20].xyz,g.custom[19].w);
        g.up=vec4(g.custom[21].xyz,1.f);
        g.offsets.xy*=.316f;
        if(g.custom[22].x>0)g.env=g.custom[22];
        g.custom[0]=g.custom[23];
        g.custom[1]=g.custom[24];
        Encoder r=open(c,innerView,innerDepth,false);
        [r setVertexBytes:&g length:sizeof(g) atIndex:0];
        [r setFragmentBytes:&g length:sizeof(g) atIndex:0];
        [r setFragmentTexture:maps.color atIndex:0];[r setFragmentTexture:maps.packed atIndex:1];
        [r setFragmentTexture:maps.env atIndex:2];[r setFragmentTexture:maps.field atIndex:3];[r setFragmentTexture:shadowDepth atIndex:4];
        for(int j=0;j<2;j++)[r setFragmentTexture:(g.practical[j].pos.w>0?coneDepth[j]:shadowDepth) atIndex:j+7];
        [r setFragmentTexture:maps.ripple atIndex:9];
        [r setRenderPipelineState:base];[r setDepthStencilState:off];
        [r drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:0 vertexCount:3];
        [r setRenderPipelineState:scene];[r setDepthStencilState:normal];objects(r,p);
        [r endEncoding];mip(c,innerView);
    }
    void draw(Cmd c,World g,const PackedScene& p,bool reflected,bool water,bool other=false){
        if(reflected){
            g.pass=1;g.cam.y=2*(g.water.x+g.custom[5].x)-g.cam.y;
            g.up.y*=-1;g.right.y*=-1;g.aim.y*=-1;
            if(other){
                g.pass=5;
                if(!ghostView){
                    ghostView=texture(dev,HDR,width,height,1,true);
                    ghostDepth=texture(dev,Depth,width,height);
                }
                g.custom[10]={1,.221,.89,.674};
                g.haze={.027,.049,.079,.00217};
                g.soil={.08,.023,.017,0};
                g.env=g.custom[22];
                g.custom[0]=g.custom[23];g.custom[1]=g.custom[24];
            }
        }
        Encoder r=open(c,other?ghostView:reflected?reflect:render,other?ghostDepth:reflected?rd:depth,!other);
        [r setFragmentTexture:(g.custom[18].w>0?innerView:(!reflected&&water&&g.custom[27].w>0?reflect:maps.ripple)) atIndex:9];
        [r setVertexBytes:&g length:sizeof(g) atIndex:0];
        [r setFragmentBytes:&g length:sizeof(g) atIndex:0];
        [r setFragmentTexture:maps.color atIndex:0];[r setFragmentTexture:maps.packed atIndex:1];
        [r setFragmentTexture:maps.env atIndex:2];[r setFragmentTexture:maps.field atIndex:3];[r setFragmentTexture:shadowDepth atIndex:4];
        for(int j=0;j<2;j++)[r setFragmentTexture:(g.practical[j].pos.w>0?coneDepth[j]:shadowDepth) atIndex:j+7];
        [r setRenderPipelineState:base];[r setDepthStencilState:off];
        [r drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:0 vertexCount:3];
        [r setRenderPipelineState:scene];[r setDepthStencilState:normal];objects(r,p);
        if(!reflected && water){
            [r setFragmentTexture:g.custom[17].x>0?ghostView:reflect atIndex:10];
            [r setFragmentTexture:rd atIndex:11];
            [r setRenderPipelineState:river];
            [r setFragmentTexture:reflect atIndex:5];[r setFragmentTexture:maps.ripple atIndex:6];
            [r drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:0 vertexCount:3];
        }
        if(p.mot&&!other){
            [r setDepthStencilState:test];[r setRenderPipelineState:mote];[r setVertexBuffer:p.mot offset:0 atIndex:1];
            [r drawPrimitives:MTLPrimitiveTypeTriangleStrip vertexStart:0 vertexCount:4 instanceCount:p.motes];
        }
        [r endEncoding];if(reflected)mip(c,other?ghostView:reflect);
    }
    void compute(Cmd c,World &g,Kernel k,std::initializer_list<Tex> tex,Tex dst){
        CE enc=[c computeCommandEncoder];
        [enc setComputePipelineState:k];[enc setBytes:&g length:sizeof(g) atIndex:0];
        int i=0;for(Tex t:tex)[enc setTexture:t atIndex:i++];
        NSUInteger w=k.threadExecutionWidth,h=std::min(NSUInteger(8),k.maxTotalThreadsPerThreadgroup/w);
        [enc dispatchThreads:MTLSizeMake(dst.width,dst.height,1) threadsPerThreadgroup:MTLSizeMake(w,h,1)];
        [enc endEncoding];
    }
    Cmd submit(Show& s,int nth,int n,int mode=0){
        maps.stage(s);upload();auto batch=prepare(s);
        Cmd c=[q commandBuffer];
        World g=s.w;
        g.sample=nth;g.mode=mode;g.custom[5].y=s.water?1.f:0.f;
        float x=(nth+.5f)/n;
        float fov=tanf(s.fov*DEG*.5f);
        float asp=float(width)/height;
        float a=2.39996323f*nth+.811f*s.shot;
        float r=s.lensRadius*sqrtf(x);
        v3 front=norm(s.target-s.eye),h=norm(cross(front,s.vertical)),v=cross(h,front);
        float ang=s.roll*DEG;v3 right=h*cosf(ang)+v*sinf(ang),up=v*cosf(ang)-h*sinf(ang);
        float focus=s.focus>0?s.focus:len(s.target-s.eye);
        v2 aperture=r*v2{cosf(a),sinf(a)};
        v3 eye=s.eye+right*aperture.x+up*aperture.y;
        v2 jitt={x-.5f,frac(.5f+nth*.61803398875f)-.5f};
        if(n==1)jitt=v2{0,0};
        v2 offset=aperture/(focus*fov)*v2{1,asp}+jitt*2.f/v2{float(width),float(height)};
        g.offsets={offset.x,offset.y,frac(.37f+.75487766f*nth),x};
        g.cam=vec4(eye,s.t);g.aim=vec4(front,s.near);g.right=vec4(right,fov);g.up=vec4(up,asp);
        g.lens.x=focus;g.lens.z=s.master;
        if(g.lens.y==0 && s.lensRadius>0)g.lens.y=.27*s.lensRadius/(focus*fov);
        g.render={float(width),float(height),float(n),float(vsteps)};
        g.filter.w=ang;
        if(g.custom[4].x==0)g.custom[4]={1.32,2.4,0,0};
        // Each shutter sample sees a different point of every area emitter.
        if(g.custom[4].w>0){
            float phi=nth*2.399963229+1.927;
            float radius=g.custom[4].w*sqrtf(frac(.191+nth*.8191725));
            v3 a=norm(g.shX.xyz),b=norm(g.shY.xyz);
            v3 dir=norm(g.sun.xyz+(a*cosf(phi)+b*sinf(phi))*radius);
            g.sun.xyz=dir;g.shZ.xyz=dir*len(g.shZ.xyz);
            g.shX.xyz=norm(cross(b,dir))/g.shC.w;g.shY.xyz=norm(cross(dir,g.shX.xyz))/g.shC.w;
        }
        drawShadow(c,g,batch);
        for(int j=0;j<2;j++)if(g.practical[j].pos.w>0){
            auto &h=g.practical[j];
            float az=TAU*frac(.187f+.411f*j+nth*(j?.31662479f:.41421356f));
            float rad=h.axisY.w*sqrtf(frac(.379f+.294f*j+nth*(j?.75487767f:.73205081f)));
            h.pos.xyz+=rad*(norm(h.axisX.xyz)*cosf(az)+norm(h.axisY.xyz)*sinf(az));
            drawShadow(c,g,batch,j);
        }
        if(g.custom[18].w>0)inner(c,g,batch);
        if(s.water&&g.custom[17].x>0)draw(c,g,batch,true,true,true);
        if(s.water)draw(c,g,batch,true,true);
        draw(c,g,batch,false,s.water);
        if(g.fog.x>0)compute(c,g,volume,{depth,maps.field,shadowDepth,scattering},scattering);
        compute(c,g,combine,{render,depth,scattering,average},average);
        if(nth==n-1){
            Tex main=average;
            if(g.lens.y>0){compute(c,g,dof,{average,beauty},beauty);main=beauty;}
            compute(c,g,bright,{main,bloom},bloom);mip(c,bloom);
            compute(c,g,finish,{main,bloom,out,maps.caption},out);
        }
        [c commit];return c;
    }
    Bytes fetch(){
        size_t pitch=width*(render16?8:4);
        Bytes data(pitch*height);
        [out getBytes:data.data() bytesPerRow:pitch fromRegion:MTLRegionMake2D(0,0,width,height) mipmapLevel:0];
        return data;
    }
};
