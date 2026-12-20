"""Listen to the edit in context. These per-reel references are not limiting or delivery masters."""
from atelier import *
import pyloudnorm as pyln
REELS=['00_a4','01_b5','02_c3','03_d1','04_e3','05_f4','06_g3','07_h3','08_i5','09_j4','10_k3','11_l3']
def mix(cues,levels=(0.,.0),head=0.,tail=0.,layers=('score','sound')):
    duration=40*len(cues)
    x=np.zeros((count(duration+tail+head),2),'f')
    for n,cue in enumerate(cues):
        for layer,lev in zip(layers,levels):
            for stem in ('direct','space'):
                name=CACHE/f'{layer}_{cue}.{stem}.wav'
                if not name.exists():continue
                a,sr=sf.read(name,dtype='float32')
                assert sr==SR
                paste(x,a*db(lev),count(n*40-HANDLE+head))
    return x
def listen(cues,levels=(0.,.0),video=False,title=None,target=-18.):
    x=mix(cues,levels,tail=0.)
    fade(x,.02,.15)
    meter=pyln.Meter(SR)
    loud=meter.integrated_loudness(x)
    pk=logamp(abs(x).max())
    print(cues,'LUFS',loud,'peak',pk)
    gain=min(-.2-pk+4.,target-loud)
    x*=db(gain)
    x=np.sign(x)*(.75+.158*np.tanh((abs(x)-.75)/.158))*(abs(x)>.75)+x*(abs(x)<=.75)
    wav=str(CACHE/f'mix_{cues}.wav')
    sf.write(wav,x,SR,'PCM_24')
    if video:
        assert len(cues)==1
        import subprocess
        idx=ord(cues)-65
        name=Path('test')/(REELS[idx]+'.mp4')
        if not name.exists():name=Path('test')/(REELS[idx][3:].upper()+'.mp4')
        dst=title or str(Path('test')/('mix_'+cues+'.mp4'))
        subprocess.run(['bin/ffmpeg','-hide_banner','-loglevel','error','-y','-i',str(name),'-i',wav,'-map','0:v','-map','1:a','-c:v','copy','-c:a','aac','-b:a','320k','-movflags','+faststart',dst],check=True)
if __name__=='__main__':
    listen(sys.argv[1],video='--video' in sys.argv)
