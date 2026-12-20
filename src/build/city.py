from fibres import *
def signs():
    a=Image.new('RGB',(2048,2048),(8,8,9))
    d=ImageDraw.Draw(a)
    for j,(cn,en,col) in enumerate([
        ('临 江 门','LINJIANGMEN',(255,120,29)),('江城轨道','JIANGCHENG RAIL',(207,226,209)),
        ('临江码头','FERRY TERMINAL',(226,236,231)),('七月十五','07 · 15',(231,94,51)),
        ('山城茶馆','TEAHOUSE',(209,139,65)),('大桥北路','DAQIAO BEILU',(230,239,222)),
        ('江  畔','RIVERSIDE',(244,149,76)),('往 西 岸','WEST BANK',(105,202,220))]):
        y=256*j+128
        d.text((723,y-3),cn,anchor='mm',font=font('Kaiti' if j in [4,6] else 'PingFang',184,0 if j in [4,6] else 5),fill=col)
        d.text((1600,y+6),en,anchor='mm',font=ImageFont.truetype('/System/Library/Fonts/Supplemental/Arial Narrow Bold.ttf',74),fill=tuple(int(k*.85) for k in col))
    write(a,'facade')
def lit():
    a=Image.new('RGB',(2048,2048),(6,5,5));d=ImageDraw.Draw(a)
    for j,line in enumerate(['临江里','七月半','长江','望江','茶馆','老街','山城','大桥']):
        for k,c in enumerate(line):
            d.text((128+j*256,1024+(k-(len(line)-1)/2)*432),c,anchor='mm',font=font('Xingkai',210),fill=(255,210,142))
    write(a,'lantern')
if __name__=='__main__':signs();lit()
