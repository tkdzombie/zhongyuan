// Read through the native macOS media stack as a second, independent decoder.
#import <Foundation/Foundation.h>
#import <CoreMedia/CoreMedia.h>
#import <AVFoundation/AVFoundation.h>
#import <CoreGraphics/CoreGraphics.h>
#import <AudioToolbox/AudioToolbox.h>
#include <cstdio>
#include <cmath>
static const char* utf(NSString *x){return x.UTF8String?:"";}
static int probe(NSString* path){
    NSLog(@"%@",path.lastPathComponent);
    AVURLAsset *a=[AVURLAsset URLAssetWithURL:[NSURL fileURLWithPath:path] options:@{AVURLAssetPreferPreciseDurationAndTimingKey:@YES}];
    NSArray<AVAssetTrack*>* video=[a tracksWithMediaType:AVMediaTypeVideo];
    NSArray<AVAssetTrack*>* audio=[a tracksWithMediaType:AVMediaTypeAudio];
    double duration=CMTimeGetSeconds(a.duration);
    printf("AVFoundation duration %.6f  playable %d  readable %d  channels %zu  pictures %zu\n",duration,a.playable,a.readable,(size_t)audio.count,(size_t)video.count);
    if(!a.playable||!a.readable||!audio.count||video.count!=1)return 1;
    AVAssetTrack *main=video[0];
    auto size=main.naturalSize;
    printf("Raster %.0f x %.0f at %.6f fps\n",size.width,size.height,main.nominalFrameRate);
    if(fabs(main.nominalFrameRate-24.)>.001)return 2;
    AVMediaSelectionGroup *g=[a mediaSelectionGroupForMediaCharacteristic:AVMediaCharacteristicAudible];
    printf("Selectable audio %zu\n",(size_t)g.options.count);
    for(AVMediaSelectionOption *op in g.options)
        printf(" selection  %s %d %s\n",utf(op.displayName),[op isEqual:g.defaultOption],utf(op.extendedLanguageTag));
    for(AVAssetTrack *track in audio){
        auto fmt=(__bridge CMAudioFormatDescriptionRef)track.formatDescriptions.firstObject;
        auto stream=CMAudioFormatDescriptionGetStreamBasicDescription(fmt);
        if(!stream)return 3;
        printf("  track %d  channels %u  rate %.0f  enabled %d  language %s\n",track.trackID,stream->mChannelsPerFrame,stream->mSampleRate,track.enabled,utf(track.extendedLanguageTag));
        if(stream->mSampleRate!=48000)return 4;
    }
    auto locales=a.availableChapterLocales;
    printf("Chapter locales %zu\n",(size_t)locales.count);
    if(locales.count){
        auto ch=[a chapterMetadataGroupsWithTitleLocale:locales.firstObject containingItemsWithCommonKeys:@[]];
        printf("Native chapters %zu :",(size_t)ch.count);
        for(AVTimedMetadataGroup* entry in ch){
            printf(" %.0f %s",CMTimeGetSeconds(entry.timeRange.start),utf(entry.items.firstObject.stringValue));
        }
        puts("");
    }
    auto gen=[AVAssetImageGenerator assetImageGeneratorWithAsset:a];
    gen.requestedTimeToleranceAfter=kCMTimeZero;
    gen.requestedTimeToleranceBefore=kCMTimeZero;
    gen.maximumSize=CGSizeMake(960,960);
    int total=llround(duration*24.);
    for(int f : {0,total/12,total/3,total/2,int(total*.713),int(total*.86),total-2})@autoreleasepool{
        CMTime timestamp=CMTimeMake(f,24);
        CMTime actual;
        NSError *err=nil;
        auto cg=[gen copyCGImageAtTime:timestamp actualTime:&actual error:&err];
        if(cg==nil){NSLog(@"error at frame %d, %@",f,err);return 5;}
        double frame=CMTimeGetSeconds(actual)*24;
        CGImageRelease(cg);
        if(abs(frame-f)>.1){printf("mismatch %d %.3f\n",f,frame);return 6;}
    }
    printf("Native frame access passed at seven timestamps.\n");
    return 0;
}
int main(int argc,const char**argv){
    int code=0;
    for(int i=1;i<argc&&!code;i++)@autoreleasepool{
        code=probe([NSString stringWithUTF8String:argv[i]]);
        fflush(stdout);
    }
    return code;
}
