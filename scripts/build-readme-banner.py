from PIL import Image, ImageDraw, ImageFont, ImageFilter
from pathlib import Path
import math, random

W,H=960,288
root=Path('assets')
root.mkdir(exist_ok=True)
def f(size,style='bold'):
    dirs={'bold':'/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf',
          'regular':'/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf',
          'mono':'/usr/share/fonts/truetype/dejavu/DejaVuSansMono.ttf'}
    return ImageFont.truetype(dirs[style],size)

im=Image.new('RGB',(W,H)); d=ImageDraw.Draw(im)
for y in range(H):
    t=y/H
    d.line((0,y,W,y), fill=tuple(round(a+(b-a)*t) for a,b in zip((10,18,34),(14,41,49))))
glow=Image.new('RGBA',(W,H)); gg=ImageDraw.Draw(glow)
gg.ellipse((535,98,1010,325),fill=(41,150,127,74))
glow=glow.filter(ImageFilter.GaussianBlur(48))
im=Image.alpha_composite(im.convert('RGBA'),glow).convert('RGB')
d=ImageDraw.Draw(im)
rng=random.Random(265)
for _ in range(100):
    x=rng.randrange(480,W-18);y=rng.randrange(22,189);r=rng.choice([1,1,1,2])
    d.ellipse((x,y,x+r,y+r),fill=rng.choice(['#607F83','#A4B9AE','#D8D2AB','#365462']))
d.ellipse((839,51,903,115),fill='#D5CE9D')
d.ellipse((861,42,916,106),fill='#111F32')
d.polygon([(490,215),(547,171),(577,187),(628,151),(674,182),(726,134),(772,184),(814,147),(887,202),(950,154),(960,168),(960,240),(490,240)],fill='#203747')
for x,y,sc in ((570,204,0.8),(631,199,1.1),(756,210,1.0),(913,203,1.1),(952,209,.8)):
    for a in (0,13,25):
        d.polygon([(x,y-round((62-a)*sc)),(x-round((19+a/5)*sc),y-round((24-a/2)*sc)),(x+round((19+a/5)*sc),y-round((24-a/2)*sc))],fill='#142D38')
d.polygon([(460,247),(566,234),(698,234),(853,237),(960,228),(960,288),(460,288)],fill='#172B35')
for t in range(520,955,25):
    d.line((t,249,t-11,260),fill='#495762',width=3)
d.line((497,246,958,246),fill='#8A9CA2',width=2)
d.line((493,258,958,258),fill='#6D8189',width=2)
d.rounded_rectangle((19,18,941,270),radius=16,outline='#395462',width=1)
d.rounded_rectangle((48,41,221,69),radius=14,fill='#153344',outline='#366171')
d.text((60,47),'ADVENT OF CODE  /  COMMUNITY EDITION',font=f(11,'mono'),fill='#C5E4DE')
d.text((47,83),'CHRISTMAS',font=f(50),fill='#F7F5E7',stroke_width=0)
d.text((47,133),'CODE EXPRESS',font=f(50),fill='#F3B65D')
d.text((50,200),'PYTHON  /  JAVASCRIPT  /  C++',font=f(14,'mono'),fill='#C7E5DD')
d.line((51,227,394,227),fill='#375663',width=1)
d.text((51,239),'267 DAYS   ·   523 PARTS   ·   OFFLINE ARCHIVE',font=f(11,'mono'),fill='#9DBBB6')
base=im
def train(img, x, j):
    d=ImageDraw.Draw(img,'RGBA')
    def rr(x1,y1,x2,y2,r,fill,outline=None,width=1):
        d.rounded_rectangle((x+x1,y1,x+x2,y2),r,fill=fill,outline=outline,width=width)
    def box(x1,y1,x2,y2,fill):
        d.rectangle((x+x1,y1,x+x2,y2),fill=fill)
    for k in range(10):
        t=((j/55+k/10)%1)
        s=3+8*t; px=x+177-47*t;py=170-50*t
        d.ellipse((px-s,py-s,px+s,py+s),fill=(211,225,203,round(65*(1-t))))
    d.ellipse((x-17,234,x+233,250),fill=(0,0,0,75))
    box(58,224,83,229,'#CD8B51')
    rr(-9,196,70,234,6,'#355B59','#85A89C',1)
    rr(-13,189,75,199,4,'#182B38','#556D77')
    box(-2,220,62,225,'#C19152')
    for jx in (4,35):
        rr(jx,202,jx+24,216,3,'#142D39','#699388')
        box(jx+3,204,jx+21,212,'#E6A952')
    rr(78,178,127,235,6,'#A64242','#E3876E',1)
    rr(73,170,130,183,5,'#202E3C','#697B80')
    rr(89,186,113,207,4,'#203741','#FFBC6E')
    box(94,190,108,204,'#F4CAA0')
    rr(120,198,208,233,12,'#942F40','#D76A61',1)
    box(135,204,192,206,'#C96F66')
    rr(162,181,176,202,3,'#293946','#91A3A5')
    rr(158,177,180,184,3,'#1A2C39','#718B96')
    rr(202,207,211,224,4,'#26394A','#ACC0B0')
    d.ellipse((x+203,209,x+213,219),fill='#FFE19A')
    d.polygon([(x+209,212),(x+249,197),(x+245,227),(x+209,217)],fill=(248,206,129,25))
    rr(77,224,209,235,4,'#243B47','#506673')
    d.polygon([(x+205,226),(x+221,227),(x+228,237),(x+202,237)],fill='#85464A',outline='#C87960')
    for n,(cx,ry) in enumerate(((8,9),(54,9),(101,13),(154,13),(192,13))):
        cy=245-ry
        d.ellipse((x+cx-ry,cy-ry,x+cx+ry,cy+ry),fill='#1C2936',outline='#BC8872',width=2)
        for k in range(4):
            a=j*.15+k*math.pi/2
            d.line((x+cx,cy,x+cx+math.cos(a)*(ry-3),cy+math.sin(a)*(ry-3)),fill='#748A91',width=1)
        d.ellipse((x+cx-2,cy-2,x+cx+2,cy+2),fill='#EFC17B')
    d.line((x+102,231,x+192,231),fill='#DAA473',width=2)

frames=[]
for i in range(39):
    t=i/38; ease=t*t*(3-2*t); current=base.copy()
    train(current,round(590+85*ease),i)
    frames.append(current)

palette=frames[-1].quantize(colors=200,method=Image.Quantize.MEDIANCUT)
encoded=[a.quantize(palette=palette,dither=Image.Dither.NONE) for a in frames]
encoded[0].save(root/'readme-train.gif', save_all=True,append_images=encoded[1:],
                duration=[70]*38+[1400],optimize=True,disposal=1)

