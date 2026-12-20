"""Small ivory characters on the vertical print."""
from pathlib import Path
import sys
sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'build'))
import foundry as f
from fibres import font
if __name__=='__main__':
    f.font=lambda family,em,face:font('Songti',em,1)
    for j,c in enumerate('七月半回家吃飯'):
        f.cast(c,'inscription'+str(j),368,.031,1,.183,209+j)
