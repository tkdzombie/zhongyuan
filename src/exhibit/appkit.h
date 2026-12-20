#pragma once
#include "ink.h"
#include "movie.h"
namespace desk {
using namespace ink;
enum Action {
    None=0,Rail=100,Card=200,Mode=400,Stop=500,Prev,Next,Run,Seek,View,Reset,Save,Wide,Deep,Away,Close,Home,
    Dim,Bright,Light,Cancel,Help,Restore,Single,Compare,Curtain,Palette,RelightReset,Embers,Block,KeyYaw,KeyPitch,KeyPower,LampPower,Mist,ExportClip,Speaker
};
const int passes[]={0,3,4,5,6};
static NSArray<NSString*> *names(){return @[@"光影",@"线框",@"素模",@"法线",@"深度"];}
struct Zone { BoxRect r;int id; };
static NSString* countText(int64_t n){
    NSString *s=[NSString stringWithFormat:@"%lld",n];
    NSMutableString *r=[s mutableCopy];
    for(int i=int(r.length)-3;i>0;i-=3)[r insertString:@"," atIndex:i];
    return r;
}
static NSString* describe(int id){
    if(id>=Card&&id<Mode){
        int i=id-Card;return [NSString stringWithFormat:@"%@   %@      %@    —    %@",tag(i),label(i),tc(first(i)),tc(last(i))];
    }
    if(id>=Rail&&id<Card){
        int i=id-Rail;
        if(i<12)return [NSString stringWithFormat:@"第 %d 章    %@       %@      %d BPM",i+1,chapters[i],tc(960*i),[(@[@72,@96,@120,@144,@96,@144,@72,@96,@120,@144,@96,@72])[i]intValue]];
        return i==12?@"特别镜头   两界同天   ·   20 秒闭合长镜头":@"特别镜头   河灯长明   ·   15 秒竖屏";
    }
    switch(id){
        case Run:return @"空格    循环当前镜头，预览速度取决于显卡";
        case Seek:return @"拖动时间轴选帧     ←  →  逐帧检查     ⇧  加速";
        case Speaker:return @"M    播放或静音当前镜头的双声道混音";
        case ExportClip:return @"⌘ E    按当前机位重拍整个镜头，保留立体声音轨";
        case Save:return @"⌘ S    用当前机位重新渲染 4K、16 位 PNG";
        case Reset:return @"R    恢复原机位、光圈和曝光";
        case Wide:return @"F    隐藏或显示片场控制栏";
        case Deep:return @"D    景深开关，只影响光影画面";
        case Prev:case Next:return @"[    ]    切换相邻镜头";
        case Light:case Dim:case Bright:return @"−  /  +    曝光每次调半档     0    复原";
        case Home:return @"回到当前镜头的推荐帧";
        case Mode:return @"1    电影材质、照明、水面反射及体积雾";
        case Mode+1:return @"2    三角形边线，金色区分部分角色与道具";
        case Mode+2:return @"3    用统一的材质检查轮廓与阴影";
        case Mode+3:return @"4    摄影机空间的表面法线";
        case Mode+4:return @"5    按表面到镜头的距离着色";
        case Compare:case Curtain:return @"W    左侧是光影，右侧是所选分层。拖动竖线比较细节";
        case Palette:case RelightReset:return @"L    设置主光方向、光强、雾与粒子";
        case KeyYaw:case KeyPitch:return @"旋转主光与阴影，双击滑杆恢复原值";
        case KeyPower:case LampPower:return @"每增加 1 EV，光源强度翻倍";
        case Mist:return @"调整沿视线计算的体积雾密度";
        case Embers:return @"切换独立粒子层，保留有实体的灯盏";
        case Help:return @"按 ? 查看快捷键";
        default:return @"拖动环绕      ⇧ 拖动平移      滚动推拉      双击取景      空格播放";
    }
}
static vector<int> subset(int act){
    vector<int> v;
    for(int i=0;i<int(shots.count);++i)if(chapterOf(i)==act)v.push_back(i);
    return v;
}
static int selection(int act){
    NSArray<NSString*>* fav=@[@"A03",@"B03",@"C01",@"D03",@"E01",@"F09",@"G04",@"H07",@"I07",@"J13",@"K03",@"L06",@"R01",@"P01"];
    return findTag(fav[act]);
}
}
using namespace ink;
using namespace desk;
@interface YDViewer : NSView<NSWindowDelegate> {
    @public
    Engine engine;
    dispatch_queue_t work;
    std::atomic<int> generation;
    NSTrackingArea *tracking;
    NSTimer *timer;
    NSMutableDictionary *thumbs;
    Frame frame;
    Photo shown;
    NSImage *screen,*other;
    vector<Zone> zones;
    BoxRect gate,track;
    int selected,hover,drag,printing,noticeId,polishing;
    float progress;
    bool busy,playing,solo,help,held,palette,closed;
    double motionTime,began;
    bool recording,highQuality,canListen,muted;
    AVAudioPlayer* player;
    int motionFrame;
    Pt pointer;
    NSString* notice;
}
-(void)refresh;
-(void)change:(int)i;
-(void)performAction:(int)key;
-(void)publish:(NSURL*)url;
-(void)photograph:(NSURL*)url master:(bool)master;
@end

@implementation YDViewer
-(instancetype)initWithFrame:(NSRect)r{
    if((self=[super initWithFrame:r])){
        work=dispatch_queue_create("film.yideng.render",dispatch_queue_attr_make_with_qos_class(DISPATCH_QUEUE_SERIAL,QOS_CLASS_USER_INITIATED,0));
        generation=0;thumbs=[NSMutableDictionary dictionary];
        selected=selection(10);frame=at(selected);canListen=rushes::sound(studio::Feature)!=nil;
        self.focusRingType=NSFocusRingTypeNone;
        self.wantsLayer=YES;
    }
    return self;
}
-(BOOL)isFlipped{return YES;}
-(BOOL)isOpaque{return YES;}
-(BOOL)acceptsFirstResponder{return YES;}
-(BOOL)acceptsFirstMouse:(NSEvent*)e{return YES;}
-(void)windowWillClose:(NSNotification*)n{
    closed=true;generation++;[timer invalidate];timer=nil;[player stop];player=nil;
}
-(void)windowDidResignKey:(NSNotification*)note{
    if(playing)[self pause];
    drag=None;held=false;hover=0;self.needsDisplay=YES;
}
-(void)updateTrackingAreas{
    [super updateTrackingAreas];
    if(tracking)[self removeTrackingArea:tracking];
    tracking=[[NSTrackingArea alloc]initWithRect:NSZeroRect options:NSTrackingMouseMoved|NSTrackingMouseEnteredAndExited|NSTrackingActiveInKeyWindow|NSTrackingInVisibleRect owner:self userInfo:nil];
    [self addTrackingArea:tracking];
}
-(NSImage*)thumb:(int)i{
    NSImage* p=thumbs[@(i)];
    if(!p){
        p=[[NSImage alloc]initWithContentsOfFile:[NSString stringWithFormat:@"cards/%@.png",tag(i)]];
        if(p)thumbs[@(i)]=p;
    }
    return p;
}
-(void)toast:(NSString*)t{
    notice=t;int n=++noticeId;
    self.needsDisplay=YES;
    dispatch_after(dispatch_time(DISPATCH_TIME_NOW,1900*NSEC_PER_MSEC),dispatch_get_main_queue(),^{
        if(n==self->noticeId){self->notice=nil;self.needsDisplay=YES;}
    });
}
-(void)hit:(BoxRect)r key:(int)i{zones.push_back({r,i});}
-(int)keyAt:(Pt)p{
    for(auto v=zones.rbegin();v!=zones.rend();++v)if(NSPointInRect(p,v->r))return v->id;
    return 0;
}
-(void)chip:(NSString*)label in:(BoxRect)r key:(int)i active:(bool)on{
    bool hot=hover==i;
    if(on||hot)fill(r,on?0x483420:0x222c37,6);
    if(on)bezel(r,0x775937,1,6);
    text(label,r,12.5,on?0xffd9a6:hot?white:washed,Strong,.5,.4);
    [self hit:r key:i];
}
-(void)bar:(double)w pane:(double)p{
    fill(box(0,0,w,65),top);fill(box(0,64,w,1),border);
    crane(21,15,39);
    text(@"一灯归",box(71,3,p-76,54),26,0xf5d79d,Emblem,0,3);
    fill(box(p-1,19,1,27),0x35404c);
    text(@"三维片场",box(p+22,0,105,64),16,white,Title,0,2);
    double sw=std::clamp((w-p-483)/5.,50.,76.);
    double x=round(p+137+max(0.,(w-p-503-5*sw)*.31));
    fill(box(x-4,11,5*sw+8,42),0x070d13,8);
    for(int i=0;i<5;i++){
        BoxRect b=box(x+i*sw,15,sw,34);
        [self chip:names()[i] in:b key:Mode+i active:frame.mode==passes[i]];
    }
    [self chip:@"复原" in:box(w-317,15,57,34) key:Reset active:false];
    [self chip:@"导出动画" in:box(w-252,15,84,34) key:ExportClip active:false];
    bezel(box(w-252,15,84,34),0x46525f,1,6);
    BoxRect save=box(w-157,14,108,36);
    fill(save,hover==Save?0xffda9c:brassInk,6);
    bezel(box(w-144,26,16,12),0x29190e,1.5,2);
    ring(w-136,32,3.6,0x29190e,1.3);
    fill(box(w-140,24,8,2.5),0x29190e,1);
    text(@"拍摄 4K",box(w-122,14,67,36),13,0x261709,Strong,.5,.4);
    [self hit:save key:Save];
    BoxRect helpBox=box(w-43,15,36,34);
    ring(w-26,32,9,hover==Help?brassInk:mute,1.3);
    text(@"?",helpBox,13,hover==Help?brassInk:washed,Strong,.5);
    [self hit:helpBox key:Help];
}
-(void)directory:(double)p height:(double)h{
    fill(box(0,65,p,h-65),sidebar);fill(box(p-1,65,1,h-65),border);
    double step=std::min(51.,floor((h-65-42-44-50)/14.));
    double y=65;
    text(@"正片",box(23,y,73,42),12,mute,Strong,0,2);
    text(@"121 镜",box(72,y,p-94,42),11.5,mute,Numeric,1);
    y+=42;
    int act=chapterOf(selected);
    for(int i=0;i<14;i++){
        if(i==12){
            fill(box(21,y+8,p-43,1),border);
            text(@"特别镜头",box(23,y+9,p-45,35),12,mute,Strong,0,1.5);y+=44;
        }
        BoxRect b=box(9,y+1,p-19,step-2);
        bool on=i==act,hot=hover==Rail+i;
        if(on||hot)fill(b,on?0x312820:0x1b2630,5);
        if(on)fill(box(10,y+step*.26,3,step*.48),brassInk,1);
        NSString* num=i<12?[NSString stringWithFormat:@"%02d",i+1]:(i==12?@"横":@"竖");
        text(num,box(23,y,22,step),11.6,on?brassInk:mute,Numeric);
        text(chapters[i],box(54,y,p-104,step),step<34?13:14,on?0xffd6a1:hot?white:0xc9d0d6,on?Strong:Text,0,1);
        NSString* tm=i<12?[tc(i*960)substringToIndex:5]:(i==12?@"20 s":@"15 s");
        text(tm,box(p-68,y,46,step),11,on?brassInk:mute,Numeric,1,.15);
        [self hit:b key:Rail+i];y+=step;
    }
    if(h-y>47){
        fill(box(23,h-46,p-46,1),border);
        circle(28,h-23,2.8,0x7eafa5);
        text(@"Metal",box(40,h-45,57,43),11,mute,Text);
        [self chip:!canListen?@"无音轨":muted?@"声音  关":@"声音  开" in:box(p-102,h-38,85,30) key:Speaker active:false];
    }
}
-(void)cameraLine:(double)x width:(double)w{
    double y=65;
    text(tag(selected),box(x,y,40,48),13,brassInk,Numeric,0,.6);
    text(label(selected),box(x+45,y,200,48),20,white,Title,0,1.5);
    bool picked=frame.pose.free();
    if(w>993)text(picked?@"自由机位":@"原始机位",box(x+228,y,93,48),12,picked?brassInk:mute);
    if(shown){
        NSString *stat=[NSString stringWithFormat:@"%@ 三角面    ·    %@ 实例    ·    %.1f°",countText(shown->tris),countText(shown->instances),shown->hfov];
        text(stat,box(x+211,y,w-503,48),11.5,mute,Numeric,1,.1);
    }
    [self chip:@"对照" in:box(x+w-260,74,59,30) key:Compare active:frame.compare];
    [self chip:@"布光" in:box(x+w-193,74,59,30) key:Palette active:palette];
    [self chip:frame.allSharp?@"全清晰":@"景深" in:box(x+w-124,74,70,30) key:Deep active:frame.allSharp];
    fill(box(x+w-48,79,1,20),border);
    Col c=rgb6(hover==Wide?brassInk:washed);[c setStroke];
    for(int a:{-1,1})for(int b:{-1,1}){
        double u=x+w-17+a*8,v=89+b*7;
        line(u,v,u-5*a,v,hover==Wide?brassInk:washed,1.5);line(u,v,u,v-5*b,hover==Wide?brassInk:washed,1.5);
    }
    [self hit:box(x+w-37,69,38,40) key:Wide];
}
#include "palette.h"
-(void)project:(BoxRect)r{
    fill(r,0x030609,2);
    NSImage* pic=screen?:[self thumb:selected];
    gate=inside(pic.size,r);
    if(pic)image(pic,gate);
    [self hit:gate key:View];
    if(frame.compare&&screen&&other)[self curtain];
    if(!screen){
        fill(gate,0x030609,0,.38);
        BoxRect msg=box(midx(gate)-83,midy(gate)-19,166,38);
        fill(msg,0x09131c,6,.9);text(@"正在搭建三维场景",msg,13,white,Text,.5,1);
    }
    if(notice||solo){
        NSString *n=notice?:@"F   恢复片场";
        double a=[n sizeWithAttributes:@{NSFontAttributeName:font(12,Text)}].width;
        BoxRect b=box(midx(r)-(a+44)*.5,NSMaxY(r)-54,a+44,32);
        fill(b,0x090d12,5,.89);text(n,b,12,white,Text,.5);
        if(solo)[self hit:b key:Wide];
    }
}
-(void)transport:(double)x width:(double)w y:(double)y{
    double center=y+27;
    for(int j=0;j<3;j++){
        int act=j==0?Prev:j==1?Run:Next;
        unsigned fg=act==Run?0x281c10:hover==act?brassInk:washed;
        double mx=x+15+35*j;
        if(j==1){
            circle(mx,center,15,hover==Run?0xffda9b:brassInk);
            if(playing){fill(box(mx-4.5,center-5,3.2,10),fg,.8);fill(box(mx+1.4,center-5,3.2,10),fg,.8);}
            else poly({pt(mx-3.5,center-6),pt(mx+6,center),pt(mx-3.5,center+6)},fg);
        }else{
            double d=j==0?-1:1;
            poly({pt(mx-4*d,center-6),pt(mx+4*d,center),pt(mx-4*d,center+6)},fg);
            line(mx+d*6,center-6,mx+d*6,center+6,fg,1.6);
        }
        [self hit:box(mx-16,y+9,32,36) key:act];
    }
    int range=last(selected)-first(selected);
    double pct=double(frame.f-first(selected))/max(1,range);
    BoxRect code=box(x+112,y+8,76,38);
    text(tc(frame.f),code,14,hover==Home?white:brassInk,Numeric,.5,.4);[self hit:code key:Home];
    track=box(x+208,y+9,max(110.,w-472),36);
    double px=NSMinX(track),length=NSWidth(track);
    fill(box(px,center-1,length,2),0x42505c);
    fill(box(px,center-1,length*pct,2),brassInk);
    for(int j=0;j<=range;j+=range>200?12:6){
        double tx=px+length*j/range;
        double span=j%24==0?6:2;
        line(tx,center-span,tx,center+span,j<=pct*range?dimGold:dusk,1);
    }
    double mark=px+length*pct;
    line(mark,center-10,mark,center+10,0xf7c578,2);circle(mark,center,hover==Seek||drag==Seek?5.7:4.5,0xffda9e);
    [self hit:NSInsetRect(track,-5,0) key:Seek];
    text([NSString stringWithFormat:@"%d / %d",frame.f-first(selected)+1,range+1],box(x+w-244,y,75,54),12,mute,Numeric,.5);
    fill(box(x+w-154,y+15,1,24),border);
    [self chip:@"−" in:box(x+w-140,y+12,34,30) key:Dim active:false];
    auto value=[NSString stringWithFormat:@"%+.1f EV",frame.ev];
    text(value,box(x+w-103,y+12,65,30),12,frame.ev!=0?brassInk:washed,Numeric,.5);
    [self hit:box(x+w-103,y+12,65,30) key:Light];
    [self chip:@"＋" in:box(x+w-34,y+12,34,30) key:Bright active:false];
}
-(void)strip:(double)x width:(double)w y:(double)y{
    auto group=subset(chapterOf(selected));
    int n=(int)group.size();
    if(n==1){
        int len=last(selected)+1;
        double space=w/float(len/30);
        double a=space*frame.f/30.;
        for(int j=0;j<len;j+=30){
            double left=x+space*j/30.;
            BoxRect b=box(left,y+7,space-3,36);
            bool past=j<=frame.f;
            fill(b,past?0x33291f:0x17202b,2);
            text(tc(j),b,space<70?10:11,past?brassInk:mute,Numeric,.5);
        }
        fill(box(x+a-1,y+2,2,46),brassInk);
        text(n==1&&frame.group==1?@"两界同天    20 秒    ·    32 拍    ·    连续运镜":@"河灯长明    15 秒    ·    竖屏长镜头",box(x,y+44,w,28),11.5,mute,Text,.5,.3);
        [self hit:box(x,y,w,46) key:Single];return;
    }
    double gutter=n>=12?5:7;
    double dw=(w-(n-1)*gutter)/n;
    for(int j=0;j<n;j++){
        int i=group[j];double u=x+j*(dw+gutter);
        bool on=selected==i,hot=hover==Card+i;
        unsigned c=on?brassInk:hot?white:mute;
        BoxRect b=box(u,y+2,dw,46);
        fill(b,0x05080d,2);
        NSImage *photo=[self thumb:i];
        [NSGraphicsContext saveGraphicsState];NSRectClip(b);
        double scale=max(dw/photo.size.width,46./photo.size.height);
        double pw=photo.size.width*scale,ph=photo.size.height*scale;
        image(photo,box(midx(b)-pw*.5,midy(b)-ph*.5,pw,ph),on||hot?1.:.78);
        [NSGraphicsContext restoreGraphicsState];
        if(on||hot)bezel(NSInsetRect(b,-1,-1),c,on?2:1,2);
        auto key=dw>125?[NSString stringWithFormat:@"%@  %@",tag(i),label(i)]:tag(i);
        text(key,box(u,y+51,dw,20),11.2,c,Numeric,.5,.18);
        [self hit:box(u,y,dw,72) key:Card+i];
    }
}
-(void)footer:(double)x width:(double)w y:(double)y{
    fill(box(x,y,w,1),border);
    text(describe(hover),box(x,y,w-178,37),11.5,hover!=None&&hover!=View?brassInk:mute);
    NSString *v=playing?@"循环预览":busy?(polishing?@"正在细化":@"正在取景"):shown?[NSString stringWithFormat:@"%d × %d   ·   %d 次采样",shown->w,shown->h,shown->samples]:@"Metal";
    text(v,box(x+w-180,y,180,37),11.5,busy?dimGold:mute,Numeric,1);
}
-(void)overlay:(BoxRect)b{
    double x=midx(b),y=midy(b);
    fill(b,0x010406,0,.69);zones.clear();
    if(printing){
        BoxRect pane=box(x-210,y-90,420,180);
        fill(pane,top,14);bezel(pane,border,1,14);
        text(printing==2?@"取消中":(recording?@"拍摄整镜":@"单帧摄影"),box(x-175,y-74,169,35),20,white,Title);
        text([NSString stringWithFormat:@"%.0f%%",progress*100],box(x+94,y-74,81,35),15,brassInk,Numeric,1);
        fill(box(x-175,y-19,350,4),border,2);fill(box(x-175,y-19,350*progress,4),brassInk,2);
        if(recording){
            int total=last(selected)-first(selected)+1;
            NSString *caption=[NSString stringWithFormat:@"%@     %d / %d 帧",highQuality?@"4K  ·  ProRes":@"高清  ·  H.264",int(progress*total),total];
            text(caption,box(x-175,y,266,32),13,white,Numeric);
            NSString* wait=progress>.993?@"正在封装":progress>.042?[NSString stringWithFormat:@"预计剩余  %@",[tc(int((now()-began)*(1-progress)/progress)*24)substringToIndex:5]]:@"正在计算第一组画面";
            text(wait,box(x-175,y+29,266,29),12,mute,Numeric);
        }else text(@"4K   ·   16 位 PNG   ·   64 次采样",box(x-175,y+6,241,37),13,washed);
        [self chip:@"取消" in:box(x+97,y+10,78,32) key:Cancel active:true];
        return;
    }
    BoxRect pane=box(x-274,y-226,548,452);
    fill(pane,top,14);bezel(pane,0x574939,1,14);
    crane(x-242,y-202,41);text(@"三维片场",box(x-190,y-211,200,55),22,white,Title,0,2);
    [self chip:@"返回" in:box(x+169,y-199,74,32) key:Help active:true];
    NSArray *content=@[@[@"拖动  /  滚动",@"环绕模型  /  推拉摄影机"],@[@"⇧ 拖动  /  右键拖动",@"沿取景画面平移"],@[@"双击模型",@"将点击处设为取景中心和焦点"],@[@"空格     ←    →",@"循环当前镜头     逐帧走片"],@[@"[    ]     /    ↑    ↓",@"切换镜头  /  切换章节"],@[@"1  2  3  4  5",@"光影、线框、素模、法线、深度"],@[@"W   /   L   /   D",@"对照分屏  /  现场布光  /  景深开关"],@[@"R  /  F  /  ⌘ S",@"机位复原  /  隐藏面板  /  拍摄 4K"]];
    int j=0;
    for(NSArray* row in content){
        double v=y-143+j++*35;
        fill(box(x-239,v,478,1),border);
        text(row[0],box(x-238,v,190,35),13,brassInk,Strong);
        text(row[1],box(x-22,v,265,35),13.5,white);
    }
    text(@"M 切换声音，⌘ E 重拍整镜。自由机位可见原取景范围外的布景边缘。",box(x-239,y+155,484,46),12,mute);
}
-(void)drawRect:(NSRect)dirty{
    BoxRect b=self.bounds;
    double w=NSWidth(b),h=NSHeight(b);
    double p=std::clamp(round(w*.145),180.,222.);
    double x=p+23,a=w-x-23;
    zones.clear();fill(b,night);
    if(solo)[self project:b];
    else{
        [self bar:w pane:p];[self directory:p height:h];[self cameraLine:x width:a];
        [self project:box(x,113,a,h-113-175)];
        [self transport:x width:a y:h-175];
        [self strip:x width:a y:h-121];[self footer:x width:a y:h-37];
    }
    if(palette&&!solo)[self instruments:box(x,113,a,h-113-175)];
    if(printing||help)[self overlay:b];
}
// Only the render queue touches the Metal scene graph. A newer request cancels
// refinement at a sub-sample boundary. While dragging, always show the last completed pose.
-(void)issue:(bool)finish{
    if(busy||printing||closed)return;
    busy=true;polishing=finish;
    Frame job=frame;
    int key=generation.load();
    int scene=selected;
    dispatch_async(work,^{
        @autoreleasepool{
            auto fresh=[&](int a,int b){return !finish||self->generation.load()==key;};
            Photo result=self->engine.draw(job,finish?Engine::Polish:Engine::Active,fresh);
            dispatch_async(dispatch_get_main_queue(),^{
                self->busy=false;
                if(self->closed||self->printing)return;
                if(result&&scene==self->selected&&job.mode==self->frame.mode){
                    self->shown=result;
                    self->screen=result->ns();
                    self->other=result->layer?result->layer->ns():nil;
                    self.needsDisplay=YES;
                }
                if(self->generation.load()!=key){[self issue:false];return;}
                if(!finish&&!self->playing&&!self->held){
                    dispatch_after(dispatch_time(DISPATCH_TIME_NOW,119*NSEC_PER_MSEC),dispatch_get_main_queue(),^{
                        if(self->generation.load()==key&&!self->playing&&!self->held)[self issue:true];
                    });
                }
            });
        }
    });
}
-(void)refresh{
    if(printing||closed)return;
    ++generation;self.needsDisplay=YES;
    [self issue:false];
}
-(void)pause{
    if(!playing)return;
    playing=false;[timer invalidate];timer=nil;[player stop];player=nil;
    [self refresh];
}
-(void)tick:(NSTimer*)v{
    if(!playing||busy||printing)return;
    int sec=int(floor((now()-motionTime)*24));
    int begin=first(selected),n=last(selected)+1-begin;
    int sample=begin+(motionFrame-begin+sec)%n;
    if(player&&player.isPlaying)sample=begin+int(floor(player.currentTime*24.))%n;
    if(frame.f==sample)return;
    frame.f=sample;[self refresh];
}
-(void)listen{
    [player stop];player=nil;motionTime=now();motionFrame=frame.f;
    if(muted||!canListen||!playing)return;
    auto clip=rushes::segment(frame.group,first(selected),last(selected)-first(selected)+1);
    if(!clip)return;
    NSError *e=nil;
    player=[[AVAudioPlayer alloc]initWithData:clip error:&e];
    if(!player)return;
    player.numberOfLoops=-1;
    player.currentTime=(frame.f-first(selected))/24.;
    if(![player play]){player=nil;[self toast:@"音频设备暂不可用"];}
}
-(void)play{
    if(playing){[self pause];return;}
    playing=true;[self listen];
    timer=[NSTimer timerWithTimeInterval:1./72 target:self selector:@selector(tick:) userInfo:nil repeats:YES];
    [NSRunLoop.mainRunLoop addTimer:timer forMode:NSRunLoopCommonModes];
    [self refresh];
}
-(void)change:(int)i{
    if(printing||i<0||i>=int(shots.count))return;
    [self pause];
    Frame f=at(i);f.mode=frame.mode;f.allSharp=frame.allSharp;f.compare=frame.compare;f.split=frame.split;
    frame=f;selected=i;canListen=rushes::sound(frame.group)!=nil;held=false;drag=0;notice=nil;
    screen=nil;other=nil;shown.reset();
    [self refresh];
}
-(void)step:(int)n{
    if(printing)return;
    [self pause];
    int target=frame.f+n;
    if(target>last(selected)||target<first(selected)){
        if(frame.group!=studio::Feature||target<0||target>=11520)target=std::clamp(target,first(selected),last(selected));
        else{
            int i=selected;
            while(target>last(i))++i;
            while(target<first(i))--i;
            [self change:i];
        }
    }
    frame.f=target;[self refresh];
}
-(void)publish:(NSURL*)dest{
    if(printing||closed)return;
    [self pause];
    progress=0;printing=1;Frame job=frame;
    int key=++generation;
    self.needsDisplay=YES;
    dispatch_async(work,^{
        @autoreleasepool{
            auto fresh=[&](int step,int n){
                if(self->generation.load()!=key)return false;
                if(step%2==0)dispatch_async(dispatch_get_main_queue(),^{
                    if(self->printing&&key==self->generation.load()){
                        self->progress=step/float(n);self.needsDisplay=YES;
                    }
                });
                return true;
            };
            auto p=self->engine.draw(job,Engine::Print,fresh);
            bool abort=(!p||key!=self->generation.load());
            bool ok=(!abort&&p->exportPNG(dest,true));
            dispatch_async(dispatch_get_main_queue(),^{
                self->printing=false;
                if(self->closed)return;
                [self toast:ok?@"已保存 4K 剧照":(abort?@"已取消拍摄":@"保存失败，请检查文件夹和可用空间")];
                [self refresh];
            });
        }
    });
}
#include "animate.h"
-(void)saveDocument:(id)sender{
    if(printing||closed||help)return;
    [self pause];
    auto panel=[NSSavePanel savePanel];panel.allowedContentTypes=@[UTTypePNG];
    panel.canCreateDirectories=YES;
    int pass=0;while(pass<4&&passes[pass]!=frame.mode)pass++;
    panel.nameFieldStringValue=[NSString stringWithFormat:@"一灯归-%@-%@-%05d-%@.png",tag(selected),label(selected),frame.f,frame.compare?@"光影对照":names()[pass]];
    panel.prompt=@"拍摄";panel.title=@"拍摄 4K 画面";
    panel.message=@"以当前机位和显示模式重渲，保存为 16 位 PNG。";
    [panel beginSheetModalForWindow:self.window completionHandler:^(NSModalResponse result){
        if(result==NSModalResponseOK)[self publish:panel.URL];
    }];
}
-(void)performAction:(int)key{
    if(printing){if(key==Cancel){++generation;printing=2;}return;}
    if(key==Help){[self pause];help=!help;self.needsDisplay=YES;return;}
    if(help)return;
    if(key>=Rail&&key<Card){[self change:selection(key-Rail)];return;}
    if(key>=Card&&key<Mode){[self change:key-Card];return;}
    if(key>=Mode&&key<Mode+5){frame.mode=passes[key-Mode];if(!frame.mode)frame.compare=false;[self refresh];return;}
    switch(key){
        case Prev:[self change:(selected+int(shots.count)-1)%int(shots.count)];return;
        case Next:[self change:(selected+1)%int(shots.count)];return;
        case Save:[self saveDocument:nil];return;
        case ExportClip:[self exportClip:nil];return;
        case Speaker:if(canListen){muted=!muted;[self listen];[self toast:muted?@"声音已关":@"声音已开"]; }return;
        case Run:[self play];return;
        case Deep:frame.allSharp=!frame.allSharp;break;
        case Wide:solo=!solo;hover=0;self.needsDisplay=YES;return;
        case Palette:palette=!palette;solo=false;self.needsDisplay=YES;return;
        case RelightReset:frame.light=studio::Lighting{};break;
        case Embers:frame.light.embers=!frame.light.embers;break;
        case Compare:frame.compare=!frame.compare;if(frame.compare&&!frame.mode)frame.mode=3;break;
        case Reset:frame.light=studio::Lighting{};frame.pose=Pose{};frame.ev=0;frame.allSharp=false;[self toast:@"原机位"];break;
        case Home:[self pause];frame.f=hero(selected);break;
        case Dim:frame.ev=max(-3.f,frame.ev-.5f);break;
        case Bright:frame.ev=min(3.f,frame.ev+.5f);break;
        case Light:frame.ev=0;break;
        default:return;
    }
    [self refresh];
}
-(void)seek:(Pt)pt{
    double t=(pt.x-NSMinX(track))/NSWidth(track);
    if(drag==Single){
        for(auto &b:zones)if(b.id==Single)t=(pt.x-NSMinX(b.r))/NSWidth(b.r);
    }
    frame.f=first(selected)+int(round(sat(t)*(last(selected)-first(selected))));
    [self refresh];
}
-(Pt)where:(NSEvent*)e{return [self convertPoint:e.locationInWindow fromView:nil];}
-(void)mouseMoved:(NSEvent*)e{
    int i=[self keyAt:[self where:e]];
    if(i!=hover){
        hover=i;[hover==View?NSCursor.openHandCursor:((hover==Seek||hover==Curtain||(hover>=KeyYaw&&hover<=Mist))?NSCursor.resizeLeftRightCursor:hover?NSCursor.pointingHandCursor:NSCursor.arrowCursor) set];
        self.needsDisplay=YES;
    }
}
-(void)mouseExited:(NSEvent*)e{hover=0;[NSCursor.arrowCursor set];self.needsDisplay=YES;}
-(void)mouseDown:(NSEvent*)e{
    [self.window makeFirstResponder:self];Pt x=[self where:e];pointer=x;
    int key=[self keyAt:x];
    if(help&&key!=Help){[self performAction:Help];return;}
    if(key==Curtain){
        drag=key;[self partition:x];return;
    }
    if(key>=KeyYaw&&key<=Mist){
        [self pause];drag=key;held=true;
        if(e.clickCount==2)for(auto z:zones)if(z.id==key)x.x=midx(z.r);
        [self relight:key point:x];return;
    }
    if(key==View){
        [self pause];
        if(e.clickCount==2&&shown&&screen){
            auto p=shown->chosen.pose;
            bool taken=shown->aim((x.x-NSMinX(gate))/NSWidth(gate),(x.y-NSMinY(gate))/NSHeight(gate),p);
            if(taken){
                frame.f=shown->chosen.f;frame.pose=p;[self toast:@"已设置取景中心"];[self refresh];
            }else [self toast:@"请选择近处的模型"];
            return;
        }
        drag=View;held=true;[NSCursor.closedHandCursor set];
    }else if(key==Seek||key==Single){
        [self pause];drag=key;held=true;[self seek:x];
    }else [self performAction:key];
}
-(void)mouseDragged:(NSEvent*)e{
    if(drag==Curtain){[self partition:[self where:e]];return;}
    if(!held||printing||help)return;
    Pt q=[self where:e];double dx=q.x-pointer.x,dy=q.y-pointer.y;pointer=q;
    if(drag>=KeyYaw&&drag<=Mist){[self relight:drag point:q];return;}
    if(drag==View){
        float w=max(1.,NSWidth(gate));
        if(e.buttonNumber!=0||(e.modifierFlags&NSEventModifierFlagShift))
            frame.pose.pan(dx/w,dy/w,shown?shown->lens.halfTangent:.56f);
        else frame.pose.turn(dx/w,dy/w);
        [self refresh];
    }else if(drag==Seek||drag==Single)[self seek:q];
}
-(void)mouseUp:(NSEvent*)e{
    if(drag==Curtain)drag=0;
    if(held){held=false;drag=0;[self refresh];}
    hover=0;[self mouseMoved:e];
}
-(void)rightMouseDown:(NSEvent*)e{if([self keyAt:[self where:e]]==View)[self mouseDown:e];}
-(void)rightMouseDragged:(NSEvent*)e{[self mouseDragged:e];}
-(void)rightMouseUp:(NSEvent*)e{[self mouseUp:e];}
-(void)scrollWheel:(NSEvent*)e{
    if(printing||help||[self keyAt:[self where:e]]!=View||!NSPointInRect([self where:e],gate))return;
    [self pause];
    float scale=e.hasPreciseScrollingDeltas?.0042f:.087f;
    frame.pose.dolly(std::clamp(-float(e.scrollingDeltaY)*scale,-.48f,.48f));[self refresh];
}
-(void)magnifyWithEvent:(NSEvent*)e{
    if(printing||help||!NSPointInRect([self where:e],gate))return;
    [self pause];frame.pose.dolly(-e.magnification);[self refresh];
}
-(void)keyDown:(NSEvent*)e{
    if(!e.charactersIgnoringModifiers.length)return;
    unichar k=[e.charactersIgnoringModifiers.lowercaseString characterAtIndex:0];
    if(e.keyCode==53){if(printing)[self performAction:Cancel];else if(help)[self performAction:Help];else if(solo)[self performAction:Wide];else if(palette)[self performAction:Palette];else [self pause];return;}
    if(k=='?'||k=='/'){[self performAction:Help];return;}
    if(help||printing)return;
    if(e.modifierFlags&NSEventModifierFlagCommand){[super keyDown:e];return;}
    int inc=e.modifierFlags&NSEventModifierFlagShift?12:1;
    if(k>='1'&&k<='5'){[self performAction:Mode+k-'1'];return;}
    switch(k){
        case ' ':[self performAction:Run];break;
        case NSLeftArrowFunctionKey:[self step:-inc];break;
        case NSRightArrowFunctionKey:[self step:inc];break;
        case NSUpArrowFunctionKey:[self performAction:Rail+(chapterOf(selected)+13)%14];break;
        case NSDownArrowFunctionKey:[self performAction:Rail+(chapterOf(selected)+1)%14];break;
        case 'r':[self performAction:Reset];break;
        case 'f':[self performAction:Wide];break;
        case 'd':[self performAction:Deep];break;
        case 'w':[self performAction:Compare];break;
        case 'm':[self performAction:Speaker];break;
        case 'l':[self performAction:Palette];break;
        case '[':[self performAction:Prev];break;
        case ']':[self performAction:Next];break;
        case '+':case '=':[self performAction:Bright];break;
        case '-':[self performAction:Dim];break;
        case '0':[self performAction:Light];break;
        default:[super keyDown:e];
    }
}
@end
@interface StudioHost:NSObject<NSApplicationDelegate>
@property(strong)NSWindow *window;
@property(strong)YDViewer *display;
@end
@implementation StudioHost
-(BOOL)applicationShouldTerminateAfterLastWindowClosed:(NSApplication*)s{return YES;}
-(void)applicationDidFinishLaunching:(NSNotification*)n{
    BoxRect f=NSScreen.mainScreen.visibleFrame;
    double width=min(1536.,floor(NSWidth(f)*.96));
    double height=min(940.,floor((NSHeight(f)-31)*.963));
    auto mask=NSWindowStyleMaskTitled|NSWindowStyleMaskClosable|NSWindowStyleMaskMiniaturizable|NSWindowStyleMaskResizable;
    auto w=[[NSWindow alloc]initWithContentRect:box(0,0,width,height) styleMask:mask backing:NSBackingStoreBuffered defer:NO];
    self.window=w;
    w.releasedWhenClosed=NO;
    w.title=@"一灯归   ·   三维片场";
    w.titlebarAppearsTransparent=YES;
    w.appearance=[NSAppearance appearanceNamed:NSAppearanceNameDarkAqua];
    w.backgroundColor=rgb6(top);
    w.contentMinSize=NSMakeSize(970,630);
    w.collectionBehavior=NSWindowCollectionBehaviorFullScreenPrimary;
    auto v=[[YDViewer alloc]initWithFrame:w.contentView.bounds];self.display=v;
    v.autoresizingMask=NSViewWidthSizable|NSViewHeightSizable;
    w.contentView=v;w.delegate=v;w.acceptsMouseMovedEvents=YES;
    [w center];[w makeFirstResponder:v];[w makeKeyAndOrderFront:nil];
    [NSApp activateIgnoringOtherApps:YES];[v refresh];
}
@end
static void installMenus(){
    auto bar=[NSMenu new];
    auto add=^(NSString* title){
        auto menu=[[NSMenu alloc]initWithTitle:title];
        auto item=[bar addItemWithTitle:title action:nil keyEquivalent:@""];
        item.submenu=menu;return menu;
    };
    auto a=add(@"一灯归");
    [a addItemWithTitle:@"关于「一灯归」" action:@selector(orderFrontStandardAboutPanel:) keyEquivalent:@""];
    [a addItem:NSMenuItem.separatorItem];
    [a addItemWithTitle:@"隐藏三维片场" action:@selector(hide:) keyEquivalent:@"h"];
    [a addItemWithTitle:@"退出三维片场" action:@selector(terminate:) keyEquivalent:@"q"];
    auto b=add(@"文件");
    [b addItemWithTitle:@"拍摄 4K 剧照…" action:@selector(saveDocument:) keyEquivalent:@"s"];
    [b addItemWithTitle:@"导出当前镜头…" action:@selector(exportClip:) keyEquivalent:@"e"];
    [b addItemWithTitle:@"关闭窗口" action:@selector(performClose:) keyEquivalent:@"w"];
    auto c=add(@"窗口");
    [c addItemWithTitle:@"最小化" action:@selector(performMiniaturize:) keyEquivalent:@"m"];
    [c addItemWithTitle:@"缩放" action:@selector(performZoom:) keyEquivalent:@""];
    auto full=[c addItemWithTitle:@"进入全屏幕" action:@selector(toggleFullScreen:) keyEquivalent:@"f"];
    full.keyEquivalentModifierMask=NSEventModifierFlagCommand|NSEventModifierFlagControl;
    NSApp.mainMenu=bar;
}
#include "check.h"
static int launch(NSString* opt,NSString* url){
    [NSApplication sharedApplication];
    if([opt isEqualToString:@"--icons"]&&url){ink::icon(url);return 0;}
    if([opt isEqualToString:@"--check"]&&url)return inspectDesk(url);
    if([opt isEqualToString:@"--film"]&&url)return rushes::test(url,false);
    if([opt isEqualToString:@"--shot"]&&url)return rushes::test(url,true);
    [NSApp setActivationPolicy:NSApplicationActivationPolicyRegular];
    installMenus();
    StudioHost* host=[StudioHost new];
    NSApp.delegate=host;[NSApp run];(void)host.window;return 0;
}
