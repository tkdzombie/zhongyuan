#include "metal.h"
#include "shots.h"
#include <deque>
int main(int argc,const char**argv){
    @autoreleasepool{
        map<string,string> opt;
        for(int j=1;j<argc;){string k=argv[j++];if(j>=argc){fprintf(stderr,"Missing value for %s\n",k.c_str());return 2;}opt[k]=argv[j++];}
        auto arg=[&](string k,int v){return opt.count(k)?atoi(opt[k].c_str()):v;};
        int width=arg("-w",1200),height=arg("-h",int(round(width/2.39/2))*2),samples=arg("-n",3),start=arg("-f",0),count=arg("-count",1);
        int tex=arg("-tex",width>2000?2048:768),shadow=arg("-sm",width>2000?4096:1536),mode=arg("-mode",0);
        int step=arg("-step",1),raw=arg("-raw",0),vol=arg("-vol",width>2000?32:16),fps=arg("-fps",24);
        string prefix=opt.count("-o")?opt["-o"]:"test/zy_";
        if(opt.count("-t"))start=std::lround(std::atof(opt["-t"].c_str())*fps);
        vector<int> frames;
        if(opt.count("-list")){
            std::stringstream ss(opt["-list"]);string x;while(std::getline(ss,x,','))frames.push_back(atoi(x.c_str()));
        }else for(int j=0;j<count;j++)frames.push_back(start+j*step);
        if(opt.count("-input")){frames.clear();std::ifstream f(opt["-input"]);int n;while(f>>n)frames.push_back(n);}
        primitives();
        Raster r;r.setup(width,height,tex,shadow,raw==16,vol);
        double begin=now(),steady=0;int j=0;
        for(int index:frames)@autoreleasepool{
            double t0=now();
            double t=double(index)/fps;Show info;stage(info,float(t));int use=samples;
            float shutter=info.shutter;
            if(opt.count("-shutter"))shutter=atof(opt["-shutter"].c_str());
            std::deque<Cmd> flight;double gpu=0;
            auto flush=[&](){Cmd cmd=flight.front();wait(cmd);gpu+=cmd.GPUEndTime-cmd.GPUStartTime;flight.pop_front();};
            for(int k=0;k<use;k++)@autoreleasepool{
                Show s;double sec=t+(k+.5)*shutter/(fps*use);
                if(use>1||shutter>0)stage(s,float(sec));else s=std::move(info);
                if(opt.count("-ev"))s.w.key.w*=exp2f(atof(opt["-ev"].c_str()));
                if(opt.count("-focus"))s.focus=atof(opt["-focus"].c_str());
                if(opt.count("-iris"))s.lensRadius=atof(opt["-iris"].c_str());
                if(opt.count("-dof"))s.w.lens.y=atof(opt["-dof"].c_str());
                if(opt.count("-fog"))s.w.fog.x*=atof(opt["-fog"].c_str());
                flight.push_back(r.submit(s,k,use,mode));
                if(flight.size()>=3)flush();
            }
            while(flight.size())flush();
            auto pixels=r.fetch();
            if(raw){if(fwrite(pixels.data(),1,pixels.size(),stdout)!=pixels.size())return 4;}
            else pngWrite(prefix+str(index,5)+".png",pixels.data(),width,height);
            double end=now(),elapsed=end-t0;
            if(j==0)steady=end;
            if(j<4 || index%24==0 || frames.size()<60 || j+1==frames.size()){
                fprintf(stderr,"[%4d/%zu] f%05d A%02d S%03d %.2fs | %.3f wall %.3f GPU avg %.3f s/f / %.2f Mtri %.1fk obj | %.1f MB\n",j+1,frames.size(),index,info.act,info.shot,t,elapsed,gpu,j>0?(end-steady)/j:elapsed,r.triangles/1.e6,r.instances/1000.,r.dev.currentAllocatedSize/1.e6);
            }
            j++;
        }
        fprintf(stderr,"complete %d frames in %.2f sec\n",j,now()-begin);
    }
    return 0;
}
