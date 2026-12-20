// Independent reverse transform for comparing the projection copy to its ProRes source.
// Samples 36 positions per cell. Every encoded frame is decoded. The metric is a
// screen-level registration and colour sanity check, not a full-resolution quality score.
#include <cstdio>
#include <cstdint>
#include <algorithm>
#include <string>
#include <array>
#include <cmath>
#include <fstream>
#include <vector>
#include <cstdlib>
#include <set>
using namespace std;
constexpr int CW=160,CH=67,STRIDE=CW*CH*3;
float linearXYZ[4096],displayCurve[65536];
using RGB=array<float,3>;
float unit(float a){return clamp(a,0.f,1.f);}
float sRGB(float a){return displayCurve[int(65535.f*unit(a)+.5f)];}
RGB rgb(uint16_t const*q){
    float x=linearXYZ[q[0]>>4],y=linearXYZ[q[1]>>4],z=linearXYZ[q[2]>>4];
    return {sRGB(3.24096994f*x-1.53738318f*y-.49861076f*z),
            sRGB(-.96924364f*x+1.87596750f*y+.04155506f*z),
            sRGB(.05563008f*x-.20397696f*y+1.05697151f*z)};
}
RGB source(uint16_t const*q,int pixel){
    constexpr int size=3840*1608;
    float y=(int(q[pixel])-64.f)/876.f,u=(int(q[size+pixel/2])-512.f)/896.f,v=(int(q[size*3/2+pixel/2])-512.f)/896.f;
    return {unit(y+1.5748f*v),unit(y-.18732427f*u-.46812427f*v),unit(y+1.8556f*u)};
}
static void poster(const uint16_t* q,string path){
    FILE* pic=fopen(path.c_str(),"wb");if(!pic)exit(10);
    fprintf(pic,"P6\n2048 858\n255\n");
    vector<uint8_t> row(2048*3);
    for(int y=0;y<858;y++){
        for(int x=0;x<2048;x++){
            RGB v{};
            for(int j=0;j<2;j++)for(int i=0;i<2;i++){
                auto p=rgb(q+3*((2*y+j)*4096+2*x+i));
                for(int k=0;k<3;k++)v[k]+=p[k];
            }
            for(int k=0;k<3;k++)row[3*x+k]=uint8_t(v[k]*63.75f+.5f);
        }
        if(fwrite(row.data(),1,row.size(),pic)!=row.size())exit(11);
    }
    fclose(pic);
}
static int sample(bool dcp,int n,string save,string prefix){
    for(int j=0;j<4096;j++)linearXYZ[j]=pow(j/4095.,2.6)*(52.37/48.);
    for(int j=0;j<65536;j++){
        float x=j/65535.f;displayCurve[j]=x<=.0031308f?x*12.92f:1.055f*powf(x,1.f/2.4f)-.055f;
    }
    auto count=dcp?4096*1716*3:3840*1608*2;
    vector<uint16_t> raw(count);
    array<uint8_t,STRIDE> out;
    auto dst=fopen(save.c_str(),"wb");if(!dst)return 2;
    set<int> ids={0,349,1260,1963,3242,3939,5380,6023,7392,8270,9406,9915,10415,11240,11370,11519};
    if(n<500)ids={0,46,109,n-1};
    // Source and target both map to the complete field. The 1714 active lines
    // have one guard line at the top and bottom in the Scope container.
    int dx[CW*6],dy[CH*6];
    for(int x=0;x<CW*6;x++)dx[x]=int((x+.5)*4096./(6*CW));
    for(int y=0;y<CH*6;y++)dy[y]=1+int((y+.5)*1714./(6*CH));
    for(int frame=0;frame<n;frame++){
        if(fread(raw.data(),2,count,stdin)!=count){fprintf(stderr,"truncated frame %d\n",frame);return 3;}
        auto a=raw.data();
        if(dcp&&ids.count(frame))poster(a,prefix+to_string(frame)+".ppm");
        for(int y=0;y<CH;y++)for(int x=0;x<CW;x++){
            RGB acc{};
            for(int j=6*y;j<6*y+6;j++)for(int k=6*x;k<6*x+6;k++){
                RGB p=dcp?rgb(a+3*(4096*dy[j]+dx[k])):source(a,(j*4+2)*3840+k*4+2);
                for(int c=0;c<3;c++)acc[c]+=p[c];
            }
            for(int c=0;c<3;c++)out[3*(y*CW+x)+c]=uint8_t(acc[c]*(255.f/36)+.5f);
        }
        if(fwrite(out.data(),1,out.size(),dst)!=out.size())return 4;
        if(frame%480==0||frame+1==n)fprintf(stderr,"%s  %d / %d\n",dcp?"XYZ":"RGB",frame+1,n);
    }
    fclose(dst);
    return fgetc(stdin)==EOF?0:5;
}
static int compare(int n,string ref,string actual){
    FILE *a=fopen(ref.c_str(),"rb"),*b=fopen(actual.c_str(),"rb");
    if(!a||!b)return 6;
    array<uint8_t,STRIDE> prev{},curr{},next{},candidate;
    if(fread(next.data(),1,STRIDE,a)!=STRIDE)return 7;
    for(int i=0;i<n;i++){
        prev=curr;curr=next;
        if(i+1<n&&fread(next.data(),1,STRIDE,a)!=STRIDE)return 8;
        if(fread(candidate.data(),1,STRIDE,b)!=STRIDE)return 9;
        int64_t lead=0,lag=0,diff=0;array<int64_t,3> bias{};
        for(int j=0;j<STRIDE;j++){
            int t=candidate[j];diff+=abs(t-curr[j]);lead+=abs(t-next[j]);lag+=abs(t-prev[j]);bias[j%3]+=t-curr[j];
        }
        printf("%d %.6f %.6f %.6f %.6f %.6f %.6f\n",i,diff/double(STRIDE),lag/double(STRIDE),lead/double(STRIDE),bias[0]*3./STRIDE,bias[1]*3./STRIDE,bias[2]*3./STRIDE);
    }
    return 0;
}
int main(int argc,char**argv){
    if(argc!=5)return 1;
    int n=atoi(argv[2]);if(string(argv[1])=="compare")return compare(n,argv[3],argv[4]);
    return sample(string(argv[1])=="xyz",n,argv[3],argv[4]);
}
