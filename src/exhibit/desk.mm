#include "rig.h"
using studio::Engine;
using studio::Frame;
using studio::Photo;
using studio::Pose;
static NSArray<NSDictionary*>* shots;
static NSArray<NSString*>* chapters;
static NSString *tc(int f){return [NSString stringWithFormat:@"%02d:%02d:%02d",f/1440,(f/24)%60,f%24];}
static int groupFor(int i){return [shots[i][@"group"] intValue];}
static int chapterOf(int i){return [shots[i][@"chapter"] intValue];}
static int first(int i){return [shots[i][@"start"] intValue];}
static int last(int i){return first(i)+[shots[i][@"length"] intValue]-1;}
static int hero(int i){return [shots[i][@"hero"] intValue];}
static NSString *label(int i){return shots[i][@"name"];}
static NSString *tag(int i){return shots[i][@"shot"];}
static int findTag(NSString* name){
    for(int i=0;i<shots.count;i++)if([tag(i) isEqualToString:name])return i;
    return 0;
}
static Frame at(int i){
    Frame f;f.group=groupFor(i);f.f=hero(i);return f;
}
static void report(NSString* title,const Photo& p){
    fprintf(stderr,"%s %d %dx%d n%d %.3fs %lld tri %lld instances\n",title.UTF8String,p->chosen.f,p->w,p->h,p->samples,p->seconds,p->tris,p->instances);
}
static int cards(NSString* path){
    Engine engine;
    for(int i=0;i<shots.count;i++)@autoreleasepool{
        Frame f=at(i);
        auto pic=engine.draw(f,Engine::Card);
        report(tag(i),pic);
        NSString* name=[path stringByAppendingPathComponent:[tag(i) stringByAppendingString:@".png"]];
        if(!pic->exportPNG([NSURL fileURLWithPath:name],false))return 2;
    }
    return 0;
}
static int trial(NSString *dir){
    Engine engine;
    for(NSString* key in @[@"K03",@"R01",@"P01",@"D05",@"E01",@"A02",@"I07",@"H07",@"C01"])@autoreleasepool{
        Frame f=at(findTag(key));
        auto shot=engine.draw(f,Engine::Active);
        bool picked=shot->aim(.52,.57,f.pose);
        report(key,shot);
        f.pose.turn(.076f,-.041f);
        f.pose.dolly(-.223f);
        f.pose.pan(-.041f,.01f,shot->lens.halfTangent);
        f.mode=3;
        auto wire=engine.draw(f,Engine::Polish);
        fprintf(stderr,"picked %d center %.2f %.2f %.2f zoom %.2f / ",picked,f.pose.center.x,f.pose.center.y,f.pose.center.z,f.pose.zoom);
        report(key,wire);
        for(auto photo:{shot,wire}){
            NSString *fname=[NSString stringWithFormat:@"%@_%d.png",key,photo->chosen.mode];
            if(!photo->exportPNG([NSURL fileURLWithPath:[dir stringByAppendingPathComponent:fname]],false))return 2;
        }
    }
    return 0;
}
#ifndef RIG_ONLY
#include "appkit.h"
#endif
int main(int argc,const char **argv){
    @autoreleasepool{
        NSString* opt=argc>1?NS(argv[1]):@"";
        NSString* url=argc>2?[[NSURL fileURLWithPath:NS(argv[2])] standardizedURL].path:nil;
        if(![[NSFileManager defaultManager]changeCurrentDirectoryPath:[[NSBundle mainBundle]resourcePath]])return 2;
        auto d=[NSData dataWithContentsOfFile:@"scene.json"];
        if(!d)return 2;
        NSDictionary* book=[NSJSONSerialization JSONObjectWithData:d options:0 error:nil];
        chapters=book[@"chapters"];shots=book[@"shots"];
        if(shots.count!=123)return 2;
        if([opt isEqualToString:@"--cards"]&&url)return cards(url);
        if([opt isEqualToString:@"--trial"]&&url)return trial(url);
#ifndef RIG_ONLY
        return launch(opt,url);
#else
        return 0;
#endif
    }
}
