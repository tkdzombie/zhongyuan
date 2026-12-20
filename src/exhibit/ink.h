#pragma once
// The canvas and the application icon share the same small folded-crane seal.
namespace ink {
using BoxRect=NSRect;
using Pt=NSPoint;
using Col=NSColor*;
static BoxRect box(double x,double y,double w,double h){return NSMakeRect(x,y,w,h);}
static Pt pt(double x,double y){return NSMakePoint(x,y);}
static double midx(BoxRect b){return NSMidX(b);}
static double midy(BoxRect b){return NSMidY(b);}
static NSColor *rgb6(unsigned x,double alpha=1){
    return [NSColor colorWithSRGBRed:((x>>16)&255)/255. green:((x>>8)&255)/255. blue:(x&255)/255. alpha:alpha];
}
constexpr unsigned night=0x090e14,deep=0x080b10,top=0x101720,sidebar=0x0d141c,border=0x2a333d;
constexpr unsigned brassInk=0xe9ba7d,dimGold=0xb89872,white=0xf2ece0,washed=0xb9c2cd,mute=0x8d9cac,dusk=0x617184,cinnabar=0xe96c49;
static void fill(BoxRect r,unsigned hex,double radius=0,double opacity=1){
    [rgb6(hex,opacity) setFill];if(radius)[[NSBezierPath bezierPathWithRoundedRect:r xRadius:radius yRadius:radius]fill];else NSRectFill(r);
}
static void bezel(BoxRect r,unsigned hex,double thickness=1,double radius=0,double opacity=1){
    auto path=[NSBezierPath bezierPathWithRoundedRect:NSInsetRect(r,thickness*.5,thickness*.5) xRadius:radius yRadius:radius];
    [rgb6(hex,opacity)setStroke];path.lineWidth=thickness;[path stroke];
}
static void circle(double x,double y,double r,unsigned color,double alpha=1){
    [rgb6(color,alpha)setFill];[[NSBezierPath bezierPathWithOvalInRect:box(x-r,y-r,2*r,2*r)]fill];
}
static void ring(double x,double y,double r,unsigned color,double t=1,double alpha=1){
    [rgb6(color,alpha)setStroke];auto b=[NSBezierPath bezierPathWithOvalInRect:box(x-r,y-r,2*r,2*r)];
    b.lineWidth=t;[b stroke];
}
static void line(double x,double y,double u,double v,unsigned hex,double w=1,double a=1){
    auto path=[NSBezierPath bezierPath];[path moveToPoint:pt(x,y)];[path lineToPoint:pt(u,v)];
    [rgb6(hex,a)setStroke];path.lineWidth=w;[path stroke];
}
static void poly(std::initializer_list<Pt> v,unsigned c,double a=1){
    auto q=[NSBezierPath bezierPath];bool first=true;
    for(auto xy:v){if(first)[q moveToPoint:xy];else [q lineToPoint:xy];first=false;}
    [q closePath];[rgb6(c,a)setFill];[q fill];
}
enum Font {Text,Strong,Title,Numeric,Emblem};
static NSFont* font(double size,Font style){
    NSFont *f=nil;
    if(style==Title||style==Emblem)f=[NSFont fontWithName:(style==Title?@"Songti SC Bold":@"STKaitiSC-Bold") size:size];
    if(style==Numeric)f=[NSFont monospacedDigitSystemFontOfSize:size weight:NSFontWeightMedium];
    if(!f)f=[NSFont systemFontOfSize:size weight:style==Strong?NSFontWeightSemibold:NSFontWeightRegular];
    return f;
}
static void text(NSString* s,BoxRect r,double size,unsigned c,Font style=Text,double align=0,double spacing=0){
    if(!s||NSWidth(r)<=0)return;
    auto f=font(size,style);
    auto para=[NSMutableParagraphStyle new];para.lineBreakMode=NSLineBreakByTruncatingTail;
    para.alignment=align==1?NSTextAlignmentRight:(align==.5?NSTextAlignmentCenter:NSTextAlignmentLeft);
    auto att=@{NSFontAttributeName:f,NSForegroundColorAttributeName:rgb6(c),NSKernAttributeName:@(spacing),NSParagraphStyleAttributeName:para};
    auto h=ceil([s sizeWithAttributes:att].height);
    BoxRect line=r;line.origin.y=floor(midy(r)-h*.5);line.size.height=h+2;
    [s drawInRect:line withAttributes:att];
}
static void image(NSImage* i,BoxRect r,double opacity=1){
    if(!i)return;
    [i drawInRect:r fromRect:NSZeroRect operation:NSCompositingOperationSourceOver fraction:opacity respectFlipped:YES hints:@{NSImageHintInterpolation:@(NSImageInterpolationHigh)}];
}
static BoxRect inside(NSSize size,BoxRect r){
    if(size.width<=0||size.height<=0)return r;
    double a=std::min(NSWidth(r)/size.width,NSHeight(r)/size.height);
    double w=round(a*size.width),h=round(a*size.height);
    return box(round(midx(r)-w*.5),round(midy(r)-h*.5),w,h);
}
static void crane(double x,double y,double w){
    auto p=[&](double a,double b){return pt(x+a*w,y+b*w);};
    poly({p(.35,.62),p(.066,.18),p(.523,.448),p(.59,.68)},0xcb9158);
    poly({p(.474,.624),p(.811,.007),p(.697,.544)},0xffdf9d);
    poly({p(.629,.688),p(.47,.651),p(.814,.003)},0xe4aa63);
    poly({p(.391,.747),p(.904,.561),p(.994,.622),p(.861,.639)},0xfee6b3);
    poly({p(.862,.578),p(1,.629),p(.921,.516)},0xc37347);
    poly({p(.281,.64),p(.914,.512),p(.591,.708)},0xf0bf82);
    poly({p(.015,.545),p(.437,.545),p(.583,.727)},0xe1a562);
    poly({p(.076,.581),p(.566,.878),p(.594,.716)},0xffde9f);
    poly({p(.094,.577),p(.487,.557),p(.606,.741)},0xfff4d4);
    poly({p(.524,.539),p(.684,.565),p(.596,.724)},0xb85b36);
    circle(x+.62*w,y+.346*w,.043*w,0xc34d30);
}
static NSBitmapImageRep* bitmap(int w,int h,void(^paint)(void)){
    auto pixels=[[NSBitmapImageRep alloc]initWithBitmapDataPlanes:nil pixelsWide:w pixelsHigh:h bitsPerSample:8 samplesPerPixel:4 hasAlpha:YES isPlanar:NO colorSpaceName:NSCalibratedRGBColorSpace bitmapFormat:0 bytesPerRow:0 bitsPerPixel:0];
    [NSGraphicsContext saveGraphicsState];
    auto base=[NSGraphicsContext graphicsContextWithBitmapImageRep:pixels];
    [NSGraphicsContext setCurrentContext:[NSGraphicsContext graphicsContextWithCGContext:base.CGContext flipped:YES]];
    auto ctx=NSGraphicsContext.currentContext.CGContext;
    CGContextTranslateCTM(ctx,0,h);CGContextScaleCTM(ctx,1,-1);CGContextClearRect(ctx,box(0,0,w,h));
    paint();
    [NSGraphicsContext restoreGraphicsState];
    return pixels;
}
static void icon(NSString* folder){
    for(int base:{16,32,128,256,512})for(int k:{1,2})@autoreleasepool{
        int w=base*k;
        auto img=bitmap(w,w,^{
            auto g=NSGraphicsContext.currentContext.CGContext;CGContextScaleCTM(g,w/1024.,w/1024.);
            BoxRect clip=box(68,68,888,888);
            auto curve=[NSBezierPath bezierPathWithRoundedRect:clip xRadius:198 yRadius:198];
            auto sd=[NSShadow new];sd.shadowColor=rgb6(0x0a1218,.55);sd.shadowOffset=NSMakeSize(0,-8);sd.shadowBlurRadius=15;
            [NSGraphicsContext saveGraphicsState];[sd set];[rgb6(0x132434)setFill];[curve fill];[NSGraphicsContext restoreGraphicsState];
            [curve addClip];
            NSGradient* shade=[[NSGradient alloc]initWithColors:@[rgb6(0x304b59),rgb6(0x0f222f),rgb6(0x071017)]];
            [shade drawInRect:clip angle:90];
            for(int i=0;i<36;i++)circle(512,543,392-i*8,0xe35636,.007);
            for(int i=0;i<36;i++)circle(514,677,233-i*6,0xf88834,.012);
            ring(512,492,342,0xf6c07a,6,.88);
            ring(512,492,326,0xf5a65c,2,.66);
            for(int i=0;i<72;i++){
                double x=cos(i*TAU/72),y=sin(i*TAU/72);
                line(512+x*340,492+y*340,512+x*(i%6?351:374),492+y*(i%6?351:374),0xffc078,(i%6?2:4),.91);
            }
            if(w>=128)for(int j=0;j<100;++j){
                float a=rnd(178+j)*TAU,r=162+214*rnd(918+j);circle(512+r*cos(a),491+r*sin(a),1+2.5*rnd(j+3747),0xfdb85d,.75);
            }
            crane(127,175,754);
            if(w>=64){
                for(int j=0;j<5;j++){
                    double y=746+16*j,span=119-j*19;
                    line(513-span,y,513+span,y,0xffce8e,4,.83-.12*j);
                }
            }
            bezel(clip,0xf9deac,5,198,.36);
        });
        NSString* name=[NSString stringWithFormat:@"icon_%dx%d%@.png",base,base,k==2?@"@2x":@""];
        [[img representationUsingType:NSBitmapImageFileTypePNG properties:@{}]writeToFile:[folder stringByAppendingPathComponent:name] atomically:YES];
    }
}
}
