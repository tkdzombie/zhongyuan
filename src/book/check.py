"""Confirm page geometry, embedded Chinese text, links, and independent PDF playback."""
from pathlib import Path
import sys,hashlib,json
import pypdf,pypdfium2 as pdfium,pdfplumber
from source import R,TMP
import numpy as np
files=[Path(x)for x in sys.argv[1:]] or list((R/'output/pdf').glob('*.pdf'))
def check(p):
    digest=hashlib.sha256(p.read_bytes()).hexdigest()
    reader=pypdf.PdfReader(str(p),strict=True)
    film='电影画册' in str(p)
    n=20 if film else 1
    assert len(reader.pages)==n
    assert len(reader.outline)==n
    doc=pdfium.PdfDocument(str(p))
    assert len(doc)==n
    urlset=set();content=[];embedded=set()
    for i,page in enumerate(reader.pages):
        raw=page.extract_text()
        content.append(raw)
        if film and i in [14,19]:continue
        assert len(raw)>5 and '\ufffd' not in raw,(i,raw)
        for obj in page.get('/Annots',[]):
            link=obj.get_object()
            if '/A' in link:
                url=link['/A']['/URI']
                assert url.startswith('https://')
                urlset.add(url)
        for key,f in page['/Resources']['/Font'].items():
            desc=f.get_object().get('/FontDescriptor')
            if desc:
                assert '/FontFile2' in desc.get_object()
                embedded.add(f.get_object()['/BaseFont'].split('+')[-1])
        art=doc[i].render(scale=1).to_numpy()
        assert np.std(art)>15
    assert len(embedded)>=3
    if film:
        assert len(urlset)==4
        assert '妳' in content[1] and '一粒米' in content[8] and '三角线框' in content[15]
        assert '雷鼓' in content[16] and '中元' in content[18]
    else:
        assert '5.1' in content[0] and 'Scope' in content[0] and '24' in content[0]
    with pdfplumber.open(str(p)) as book:
        for i,page in enumerate(book.pages):
            for ch in page.chars:
                assert ch['x0']>-1 and ch['x1']<page.width+1 and ch['top']>-1 and ch['bottom']<page.height+1,(i,ch)
    print(p.name,n,'pages',len(embedded),'fonts embedded',len(urlset),'links',digest)
for f in files:check(f)
