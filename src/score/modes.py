"""Local additive synthesis backend. The fallback path has the same inputs on non-Clang hosts."""
from atelier import *
import ctypes as C,subprocess
@lru_cache(1)
def kernel():
    src=Path(__file__).resolve().parent/'modes.cpp'
    dst=CACHE/'partial.dylib'
    if not dst.exists() or dst.stat().st_mtime<src.stat().st_mtime:
        tmp=dst.with_stem('partial_'+str(os.getpid()))
        subprocess.run(['clang++','-std=c++17','-O3','-ffast-math','-fPIC','-shared',str(src),'-o',str(tmp)],check=True)
        tmp.replace(dst)
    lib=C.CDLL(str(dst.resolve()))
    fn=lib.modes
    fn.restype=None
    fn.argtypes=[C.c_int,C.c_int]+[C.c_void_p]*4
    return fn
def bank(cycles,spectrum,env=None):
    cycles=np.ascontiguousarray(cycles,dtype='d')
    spectrum=np.ascontiguousarray(spectrum,dtype='d').reshape(-1,6)
    env=np.zeros(len(cycles),dtype='f') if env is None else np.ascontiguousarray(env,dtype='f')
    target=np.zeros(len(cycles),dtype='f')
    assert len(cycles)==len(env)
    kernel()(len(target),len(spectrum),cycles.ctypes.data,env.ctypes.data,spectrum.ctypes.data,target.ctypes.data)
    return target
