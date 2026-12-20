"""Small date seal cut in relief using the same units as the title type."""
import foundry as f
from fibres import font
if __name__=='__main__':
    f.font=lambda family,em,face:font('Libian',em,1)
    for i,c in enumerate('七月半'):
        f.cast(c,'sill'+str(i),353,.043,2,.771,311+i)
