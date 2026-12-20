"""Hand-set prop pages for the archive and the seals on the mirror."""
from fibres import *
def letter(d,pos,s,f,color,stroke=0):
    x,y=pos
    box=d.textbbox((0,0),s,font=f)
    d.text((x-(box[0]+box[2])/2,y-(box[1]+box[3])/2),s,font=f,fill=color,stroke_width=stroke)
def chop(draw,box,s,width=4,col=(131,25,16,241)):
    x,y,w=box
    draw.rounded_rectangle([x-w,y-w,x+w,y+w],radius=w*.07,outline=col,width=width)
    draw.rounded_rectangle([x-w+2*width,y-w+2*width,x+w-2*width,y+w-2*width],radius=w*.07,outline=col,width=width//2)
    if len(s)==1:letter(draw,(x,y),s,font('Libian',w*1.54),col,stroke=int(w*.031))
    else:
        for i,c in enumerate(s):letter(draw,(x+w*(.44-(i//2)*.87),y+w*(i%2-.5)*.884),c,font('Libian',w*.911),col,stroke=int(.014*w))
def record():
    a=ricepaper()
    # Typeset at the native open-book aspect ratio, then pack in the square atlas.
    im=a.resize((2560,2048),Image.Resampling.BICUBIC)
    d=ImageDraw.Draw(im,'RGBA')
    for j in range(2):
        l=74+j*1280;r=l+1136
        for q in [0,13]:
            d.rectangle([l+q,82+q,r-q,1945-q],outline=(67,41,21,219),width=5 if q==0 else 2)
        for i in range(1,9):
            x=l+13+1110*i/9
            d.line([x,96,x,1932],fill=(116,45,31,172),width=3)
        d.line([l+13,268,r-13,268],fill=(104,35,24,172),width=4)
    rows=['中元','七月十有五日','秋穀初登江風送雨','家家設席燈火可親','一炊新米留故人','一燈渡水記歸程','仍循舊路過江東','紙鶴銜書從水入','望鄉','有燈一盞沿江去','有鶴一羽渡長夜','曾於燈下學摺紙','記取朱砂落一點','及至米香起故家','空留碗筷待來人','一粒歸土萬家秋','燈照歸途','']
    dark=(43,29,18,239);red=(157,33,17,232)
    for i,s in enumerate(rows):
        x=2560-149-(i%9)*1110/9-(i//9)*1280
        header='歲時家書秋嘗故里歸舟山河明月望鄉清寧'
        letter(d,(x,181),header[i],font('Kaiti',84),red)
        key=i in [0,8,16]
        for j,c in enumerate(s):
            letter(d,(x+rng.uniform(-6,6),408+144*j+(214 if i in [3,10,12,13] else 0)),c,font('Xingkai',119,1 if key else 0),red if key else dark)
    chop(d,(2121,1687,153),'燈照歸人',12)
    chop(d,(306,1614,168),'歸',12)
    chop(d,(1327,401,119),'秋',9)
    write(im.resize((2048,2048),Image.Resampling.LANCZOS),'record')
def panel():
    a=Image.new('RGB',(2048,2048),(18,15,14))
    d=ImageDraw.Draw(a,'RGBA')
    lines=['迴避','肅靜','酆都','中元','望鄉','秋嘗','鎮江','歸']
    for j,s in enumerate(lines):
        x=128+j*256
        col=(238,194,102,255)
        if j in [0,1,2,6]:
            d.rounded_rectangle([x-126,1,x+125,2046],radius=22,fill=(114,18,12,250))
        for margin in [16,26,38]:
            d.rectangle([x-128+margin,64+margin,x+128-margin,1984-margin],outline=(222,127,49,237),width=4)
        for y in [273,1775]:
            d.polygon([(x-62,y),(x,y+104),(x+62,y),(x,y-104)],outline=col,width=4)
            d.ellipse([x-27,y-43,x+27,y+43],outline=col,width=7)
        for i,c in enumerate(s):
            tile=Image.new('RGBA',(576,576))
            letter(ImageDraw.Draw(tile),(288,288),c,font('Xingkai',468,1),col)
            a.paste(t:=tile.resize((231,521),Image.Resampling.LANCZOS),(x-115,764+(i-(len(s)-1)//2)*512-(256 if len(s)==2 else 0)),t)
    write(a,'standard')
def seal():
    a=Image.new('RGB',(2048,2048),(20,17,13))
    d=ImageDraw.Draw(a,'RGBA')
    chop(d,(1024,1024,982),'歸',52,(244,177,82,255))
    write(a,'seal')
if __name__=='__main__':
    panel()
    seal()
    record()
