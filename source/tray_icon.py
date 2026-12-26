from PIL import Image, ImageDraw
from io import BytesIO
import struct

def render(n):
    size = 1024
    im = Image.new("RGBA", (size, size))
    draw = ImageDraw.Draw(im)
    draw.rounded_rectangle((12,12,1011,1011), radius=250, fill="white")
    tint = Image.linear_gradient("L").resize(im.size)
    im.paste(Image.composite(Image.new("RGB",im.size,"#ed174b"),
                             Image.new("RGB",im.size,"#ff5866"),tint),mask=im.getchannel("A"))
    draw.polygon([(340,282),(792,184),(792,650),(700,650),(700,352),
                  (432,410),(432,730),(340,730)], fill="white")
    for x,y in [(305,742),(665,662)]:
        draw.ellipse((x-126,y-104,x+126,y+104),fill="white")
    buf=BytesIO()
    im.resize((n,n), Image.Resampling.LANCZOS).save(buf,format="PNG")
    return buf.getvalue()

sizes=[16,20,24,28,32,40,48,64,96,128,256]
index=struct.pack("<HHH",0,1,len(sizes))
data=b""
for n in sizes:
    png=render(n)
    index+=struct.pack("<BBBBHHII",n%256,n%256,0,0,1,32,len(png),6+16*len(sizes)+len(data))
    data+=png
with open("tray.ico","wb") as f:
    f.write(index+data)
