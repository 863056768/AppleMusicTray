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
 return 0;
}
