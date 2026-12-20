"""Download physically-based surface scans used for the CG sets, CC0 at polyhaven.com."""
import concurrent.futures as cf
import pathlib, json, subprocess, time
from PIL import Image
root=pathlib.Path('assets/material')
mats=['dark_rock_02','rock_face_03','slate_floor_02','japanese_stone_wall','fine_grained_wood','dark_wood','wood_peeling_paint_weathered','grey_roof_tiles','concrete_layers_02','brushed_concrete_03','quatrefoil_jacquard_fabric','rusty_metal_05','marble_rock_01','mossy_rock','marble_cliff_02','castle_brick_07','old_wood_floor','slate_floor','green_metal_rust','raw_wooden_floor_01','cliff_side','marble_01']
def pull(item):
    name,kind=item
    dest=root/f'{name}_{kind}.jpg'
    if dest.exists() and dest.stat().st_size>2000:
        try: Image.open(dest).verify();return
        except Exception: pass
    res='1k' if kind=='arm' else '2k'
    path=f'https://dl.polyhaven.org/file/ph-assets/Textures/jpg/{res}/{name}/{name}_{kind}_{res}.jpg'
    if name=="fine_grained_wood" and kind=="diff": path=path.replace("_diff_","_col_")
    if name=="fine_grained_wood" and kind=="disp": return
    tmp=dest.with_suffix('.part')
    ret=subprocess.run(['curl','--max-time','350','--connect-timeout','20','-fSsL','--retry','2','-A','Zhongyuan/1.0 IndependentCG','-o',str(tmp),path])
    if ret.returncode==0:
        Image.open(tmp).verify()
        tmp.rename(dest)
        print('got',dest,dest.stat().st_size,flush=True)
    else: print('FAILED',path,flush=True)
if __name__=='__main__':
 with cf.ThreadPoolExecutor(max_workers=6) as pool:
    list(pool.map(pull,[(n,k) for k in ('diff','nor_gl','arm','disp') for n in mats]))
