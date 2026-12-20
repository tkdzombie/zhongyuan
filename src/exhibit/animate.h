-(void)exportClip:(id)sender{
    if(printing||closed||help)return;
    [self pause];
    auto panel=[NSSavePanel savePanel];
    panel.allowedContentTypes=@[UTTypeQuickTimeMovie];
    panel.canCreateDirectories=YES;
    NSString* kind=frame.compare?@"对照":names()[frame.mode?frame.mode-2:0];
    panel.nameFieldStringValue=[NSString stringWithFormat:@"一灯归-%@-%@-%@.mov",tag(selected),label(selected),kind];
    panel.prompt=@"开始拍摄";panel.title=@"导出当前镜头";
    int n=last(selected)-first(selected)+1;
    panel.message=[NSString stringWithFormat:@"%@   %@    ·    %d 帧    ·    %@\n按新的机位偏移、布光和显示方式重拍整个镜头。",tag(selected),label(selected),n,rushes::sound(frame.group)?@"含原片立体声":@"无声"];
    auto accessory=[[NSView alloc]initWithFrame:box(0,0,384,68)];
    auto list=[[NSPopUpButton alloc]initWithFrame:box(12,34,360,27)pullsDown:NO];
    [list addItemsWithTitles:@[@"高清  ·  H.264  ·  12 次采样",@"4K  ·  ProRes 422 HQ  ·  48 次采样"]];
    [accessory addSubview:list];
    auto note=[NSTextField labelWithString:@"4K 所需时间较长，最长的镜头建议预留 4 GB 存储。"];
    note.frame=box(16,5,356,21);note.textColor=NSColor.secondaryLabelColor;note.font=font(12,Text);
    [accessory addSubview:note];
    panel.accessoryView=accessory;
    [panel beginSheetModalForWindow:self.window completionHandler:^(NSModalResponse response){
        if(response==NSModalResponseOK)[self photograph:panel.URL master:list.indexOfSelectedItem==1];
    }];
}
-(void)photograph:(NSURL*)dest master:(bool)master{
    if(printing||closed)return;
    [self pause];
    progress=0;printing=1;Frame job=frame;
    recording=true;highQuality=master;
    int key=++generation;
    int start=first(selected),length=last(selected)-start+1;
    self.needsDisplay=YES;
    began=now();
    dispatch_async(work,^{
        @autoreleasepool{
            int lastSent=-1;
            auto report=[&](int step,int steps){
                if(self->generation.load()!=key)return false;
                int code=int(1000LL*step/steps);
                if(code>lastSent){
                    lastSent=code;
                    dispatch_async(dispatch_get_main_queue(),^{
                        if(self->printing&&key==self->generation.load()){
                            self->progress=step/float(steps);self.needsDisplay=YES;
                        }
                    });
                }
                return true;
            };
            bool ok=rushes::shoot(self->engine,job,start,length,master,dest,report);
            dispatch_async(dispatch_get_main_queue(),^{
                self->printing=0;self->recording=false;
                if(self->closed)return;
                bool cancelled=self->generation.load()!=key;
                [self toast:ok?@"整镜已保存":(cancelled?@"已取消拍摄":@"保存失败，请检查文件夹和可用空间")];
                [self refresh];
            });
        }
    });
}
