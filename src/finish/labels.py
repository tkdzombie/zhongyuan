"""Provide distinct, player-visible names for the two Chinese soundtracks in MOV and MP4.
Only replace a reserved track user-data entry in the encoder's temporary output.
Every sample offset, duration, chapter, and the size of the file stays unchanged.
"""
import struct
def reserve(n):
    return ('Yideng-Sound-%d-channels-'%n).ljust(144,'_')

def atom(kind,data):
    return struct.pack('>I4s',len(data)+8,kind)+data

def assign(p,ns):
    with p.open('r+b') as fp:
        data=fp.read(8<<20)
        positions=[]
        for n in ns:
            key=atom(b'name',reserve(n).encode())
            k=data.index(key)
            assert data.count(key)==1 and data[k-4:k]==b'udta'
            assert struct.unpack('>I',data[k-8:k-4])[0]==len(key)+8
            name='立体声' if n==2 else '5.1 环绕声'
            text=name.encode('utf-8')
            english=(b'Stereo' if n==2 else b'5.1 Surround')
            if p.suffix=='.mp4':
                # 3GPP Track TitleBox. UTF-8 string including the null terminator.
                extra=atom(b'titl',struct.pack('>IH',0,0x15c7)+text+b'\0')
            else:
                # QuickTime uses script-specific encoding. MacRoman handles these two titles.
                extra=atom(b'\xa9nam',struct.pack('>HH',len(english),0)+english)
            payload=extra+atom(b'name',text)
            payload+=atom(b'free',bytes(len(key)-len(payload)-8))
            assert len(payload)==len(key)
            positions.append((k,payload))
        for k,value in positions:
            fp.seek(k)
            assert fp.write(value)==len(value)
