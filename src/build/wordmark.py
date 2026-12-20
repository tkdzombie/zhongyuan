"""Screen calligraphy. The short opening date is a single transparent plate."""
from fibres import font, ImageDraw, Image, ImageFilter, np, D
from scipy.ndimage import gaussian_filter,map_coordinates
F=3
def date():
    base=Image.new("RGBA",(2400*F,1000*F))
    d=ImageDraw.Draw(base)
    c=(245,233,202,248)
    for i,t in enumerate("七月半"):
        dx=[-1,1,-2][i]
        d.text(((202+dx)*F,(323+115*i)*F),t,font=font("Xingkai",[108,93,107][i]*F,1),fill=c,anchor="mm")
    seal(base,202,686,51,89,F,"中元")
    base=base.resize((2400,1000),Image.Resampling.LANCZOS)
    base.save(D/"card0.png")
def seal(im,x,y,w,h,F,txt):
    d=ImageDraw.Draw(im)
    x0=round((x-w/2)*F);x1=round((x+w/2)*F);y0=round((y-h/2)*F);y1=round((y+h/2)*F)
    d.rounded_rectangle([x0,y0,x1,y1],radius=3*F,fill=(171,43,23,251),outline=(219,74,41,250),width=2*F)
    d.rounded_rectangle([x0+3*F,y0+3*F,x1-3*F,y1-3*F],radius=F,outline=(252,180,132,213),width=F)
    for i,t in enumerate(txt):
        d.text((x*F,(y+(i-(len(txt)-1)/2)*h*.405)*F),t,fill=(255,233,201,251),font=font('Libian',w*.775*F,1),anchor='mm',stroke_width=max(1,int(F*.48)))
    rng=np.random.default_rng(19)
    for k in range(549):
        x=rng.integers(x0,x1);y=rng.integers(y0,y1)
        r=int(rng.uniform(0.31,1)*F)
        d.ellipse((x-r,y-.21*r,x+r,y+r*.53),fill=(109,20,9,int(rng.integers(103,236))))
if __name__=='__main__':date()
