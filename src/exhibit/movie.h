#pragma once
#import <AVFoundation/AVFoundation.h>
#import <CoreVideo/CoreVideo.h>
#import <Accelerate/Accelerate.h>

// Render exactly one cut back to an editable QuickTime movie. The user can move
// the camera relative to the original track. Audio starts at the same film frame.
namespace rushes {
static NSURL* sound(int group){
    NSString* name=@[@"feature",@"sky",@"poster"][group];
    return [[NSBundle mainBundle]URLForResource:name withExtension:@"wav" subdirectory:@"sound"];
}
// Only the current shot is decoded for the transport. It contains an integral
// number of stereo frames, so the player can loop over the exact edit.
static NSData* segment(int group,int start,int count){
    NSURL *url=sound(group);
    if(!url||start<0||count<=0)return nil;
    auto data=[NSData dataWithContentsOfURL:url options:NSDataReadingMappedIfSafe error:nil];
    if(data.length<44+size_t(start+count)*12000)return nil;
    auto bytes=(const uint8_t*)data.bytes;
    if(memcmp(bytes,"RIFF",4)||memcmp(bytes+8,"WAVEfmt ",8)||memcmp(bytes+36,"data",4)||
        bytes[20]!=1||bytes[22]!=2||bytes[32]!=6||bytes[34]!=24)return nil;
    uint32_t size=count*12000U,chunk=size+36;
    NSMutableData *piece=[NSMutableData dataWithLength:44+size];
    auto p=(uint8_t*)piece.mutableBytes;
    memcpy(p,bytes,44);memcpy(p+4,&chunk,4);memcpy(p+40,&size,4);memcpy(p+44,bytes+44+start*12000U,size);
    // A 4 ms edge ramp contains discontinuities at a soloed cut. The closed sky
    // take already has a composed tail. Movie exports always retain unmodified PCM.
    if(group==studio::Feature){
        auto taper=[&](int frame,int weight){
            for(int ch=0;ch<2;++ch){
                auto a=p+44+6*frame+3*ch;
                int q=(int(a[2])<<16)|(int(a[1])<<8)|a[0];
                if(q>=0x800000)q-=0x1000000;
                q=int(q*(weight/192.));
                a[0]=q&255;a[1]=(q>>8)&255;a[2]=(q>>16)&255;
            }
        };
        for(int j=0;j<192;j++){taper(j,j);taper(2000*count-1-j,j);}
    }
    return piece;
}
static bool movieError(NSString *phase,NSError *error){
    fprintf(stderr,"Capture: %s. %s\n",phase.UTF8String,(error.localizedDescription?:@"unknown").UTF8String);
    return false;
}
static bool copyFrame(const Photo& photo,CVPixelBufferRef buf,bool master){
    const int width=photo->w,height=photo->h;
    if(CVPixelBufferGetWidth(buf)!=width||CVPixelBufferGetHeight(buf)!=height)return false;
    if(CVPixelBufferLockBaseAddress(buf,0)!=kCVReturnSuccess)return false;
    size_t stride=CVPixelBufferGetBytesPerRow(buf);
    auto base=(uint8_t*)CVPixelBufferGetBaseAddress(buf);
    size_t pitch=width*(master?8:4);
    bool ok=true;
    if(master){
        // VideoToolbox b64a expects the opaque alpha channel first, big-endian.
        for(int y=0;y<height;++y){
            auto src=(const uint16_t*)(photo->rgba.data()+y*pitch);
            auto dst=(uint16_t*)(base+y*stride);
            for(int x=0;x<width;x++){
                int k=x*4;
                dst[k]=65535;dst[k+1]=__builtin_bswap16(src[k]);
                dst[k+2]=__builtin_bswap16(src[k+1]);dst[k+3]=__builtin_bswap16(src[k+2]);
            }
        }
    }else{
        vImage_Buffer src={photo->rgba.data(),size_t(height),size_t(width),pitch};
        vImage_Buffer dst={base,size_t(height),size_t(width),stride};
        const uint8_t order[]={2,1,0,3};
        ok=vImagePermuteChannels_ARGB8888(&src,&dst,order,kvImageNoFlags)==kvImageNoError;
    }
    CVPixelBufferUnlockBaseAddress(buf,0);
    CVBufferSetAttachment(buf,kCVImageBufferColorPrimariesKey,kCVImageBufferColorPrimaries_ITU_R_709_2,kCVAttachmentMode_ShouldPropagate);
    CVBufferSetAttachment(buf,kCVImageBufferTransferFunctionKey,kCVImageBufferTransferFunction_ITU_R_709_2,kCVAttachmentMode_ShouldPropagate);
    CVBufferSetAttachment(buf,kCVImageBufferYCbCrMatrixKey,kCVImageBufferYCbCrMatrix_ITU_R_709_2,kCVAttachmentMode_ShouldPropagate);
    return ok;
}
using Notify=std::function<bool(int,int)>;
static bool record(Engine& engine,Frame job,int start,int count,bool hq,NSURL* path,const Notify& progress,int n=0){
    NSError* err=nil;
    auto writer=[[AVAssetWriter alloc]initWithURL:path fileType:AVFileTypeQuickTimeMovie error:&err];
    if(!writer)return movieError(@"writer",err);
    int w=hq?3840:1920,h=hq?1608:804;
    if(job.group!=studio::Feature){
        h=w*9/16;
        if(job.group==studio::Portrait)std::swap(w,h);
    }
    NSDictionary* tags=@{AVVideoColorPrimariesKey:AVVideoColorPrimaries_ITU_R_709_2,
        AVVideoYCbCrMatrixKey:AVVideoYCbCrMatrix_ITU_R_709_2,AVVideoTransferFunctionKey:AVVideoTransferFunction_ITU_R_709_2};
    NSMutableDictionary *config=[@{AVVideoWidthKey:@(w),AVVideoHeightKey:@(h),
        AVVideoCodecKey:hq?AVVideoCodecTypeAppleProRes422HQ:AVVideoCodecTypeH264,AVVideoColorPropertiesKey:tags}mutableCopy];
    if(!hq)config[AVVideoCompressionPropertiesKey]=@{AVVideoAverageBitRateKey:@(28000000),AVVideoAllowFrameReorderingKey:@NO,
        AVVideoMaxKeyFrameIntervalKey:@24,AVVideoExpectedSourceFrameRateKey:@24,AVVideoProfileLevelKey:AVVideoProfileLevelH264HighAutoLevel};
    auto track=[AVAssetWriterInput assetWriterInputWithMediaType:AVMediaTypeVideo outputSettings:config];
    track.expectsMediaDataInRealTime=NO;
    track.mediaTimeScale=24000;
    if(![writer canAddInput:track])return movieError(@"encoder",writer.error);
    [writer addInput:track];
    OSType pixel=hq?kCVPixelFormatType_64ARGB:kCVPixelFormatType_32BGRA;
    NSDictionary* settings=@{(id)kCVPixelBufferPixelFormatTypeKey:@(pixel),(id)kCVPixelBufferWidthKey:@(w),
        (id)kCVPixelBufferHeightKey:@(h),(id)kCVPixelBufferIOSurfacePropertiesKey:@{}};
    auto feed=[AVAssetWriterInputPixelBufferAdaptor assetWriterInputPixelBufferAdaptorWithAssetWriterInput:track sourcePixelBufferAttributes:settings];
    writer.movieTimeScale=24000;
    if(![writer startWriting])return movieError(@"opening",writer.error);
    [writer startSessionAtSourceTime:kCMTimeZero];
    job.moving=true;
    int samples=n>0?n:(hq?48:12);
    for(int f=0;f<count;f++)@autoreleasepool{
        job.f=start+f;
        auto photo=engine.draw(job,hq?Engine::Print:Engine::Polish,[&](int step,int parts){return progress(f*parts+step,count*parts);},samples);
        if(!photo){[writer cancelWriting];return false;}
        double until=now()+20;
        while(!track.readyForMoreMediaData&&writer.status==AVAssetWriterStatusWriting&&now()<until){
            if(!progress(f,count)){[writer cancelWriting];return false;}
            [NSThread sleepForTimeInterval:.01];
        }
        if(writer.status!=AVAssetWriterStatusWriting||!track.readyForMoreMediaData)return movieError(@"video track",writer.error);
        CVPixelBufferRef buf=nullptr;
        if(!feed.pixelBufferPool||CVPixelBufferPoolCreatePixelBuffer(nullptr,feed.pixelBufferPool,&buf)!=kCVReturnSuccess||!buf){
            [writer cancelWriting];return movieError(@"pixel buffer",writer.error);
        }
        bool ok=copyFrame(photo,buf,hq)&&[feed appendPixelBuffer:buf withPresentationTime:CMTimeMake(f,24)];
        CVPixelBufferRelease(buf);
        if(!ok){[writer cancelWriting];return movieError(@"submitting",writer.error);}
    }
    [writer endSessionAtSourceTime:CMTimeMake(count,24)];
    [track markAsFinished];
    auto sem=dispatch_semaphore_create(0);
    [writer finishWritingWithCompletionHandler:^{dispatch_semaphore_signal(sem);}];
    if(dispatch_semaphore_wait(sem,dispatch_time(DISPATCH_TIME_NOW,120LL*NSEC_PER_SEC))!=0){[writer cancelWriting];return false;}
    return writer.status==AVAssetWriterStatusCompleted||movieError(@"closing",writer.error);
}
static bool dub(NSURL* silent,NSURL* mix,int start,int length,NSURL* path){
    auto film=[AVMutableComposition composition];
    auto video=[AVURLAsset URLAssetWithURL:silent options:@{AVURLAssetPreferPreciseDurationAndTimingKey:@YES}];
    auto audio=[AVURLAsset URLAssetWithURL:mix options:@{AVURLAssetPreferPreciseDurationAndTimingKey:@YES}];
    NSError *e=nil;
    auto cut=CMTimeMake(length,24);
    for(NSString *kind:@[AVMediaTypeVideo,AVMediaTypeAudio]){
        bool v=[kind isEqualToString:AVMediaTypeVideo];
        auto source=[(v?video:audio)tracksWithMediaType:kind].firstObject;
        auto dest=[film addMutableTrackWithMediaType:kind preferredTrackID:kCMPersistentTrackID_Invalid];
        if(!source||!dest)return false;
        auto range=CMTimeRangeMake(v?kCMTimeZero:CMTimeMake(start,24),cut);
        if(![dest insertTimeRange:range ofTrack:source atTime:kCMTimeZero error:&e])return movieError(@"mix",e);
    }
    auto session=[[AVAssetExportSession alloc]initWithAsset:film presetName:AVAssetExportPresetPassthrough];
    if(!session)return false;
    session.outputFileType=AVFileTypeQuickTimeMovie;session.outputURL=path;session.shouldOptimizeForNetworkUse=YES;
    auto sem=dispatch_semaphore_create(0);
    [session exportAsynchronouslyWithCompletionHandler:^{dispatch_semaphore_signal(sem);}];
    if(dispatch_semaphore_wait(sem,dispatch_time(DISPATCH_TIME_NOW,180LL*NSEC_PER_SEC))!=0){[session cancelExport];return false;}
    return session.status==AVAssetExportSessionStatusCompleted||movieError(@"audio transfer",session.error);
}
static bool shoot(Engine& cam,Frame job,int start,int count,bool hq,NSURL* file,const Notify& cb,int n=0){
    auto manager=[NSFileManager defaultManager];
    NSString* base=[@"." stringByAppendingString:NSUUID.UUID.UUIDString];
    NSURL* parent=file.URLByDeletingLastPathComponent;
    NSURL* silent=[parent URLByAppendingPathComponent:[base stringByAppendingString:@"-v.mov"]];
    NSURL* full=[parent URLByAppendingPathComponent:[base stringByAppendingString:@"-av.mov"]];
    NSURL* mix=sound(job.group);
    bool ok=record(cam,job,start,count,hq,silent,cb,n);
    if(ok&&mix)ok=cb(count,count)&&dub(silent,mix,start,count,full);
    NSURL* finished=mix?full:silent;
    if(ok&&cb(count,count)){
        auto check=[AVURLAsset URLAssetWithURL:finished options:@{AVURLAssetPreferPreciseDurationAndTimingKey:@YES}];
        ok=[check tracksWithMediaType:AVMediaTypeVideo].count==1&&[check tracksWithMediaType:AVMediaTypeAudio].count==(mix?1:0)&&
              abs(CMTimeGetSeconds(check.duration)*24-count)<.01;
        if(ok){
            NSError* e=nil;
            if([manager fileExistsAtPath:file.path])ok=[manager replaceItemAtURL:file withItemAtURL:finished backupItemName:nil options:0 resultingItemURL:nil error:&e];
            else ok=[manager moveItemAtURL:finished toURL:file error:&e];
            if(!ok)movieError(@"saving",e);
        }
    }else ok=false;
    [manager removeItemAtURL:silent error:nil];[manager removeItemAtURL:full error:nil];return ok;
}
static int test(NSString* folder,bool full){
    Engine engine;
    for(NSString* key in (full?@[@"K03"]:@[@"K03",@"P01",@"R01",@"C01"]))@autoreleasepool{
        int i=findTag(key);Frame job=at(i);
        bool pro=[key isEqualToString:@"C01"];
        bool split=[key isEqualToString:@"R01"]||full;
        job.pose.turn(.016f,-.004f);
        job.light.azimuth=12;
        job.compare=split;job.split=.42f;
        job.mode=split?3:0;
        NSString* name=[key stringByAppendingString:full?@"_shot.mov":@"_quick.mov"];
        auto path=[NSURL fileURLWithPath:[folder stringByAppendingPathComponent:name]];
        int start=full?first(i):hero(i),count=full?last(i)-first(i)+1:8;
        auto t=now();
        bool ok=shoot(engine,job,start,count,pro,path,[&](int step,int parts){
            if(step%120==0)fprintf(stderr,"%s %d / %d\n",key.UTF8String,step,parts);return true;
        },full?0:4);
        fprintf(stderr,"%s %s %.2f seconds\n",ok?"Saved":"Failed",name.UTF8String,now()-t);
        if(!ok)return 6;
    }
    return 0;
}
}
