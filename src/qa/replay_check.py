"""Exercise the archived source of every reel on another GPU and compare with its review cut."""
from registry import *
import cv2, numpy as np, subprocess as sp
POINTS=[349,1269,1963,3242,3939,5382,6023,7392,8270,9406,9915,11391]
def check(n):
    i=n//960
    reel=PLAN['reels'][i]
    name=shot_for(str(n))[0]['shot']
    p=R/'test/replay'/f'verify_{reel}_{n:05d}.png'
    sp.run([sys.executable,'src/replay.py',str(n),'--quality','draft','--output',p,'--replace'],check=True)
    src=R/'test'/(reel+'.mp4')
    buf=sp.check_output([R/'bin/ffmpeg','-v','error','-xerror','-threads','2','-ss','%.10f'%((n%960)/24),'-i',src,'-frames:v','1','-vf',
        'scale=960:402:in_color_matrix=bt709:in_range=tv:out_range=full:flags=area+accurate_rnd,format=bgr24','-f','rawvideo','-'])
    ref=np.frombuffer(buf,'u1').reshape(402,960,3)
    img=cv2.imread(str(p),cv2.IMREAD_UNCHANGED)
    assert img.dtype==np.uint16
    img=cv2.convertScaleAbs(img,alpha=1/257)
    # Reject misregistration at scene scale. The 4-sample draft is expected to have
    # different bokeh, fine shadows and fog to a fully integrated ProRes plate.
    reduce=lambda a:cv2.resize(a,(160,67),interpolation=cv2.INTER_AREA).astype('f')
    a,b=reduce(img),reduce(ref)
    diff=float(abs(a-b).mean());corr=float(np.corrcoef(a.ravel(),b.ravel())[0,1])
    cv2.imwrite(str(p.with_suffix('.jpg')),np.vstack([ref,img]),[cv2.IMWRITE_JPEG_QUALITY,94])
    report=dict(reel=reel,frame=n,shot=name,mae=round(diff,4),correlation=round(corr,5))
    (R/'log/export'/(reel+'.replay.json')).write_text(json.dumps(report))
    print('REPLAY',report,flush=True)
    if diff>=12 or corr<.92:
        print('REVIEW',reel,flush=True)
    return report
if __name__=='__main__':
    args=sys.argv[1:]
    which=POINTS if not args else [POINTS[int(v)] for v in args]
    rows=[check(n) for n in which]
    print('Ready',len(rows),flush=True)
