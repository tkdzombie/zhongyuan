// A 16-bit sRGB PNG sink for Metal RGBA16Unorm frames. No colour conversion or resizing.
#import <Foundation/Foundation.h>
#import <CoreGraphics/CoreGraphics.h>
#import <ImageIO/ImageIO.h>
#include <cstdio>
#include <vector>
#include <cstdlib>
#include <string>
int main(int argc,const char**argv){
    if(argc<4)return 2;
    int w=atoi(argv[1]), h=atoi(argv[2]);
    if(w<=0||h<=0||w>15000||h>15000)return 2;
    size_t pitch=size_t(w)*8;
    std::vector<unsigned short> data(size_t(w)*h*4);
    CGColorSpaceRef space=CGColorSpaceCreateWithName(kCGColorSpaceSRGB);
    for(int i=3;i<argc;i++)@autoreleasepool{
        if(fread(data.data(),1,pitch*h,stdin)!=pitch*h)return 3;
        CGDataProviderRef p=CGDataProviderCreateWithData(nullptr,data.data(),pitch*h,nullptr);
        auto flags=CGBitmapInfo(uint32_t(kCGBitmapByteOrder16Little)|uint32_t(kCGImageAlphaNoneSkipLast));
        CGImageRef img=CGImageCreate(w,h,16,64,pitch,space,flags,p,nullptr,false,kCGRenderingIntentDefault);
        if(!img)return 4;
        auto name=[NSString stringWithUTF8String:argv[i]];
        auto temp=[name stringByAppendingString:@".part"];
        auto url=[NSURL fileURLWithPath:temp];
        auto dst=CGImageDestinationCreateWithURL((__bridge CFURLRef)url,CFSTR("public.png"),1,nullptr);
        if(!dst)return 5;
        auto dict=@{(__bridge NSString*)kCGImagePropertyDPIWidth:@300,(__bridge NSString*)kCGImagePropertyDPIHeight:@300};
        CGImageDestinationAddImage(dst,img,(__bridge CFDictionaryRef)dict);
        if(!CGImageDestinationFinalize(dst))return 6;
        CFRelease(dst);CGImageRelease(img);CGDataProviderRelease(p);
        if(rename([temp fileSystemRepresentation],[name fileSystemRepresentation])!=0)return 7;
    }
    CGColorSpaceRelease(space);
    return 0;
}
