#define _WIN32_WINNT 0x0A00
#include <windows.h>
#include <assert.h>
static int adds, removes, fail;
static HHOOK WINAPI add(int id, HOOKPROC proc, HINSTANCE h, DWORD tid){
 assert(id==WH_MOUSE_LL && proc && h && !tid); adds++;return fail?NULL:(HHOOK)1;
}
static BOOL WINAPI drop(HHOOK h){assert(h==(HHOOK)1);removes++;return TRUE;}
#undef SetWindowsHookExW
#define SetWindowsHookExW add
#define UnhookWindowsHookEx drop
#define MessageBoxW(...) 0
#include "TrayMain.c"
int main(void){
 assert(!closeEnabled && !mouseHook);
 setCloseMode(0);assert(!removes);
 setCloseMode(1);setCloseMode(1);assert(closeEnabled && adds==1);
 pressed=(HWND)1;setCloseMode(0);assert(!pressed && !mouseHook && !closeEnabled && removes==1);
 fail=1;setCloseMode(1);assert(!mouseHook && !closeEnabled);
 fail=0;setCloseMode(1);assert(closeEnabled && adds==3);
 setCloseMode(0);assert(removes==2);
 HMODULE binary=LoadLibraryExW(L"AppleMusicTray-Portable.exe",0,LOAD_LIBRARY_AS_DATAFILE);
 assert(binary);
 for(int size=16;size<=32;size+=4){
  HICON icon=LoadImageW(binary,MAKEINTRESOURCEW(1),IMAGE_ICON,size,size,0);
  assert(icon);DestroyIcon(icon);
 }
 FreeLibrary(binary);
 assert(hoverEnabled);
 hoverActive=hoverShown=1;queuedCommand=17;
 setHoverEnabled(0);hoverMove();
 assert(!hoverActive&&!hoverShown&&!mediaThread&&!queuedCommand);
 setHoverEnabled(1);assert(hoverEnabled);
 for(int i=0;i<4;i++)assert(buttonAt(buttonCenter(i),126)==i);
 assert(buttonAt(176,90)==-1);
 return 0;
}
