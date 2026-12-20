// Included inside YDViewer. A change to the key direction also reorients the shadow map.
-(void)relight:(int)key point:(Pt)point{
    for(auto z:zones)if(z.id==key){
        float t=sat((point.x-NSMinX(z.r))/NSWidth(z.r)),s=2.f*t-1.f;
        if(fabs(s)<.038)s=0;
        auto& a=frame.light;
        switch(key){
            case KeyYaw:a.azimuth=round(180*s);break;
            case KeyPitch:a.elevation=round(68*s);break;
            case KeyPower:a.keyStops=.1f*round(40*s);break;
            case LampPower:a.lampStops=.1f*round(40*s);break;
            case Mist:a.mist=1+.01f*round(100*s);break;
        }
        [self refresh];return;
    }
}
-(void)instruments:(BoxRect)r{
    double x=NSMaxX(r)-294;
    double y=NSMinY(r)+14;
    BoxRect area=box(x,y,279,277);
    fill(area,0x0a1018,9,.97);bezel(area,0x4a4945,1,9);
    [self hit:area key:Block];
    text(@"现场布光",box(x+18,y+3,130,42),16,white,Title,0,1);
    [self chip:@"还原" in:box(x+173,y+9,49,29) key:RelightReset active:false];
    [self chip:@"×" in:box(x+228,y+9,36,29) key:Palette active:false];
    fill(box(x+17,y+44,245,1),border);
    NSArray* labels=@[@"方位角",@"仰角",@"主光",@"点光源",@"体积雾"];
    auto a=frame.light;
    float vals[]={a.azimuth/180,a.elevation/68,a.keyStops/4,a.lampStops/4,a.mist-1};
    NSArray* valueText=@[[NSString stringWithFormat:@"%+.0f°",a.azimuth],[NSString stringWithFormat:@"%+.0f°",a.elevation],
        [NSString stringWithFormat:@"%+.1f EV",a.keyStops],[NSString stringWithFormat:@"%+.1f EV",a.lampStops],
        [NSString stringWithFormat:@"%.0f%%",a.mist*100]];
    for(int j=0;j<5;j++){
        int key=KeyYaw+j;double yy=y+65+j*33;
        bool bright=hover==key||drag==key;
        double mark=x+73+63*(1+vals[j]);
        text(labels[j],box(x+18,yy-14,52,28),12,bright?white:washed);
        text(valueText[j],box(x+202,yy-14,60,28),11.7,bright?brassInk:washed,Numeric,1);
        fill(box(x+73,yy-1,126,2),0x4b5867);
        line(x+136,yy-4,x+136,yy+4,0xb8b5a7,1);
        line(x+136,yy,mark,yy,brassInk,2);
        circle(mark,yy,bright?5:4,brassInk);
        [self hit:box(x+73,yy-14,126,28) key:key];
    }
    fill(box(x+17,y+218,245,1),border);
    text(@"发光粒子与尘埃",box(x+18,y+221,152,47),12,washed);
    [self chip:a.embers?@"开":@"关" in:box(x+219,y+231,43,28) key:Embers active:a.embers];
}
-(void)partition:(Pt)p{
    frame.split=std::clamp(float((p.x-NSMinX(gate))/max(1.,NSWidth(gate))),.018f,.982f);
    self.needsDisplay=YES;
}
-(void)curtain{
    double x=round(NSMinX(gate)+NSWidth(gate)*frame.split),y=midy(gate);
    [NSGraphicsContext saveGraphicsState];NSRectClip(gate);
    NSRectClip(box(x,NSMinY(gate),NSMaxX(gate)-x,NSHeight(gate)));
    image(other,gate);
    [NSGraphicsContext restoreGraphicsState];
    line(x,NSMinY(gate),x,NSMaxY(gate),0x100c07,3,.44);
    line(x,NSMinY(gate),x,NSMaxY(gate),0xffd597,1.2);
    double rr=hover==Curtain||drag==Curtain?15.:12.;
    circle(x,y,rr,0x100f0d,.89);ring(x,y,rr,0xffd597,1.2);
    for(int i:{-1,1}){
        line(x+i*2.4,y-3.9,x+i*6.6,y,brassInk,1.6);
        line(x+i*2.4,y+3.9,x+i*6.6,y,brassInk,1.6);
    }
    [self hit:box(x-12,NSMinY(gate),24,NSHeight(gate)) key:Curtain];
}
