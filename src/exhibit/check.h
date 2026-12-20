#pragma once
// Headless self-test: exercise the actual AppKit view without ordering a window on screen.
static void snapDesk(YDViewer* v,NSString* folder,NSString* name){
    BoxRect b=v.bounds;
    auto raw=bitmap(int(NSWidth(b)),int(NSHeight(b)),^{[v drawRect:b];});
    NSString* path=[folder stringByAppendingPathComponent:[name stringByAppendingString:@".png"]];
    ensure([[raw representationUsingType:NSBitmapImageFileTypePNG properties:@{}] writeToFile:path atomically:YES],"could not save review image");
}
static void pumpWhile(bool(^pending)()){
    double end=now()+90;
    while(pending()&&now()<end)@autoreleasepool{
        [NSRunLoop.mainRunLoop runMode:NSDefaultRunLoopMode beforeDate:[NSDate dateWithTimeIntervalSinceNow:.013]];
    }
    ensure(!pending(),"UI test timed out");
}
static int inspectDesk(NSString* folder){
    auto v=[[YDViewer alloc]initWithFrame:box(0,0,1380,822)];
    auto ready=^{
        pumpWhile(^{return !v->shown||v->shown->chosen.f!=v->frame.f||v->shown->chosen.mode!=v->frame.mode||v->shown->samples<3||v->busy;});
        report(tag(v->selected),v->shown);
    };
    [v refresh];ready();snapDesk(v,folder,@"desk");
    [v performAction:Mode+1];ready();snapDesk(v,folder,@"wire");
    [v performAction:Compare];ready();
    ensure(v->shown->layer!=nullptr,"comparison missing");
    [v partition:pt(NSMinX(v->gate)+.54*NSWidth(v->gate),0)];
    snapDesk(v,folder,@"compare");
    ensure(fabs(v->frame.split-.54f)<.001f,"wipe position");
    [v performAction:Palette];snapDesk(v,folder,@"palette");
    for(auto z:v->zones){
        if(z.id>=KeyYaw&&z.id<=Mist){
            double where[]={.74,.68,.619,.31,.12};
            [v relight:z.id point:pt(NSMinX(z.r)+where[z.id-KeyYaw]*NSWidth(z.r),0)];
        }
    }
    [v performAction:Embers];ready();
    ensure(v->shown->chosen.light.azimuth>70&&v->shown->chosen.light.mist<.4&&!v->shown->chosen.light.embers,"relighting");
    snapDesk(v,folder,@"relit");
    [v performAction:RelightReset];[v performAction:Palette];
    [v performAction:Compare];
    [v performAction:Rail+12];[v performAction:Mode];ready();snapDesk(v,folder,@"special");
    [v performAction:Rail+13];ready();snapDesk(v,folder,@"vertical");
    [v setFrameSize:NSMakeSize(970,630)];[v performAction:Rail+9];ready();snapDesk(v,folder,@"compact");
    [v performAction:Help];snapDesk(v,folder,@"howto");[v performAction:Help];
    [v setFrameSize:NSMakeSize(1590,910)];
    [v performAction:Rail+2];[v performAction:Mode+2];ready();snapDesk(v,folder,@"clay");
    [v performAction:Wide];snapDesk(v,folder,@"alone");[v performAction:Wide];
    [v performAction:Rail+7];[v performAction:Mode+3];ready();
    [v performAction:Mode+4];ready();snapDesk(v,folder,@"depth");
    [v performAction:Mode];[v performAction:Rail+12];ready();
    for(int i=0;i<shots.count;++i)@autoreleasepool{
        if(!rushes::sound(groupFor(i)))continue;
        int n=last(i)-first(i)+1;
        auto data=rushes::segment(groupFor(i),first(i),n);
        auto player=[[AVAudioPlayer alloc]initWithData:data error:nil];
        ensure(player&&fabs(player.duration-n/24.)<.0002&&player.numberOfChannels==2,"preview audio range");
    }
    v->muted=true;
    int f=v->frame.f;[v performAction:Run];
    pumpWhile(^{return v->frame.f<f+12;});
    [v performAction:Run];ready();
    ensure(v->frame.f>f&&!v->playing,"transport");
    NSLog(@"Playback moved %d frames",v->frame.f-f);
    [v performAction:Rail+10];
    for(int i=0;i<17;i++){[v step:1];[v performAction:Mode+i%5];}
    [v performAction:Mode];ready();
    auto pose=v->frame.pose;bool picked=v->shown->aim(.522,.524,pose);
    ensure(picked,"depth hit failed");pose.turn(.039,-.011);
    v->frame.pose=pose;
    [v performAction:Bright];[v performAction:Deep];[v refresh];
    pumpWhile(^{return !v->shown->chosen.allSharp||v->shown->samples<3;});
    snapDesk(v,folder,@"alternate");
    NSURL* target=[NSURL fileURLWithPath:[folder stringByAppendingPathComponent:@"print.png"]];
    [v publish:target];
    pumpWhile(^{return v->printing!=0;});
    ensure([[NSFileManager defaultManager]fileExistsAtPath:target.path],"PNG missing");
    [v performAction:Reset];[v performAction:Rail+11];ready();
    ensure(!v->frame.pose.free()&&v->frame.ev==0,"reset");
    [v performAction:Rail+2];[v performAction:Compare];ready();
    NSURL* split=[NSURL fileURLWithPath:[folder stringByAppendingPathComponent:@"split.png"]];
    [v publish:split];
    pumpWhile(^{return v->printing!=0;});
    ensure([[NSFileManager defaultManager]fileExistsAtPath:split.path],"comparison print missing");
    NSString* cancel=[folder stringByAppendingPathComponent:@"cancelled.png"];
    [v publish:[NSURL fileURLWithPath:cancel]];[v performAction:Cancel];
    pumpWhile(^{return v->printing!=0;});
    ensure(![[NSFileManager defaultManager]fileExistsAtPath:cancel],"cancelled export saved");
    [v windowWillClose:[NSNotification notificationWithName:NSWindowWillCloseNotification object:v]];
    fprintf(stderr,"AppKit + Metal check passed\n");
    return 0;
}
