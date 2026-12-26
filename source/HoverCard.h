#ifndef _WIN32
typedef HANDLE HDC;
typedef struct { HDC hdc; BOOL erase; RECT rcPaint; BOOL restore,update; unsigned char reserved[32]; } PAINTSTRUCT;
DECL(HDC,CreateCompatibleDC,(HDC))
DECL(HANDLE,CreateCompatibleBitmap,(HDC,int,int))
DECL(BOOL,DeleteDC,(HDC))
DECL(BOOL,BitBlt,(HDC,int,int,int,int,HDC,int,int,DWORD))
DECL(HDC,BeginPaint,(HWND,PAINTSTRUCT*))
DECL(BOOL,EndPaint,(HWND,const PAINTSTRUCT*))
DECL(BOOL,GetClientRect,(HWND,RECT*))
DECL(BOOL,InvalidateRect,(HWND,const RECT*,BOOL))
DECL(int,FillRect,(HDC,const RECT*,HANDLE))
DECL(HANDLE,CreateSolidBrush,(DWORD))
DECL(BOOL,DeleteObject,(HANDLE))
DECL(HANDLE,SelectObject,(HDC,HANDLE))
DECL(HANDLE,CreateFontW,(int,int,int,int,int,DWORD,DWORD,DWORD,DWORD,DWORD,DWORD,DWORD,DWORD,LPCWSTR))
DECL(DWORD,SetTextColor,(HDC,DWORD))
DECL(int,SetBkMode,(HDC,int))
DECL(int,SaveDC,(HDC))
DECL(BOOL,RestoreDC,(HDC,int))
DECL(int,IntersectClipRect,(HDC,int,int,int,int))
DECL(int,DrawTextW,(HDC,LPCWSTR,int,RECT*,UINT))
DECL(int,StretchDIBits,(HDC,int,int,int,int,int,int,int,int,const void*,const void*,UINT,DWORD))
DECL(HANDLE,CreateRoundRectRgn,(int,int,int,int,int,int))
DECL(int,SetWindowRgn,(HWND,HANDLE,BOOL))
#endif
static MediaData displayMedia;
#define CARD_W 352
#define CARD_H 154
static U64 titleSince;
static int titleScroll;
static int hasCJK(LPCWSTR s){for(;*s;s++)if((*s>=0x2e80&&*s<=0x9fff)||(*s>=0xf900&&*s<=0xfaff)||(*s>=0xd800&&*s<=0xdbff))return 1;return 0;}
static void cardAction(int action);
static unsigned cardColor(void){
 if(!displayMedia.art)return 0x393331;
 unsigned r=0,g=0,b=0,n=0;
 for(unsigned i=0;i<4096;i+=5){
  unsigned p=displayMedia.pixels[i],rr=(p>>16)&255,gg=(p>>8)&255,bb=p&255;
  if(rr+gg+bb<50||rr+gg+bb>690)continue;
  r+=rr;g+=gg;b+=bb;n++;
 }
 if(!n)return 0x393331;
 return (34+r/n*20/100)|((32+g/n*20/100)<<8)|((38+b/n*20/100)<<16);
}
static void fillCard(HDC dc,int x,int y,int w,int h,DWORD color){
 RECT r={x,y,x+w,y+h};HANDLE b=CreateSolidBrush(color);if(b){FillRect(dc,&r,b);DeleteObject(b);}
}
static void cardText(HDC dc,LPCWSTR s,int x,int y,int w,int h,int size,int weight,DWORD color){
 HANDLE font=CreateFontW(-size,0,0,0,weight,0,0,0,1,0,0,5,0,hasCJK(s)?W("Microsoft YaHei"):W("Segoe UI Variable Display"));
 HANDLE prev=font?SelectObject(dc,font):0;SetTextColor(dc,color);SetBkMode(dc,1);
 RECT r={x,y,x+w,y+h};DrawTextW(dc,s,-1,&r,0x8000|0x20|0x4|0x800);
 if(prev)SelectObject(dc,prev);if(font)DeleteObject(font);
}
static void drawTitle(HDC dc,LPCWSTR text,int width){
 HANDLE font=CreateFontW(-17,0,0,0,600,0,0,0,1,0,0,5,0,hasCJK(text)?W("Microsoft YaHei"):W("Segoe UI Variable Display"));
 HANDLE old=font?SelectObject(dc,font):0;SetTextColor(dc,0xffffff);SetBkMode(dc,1);
 RECT measure={0,0,0,34};DrawTextW(dc,text,-1,&measure,0x400|0x20|0x800);
 int tw=measure.right-measure.left;titleScroll=tw>width;
 RECT r={90,19,90+width,43};
 if(!titleScroll)DrawTextW(dc,text,-1,&r,0x20|4|0x800|0x8000);
 else{
  U64 now=GetTickCount64(),elapsed=now>=titleSince?now-titleSince:0;
  unsigned travel=(unsigned)(tw+44),period=1200+travel*1000/36;
  unsigned phase=(unsigned)(elapsed%period),offset=phase<1200?0:(phase-1200)*36/1000;
  int saved=SaveDC(dc);
  if(saved){IntersectClipRect(dc,90,19,90+width,43);
   RECT a={90-(int)offset,19,90-(int)offset+tw+4,43};DrawTextW(dc,text,-1,&a,0x20|4|0x800);
   a.left+=travel;a.right+=travel;DrawTextW(dc,text,-1,&a,0x20|4|0x800);RestoreDC(dc,saved);
  }else DrawTextW(dc,text,-1,&r,0x20|4|0x800|0x8000);
 }
 if(old)SelectObject(dc,old);if(font)DeleteObject(font);
}
static void timeText(WCHAR *s,long long ticks){
 unsigned sec=(unsigned)(ticks/10000000),min=sec/60;unsigned i=0;
 if(min>=100)s[i++]='0'+min/100%10;if(min>=10)s[i++]='0'+min/10%10;
 s[i++]='0'+min%10;s[i++]=':';s[i++]='0'+sec%60/10;s[i++]='0'+sec%10;s[i]=0;
}
static int hotButton=-1,pressedButton=-1,flashButton=-1;
static U64 flashAt;
static int buttonCenter(int i){return i==0?119:i==1?176:i==2?233:316;}
static int buttonAt(int x,int y){
 if(y<106||y>=148)return -1;
 for(int i=0;i<4;i++)if(x>=buttonCenter(i)-23&&x<buttonCenter(i)+23)return i;
 return -1;
}
static void resetCardButtons(void){hotButton=pressedButton=flashButton=-1;}
static unsigned mixColor(unsigned a,unsigned b,int k){
 unsigned c=0;for(int i=0;i<24;i+=8)c|=((((a>>i)&255)*(100-k)+((b>>i)&255)*k)/100)<<i;return c;
}
static void roundButton(HDC dc,int x,int y,int w,int h,int radius,DWORD c){
 for(int row=0;row<h;row++){int t=row<radius?radius-row:row>=h-radius?row-(h-radius-1):0;int inset=0;
 while(inset<radius&&(radius-inset)*(radius-inset)+t*t>radius*radius)inset++;
 fillCard(dc,x+inset,y+row,w-2*inset,1,c);}
}
/* 4x4 subpixel coverage rasterizer: smooth edge pixels blended into button background. */
static void aaTriangle(HDC dc,int x,int y,int w,int h,int left,DWORD bg){
 for(int py=0;py<h;py++){int last=0,start=0;for(int px=0;px<=w;px++){
  int coverage=0;if(px<w){
  for(int sy=0;sy<4;sy++)for(int sx=0;sx<4;sx++){
   int xx=px*4+sx,yy=py*4+sy;if(left)xx=w*4-1-xx;
   if(yy*w*4>=xx*h*2&&yy*w*4<(h*4)*(w*4)-xx*h*2)coverage++;
  }
  }if(coverage!=last){if(last)fillCard(dc,x+start,y+py,px-start,1,mixColor(bg,0xffffff,last*100/16));start=px;last=coverage;}
 }}
}
static void aaRound(HDC dc,int x,int y,int w,int h,int radius,DWORD bg,DWORD fg){
 for(int py=0;py<h;py++){int last=0,start=0;for(int px=0;px<=w;px++){
  int count=0,r=radius*8;if(px<w){
  for(int sy=0;sy<4;sy++)for(int sx=0;sx<4;sx++){
   int xx=px*8+sx*2+1,yy=py*8+sy*2+1;
   int dx=xx<r?r-xx:xx>w*8-r?xx-(w*8-r):0,dy=yy<r?r-yy:yy>h*8-r?yy-(h*8-r):0;
   if(dx*dx+dy*dy<=r*r)count++;
  }
  }if(count!=last){if(last)fillCard(dc,x+start,y+py,px-start,1,mixColor(bg,fg,last*100/16));start=px;last=count;}
 }}
}
static void transport(HDC dc,int i,int playing,unsigned bg){
 int cx=buttonCenter(i),cy=126,shrink=0,alpha=0;
 if(hotButton==i)alpha=10;
 if(pressedButton==i){alpha=24;shrink=2;}
 if(flashButton==i){U64 elapsed=GetTickCount64()-flashAt;if(elapsed<180){int fade=(int)(180-elapsed);alpha+=fade*20/180;shrink=fade*2/180;}}
 if(alpha){roundButton(dc,cx-20,cy-19,40,38,12,mixColor(bg,0xffffff,alpha));bg=mixColor(bg,0xffffff,alpha);}
 DWORD col=0xffffff;
 if(i==3){
  aaRound(dc,cx-10,cy-7,20,14,3,bg,col);
  aaRound(dc,cx-8,cy-5,16,10,1,col,bg);
  aaRound(dc,cx,cy-1,7,5,1,bg,col);
 }else if(i==1&&playing){
  for(int j=-1;j<=1;j+=2)aaRound(dc,cx+j*5-3,cy-10+shrink,6,20-2*shrink,2,bg,col);
 }else if(i==1)aaTriangle(dc,cx-7+shrink,cy-10+shrink,17-2*shrink,20-2*shrink,0,bg);
 else {int w=11-shrink,h=14-2*shrink;for(int k=-1;k<=0;k++)aaTriangle(dc,cx+k*w,cy-h/2,w,h,i==0,bg);}

}
static LRESULT CALLBACK cardWnd(HWND w,UINT msg,WPARAM wp,LPARAM lp){
 if(msg==0x20){SetCursor(LoadCursorW(0,(LPCWSTR)P(32512)));return 1;}
 if(msg==0x14)return 1;
 if(msg==0x84)return 1;
 if(msg==0x21)return 3;
 if(msg==0x200||msg==0x201||msg==0x202){
  int x=(short)(lp&65535),y=(short)((lp>>16)&65535);
  int hit=(displayMedia.available)?buttonAt(x,y):-1;
  if(msg==0x200){if(hotButton!=hit){hotButton=hit;InvalidateRect(w,0,0);}}
  if(msg==0x201){pressedButton=hit;hotButton=hit;InvalidateRect(w,0,0);}
  if(msg==0x202){int old=pressedButton;pressedButton=-1;hotButton=hit;
   if(hit>=0&&old==hit){flashButton=hit;flashAt=GetTickCount64();cardAction(hit==0?17:hit==1?20:hit==2?16:99);}InvalidateRect(w,0,0);}
  return 0;
 }
 if(msg==0xf){
  PAINTSTRUCT ps;zero(&ps,sizeof(ps));HDC screen=BeginPaint(w,&ps);RECT r;GetClientRect(w,&r);
  int width=r.right,height=r.bottom;
  HDC mem=CreateCompatibleDC(screen);HANDLE bitmap=mem?CreateCompatibleBitmap(screen,width,height):0;
  HANDLE oldBitmap=bitmap?SelectObject(mem,bitmap):0;
  HDC dc=oldBitmap?mem:screen;unsigned c=cardColor();
  fillCard(dc,0,0,width,height,c);
  for(int y=0;y<106;y++)fillCard(dc,0,y,width,1,mixColor(c,0xffffff,10*(106-y)/106));
  if(displayMedia.art){
   struct {unsigned size;int width,height;unsigned short planes,bits;unsigned compression,image;int x,y;unsigned used,important;} bi={40,64,-64,1,32,0,16384,0,0,0,0};
   int saved=SaveDC(dc);
#ifdef _WIN32
   HRGN clip=CreateRoundRectRgn(16,14,77,75,12,12);
   if(saved&&clip)SelectClipRgn(dc,clip);
   if(clip)DeleteObject(clip);
#endif
   StretchDIBits(dc,16,14,60,60,0,0,64,64,displayMedia.pixels,(const void*)&bi,0,0xcc0020);
   if(saved)RestoreDC(dc,saved);
  }else{
   roundButton(dc,16,14,60,60,8,mixColor(c,0xffffff,18));
   cardText(dc,W("\x266b"),33,24,38,40,28,500,0xffffff);
  }
  drawTitle(dc,displayMedia.available?displayMedia.title:W("Apple Music"),width-106);
  cardText(dc,displayMedia.available?displayMedia.artist:W("No track information"),90,44,width-106,22,14,400,0xdcdada);
  if(displayMedia.available){
   long long position=displayMedia.position;
   if(displayMedia.status==4&&displayMedia.duration>0){U64 now=GetTickCount64();if(now>=displayMedia.sampledAt){U64 delta=now-displayMedia.sampledAt;U64 remain=(U64)(displayMedia.duration-position);position+=(long long)(delta>remain/10000?remain:delta*10000);}}
   WCHAR a[16],b[16];timeText(a,position);timeText(b,displayMedia.duration);
   if(displayMedia.duration>0){
    cardText(dc,a,16,81,48,20,12,400,0xdcdada);
    cardText(dc,b,width-51,81,46,20,12,400,0xdcdada);
    int track=width-120,p=(int)(track*position/displayMedia.duration);
    fillCard(dc,60,90,track,3,mixColor(c,0xffffff,23));
    if(p>0&&p<=track)fillCard(dc,60,90,p,3,0xffffff);
   }
   unsigned buttonBg=c;
   for(int i=0;i<4;i++)transport(dc,i,displayMedia.status==4,buttonBg);

  }
  if(oldBitmap){BitBlt(screen,0,0,width,height,mem,0,0,0xcc0020);SelectObject(mem,oldBitmap);}if(bitmap)DeleteObject(bitmap);if(mem)DeleteDC(mem);
  EndPaint(w,&ps);return 0;
 }
 return DefWindowProcW(w,msg,wp,lp);
}
