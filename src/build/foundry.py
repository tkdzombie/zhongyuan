"""Cast individual calligraphic glyphs in relief, measured in em units."""
from fibres import font, Image, ImageDraw, np, Path
from scipy.ndimage import gaussian_filter, distance_transform_edt, map_coordinates
from skimage.measure import marching_cubes
from fast_simplification import simplify
import trimesh as tm
import struct,sys

dest=Path("assets/geo")
def cast(letter, filename, em=541,depth=.041, stroke=1.5, rough=.51, seed=631):
    rng=np.random.default_rng(seed)
    w=round(em*1.2)
    a=Image.new("L",(w,w))
    d=ImageDraw.Draw(a)
    d.text((w//2,w//2),letter,anchor='mm',font=font('Xingkai',em,1),fill=255,stroke_width=round(stroke))
    mask=np.array(a).astype('f')/255
    mask=gaussian_filter(mask,.71)
    field=distance_transform_edt(mask>.5)-distance_transform_edt(mask<=.5)+.51*(mask-.5)
    field=gaussian_filter(field,1.21).astype('f')
    def detail(width):
        k=round(w/width)
        y,x=np.mgrid[0:k-1:1j*w,0:k-1:1j*w]
        return map_coordinates(rng.normal(size=(k,k)).astype('f'),[y,x],mode='mirror')
    field+=rough*(.27*detail(2.3)+.434*detail(7)+1.37*detail(24))
    z=depth*em
    h=z+(.14*detail(3)+.43*detail(13)+.319*detail(43)+.34*field.clip(0,36)**.79)*rough
    # Bevelled front. Letter backs sit below the substrate.
    level=np.arange(-4,z+14,1.37,dtype='f')[:,None,None]
    side=field[None]
    top=h[None]-level
    k=3.7
    smooth=np.maximum(k-np.abs(side-top),0)**2/(4*k)
    sdf=np.minimum(level,np.minimum(side,top)-smooth)
    v,f,*_=marching_cubes(sdf,0,spacing=(1.37,1,1),allow_degenerate=False)
    p=np.column_stack([(v[:,2]-.5*w),(.5*w-v[:,1]),v[:,0]-4])/em
    p,f=simplify(p,f,target_count=min(round(.81*len(f)),round(111*em)),agg=5)
    mesh=tm.Trimesh(p,f,process=False)
    if mesh.volume<0:mesh.invert()
    n=mesh.vertex_normals
    f=mesh.faces
    uv=p[:,:2]*[1,-1]+.5
    with (dest/(filename+'.bin')).open('wb') as stream:
        stream.write(struct.pack('II',len(p),len(f)*3))
        stream.write(np.column_stack([p,uv[:,0],n,uv[:,1]]).astype('f4').tobytes())
        stream.write(f.astype('u4').tobytes())
    print(letter,mesh,mesh.bounds.round(3).ravel(),flush=True)
if __name__=='__main__':
    cast('歸','homing',493,.034,1,.611)
    if len(sys.argv)==1:
        for i,c in enumerate('中元一燈歸'):
            cast(c,'film'+str(i),791,.053,.61,1.117,721+i)
