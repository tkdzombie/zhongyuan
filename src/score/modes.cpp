// Variable-frequency banks. Each row is one physical or vocal partial.
// Input pitch = unwrapped cycles at 48 kHz. The decay factor is per sample.
#include <cmath>
#include <cstdint>
#include <algorithm>
namespace {
constexpr int bits=15;
constexpr int nn=1<<bits;
struct Wavetable {
    float x[nn+1];
    Wavetable() {
        for(int j=0;j<=nn;++j)x[j]=float(std::sin(j*(6.283185307179586/nn)));
    }
};
const Wavetable wave;
}
extern "C" void modes(int n,int k,const double* __restrict__ cycles,const float* __restrict__ env,
                     const double* __restrict__ spec,float* __restrict__ dest) {
    for(int j=0;j<k;++j){
        auto row=spec+j*6;
        const double f=row[0]*nn,o=(row[1]+3.)*nn;
        const float a=row[2],b=row[3]-row[2],q=row[4],s=row[5];
        float amp=s;
        for(int i=0;i<n;++i) {
            double y=cycles[i]*f+o;
            uint64_t whole=uint64_t(y);
            unsigned ix=unsigned(whole)&(nn-1);
            float x=wave.x[ix]+(wave.x[ix+1]-wave.x[ix])*float(y-whole);
            dest[i]+=x*(a+env[i]*b)*amp;
            amp*=q;
            if(amp<.000005f)break;
        }
    }
}
