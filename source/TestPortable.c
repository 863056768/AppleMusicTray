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
#define CLOSE_PREF_PATH L"Software\\AppleMusicTray-CI-CloseDefault"
#include "TrayMain.c"
int main(void){
 LANGID locales[]={0x0409,0x0804,0x0404,0x0411,0x0412,0x0407,0x040c,0x080a,0x0416};
 for(int i=0;i<UI_COUNT;i++){
  assert(languageFor(locales[i])==i);
  for(int k=0;k<TXT_COUNT;k++)assert(strings[k][i]&&strings[k][i][0]);
 }
 assert(languageFor(0x0c04)==LANG_TW_UI&&languageFor(0x1004)==LANG_CN_UI);
 assert(languageFor(0x0410)==LANG_EN_UI);
 FILE *fp=fopen("AppleMusicTray-Portable.exe","rb");assert(fp);
 BYTE *data=malloc(MAX_UPDATE);DWORD n=fread(data,1,MAX_UPDATE,fp);fclose(fp);
 assert(verifiedVersion(data,n)==BUILD_NUMBER&&BUILD_NUMBER>0);
 data[200]^=1;assert(!verifiedVersion(data,n));data[200]^=1;
 data[n-SIG_SIZE-1]^=1;assert(!verifiedVersion(data,n));data[n-SIG_SIZE-1]^=1;
 assert(!verifiedVersion(data,n-1));free(data);
 assert(!closeEnabled && !mouseHook);
 closePreference(1);assert(closeEnabled && !mouseHook);
 setCloseMode(0);closePreference(0);
 closePreference(1);assert(!closeEnabled && !mouseHook);
 setCloseMode(1);closePreference(0);setCloseMode(0);
 closePreference(1);assert(closeEnabled && !mouseHook);
 setCloseMode(0);
 assert(!RegDeleteKeyW(HKEY_CURRENT_USER,CLOSE_PREF_PATH));
 adds=removes=0;
 HWND mainWindow=(HWND)42,other=(HWND)43;
 trayReady=closeEnabled=1;
 reconcileMouse(NULL,0,0,0,0);assert(!mouseHook);
 reconcileMouse(mainWindow,77,1,0,0);
 reconcileMouse(mainWindow,77,1,0,0);assert(adds==1&&armed==mainWindow);
 reconcileMouse(mainWindow,77,1,1,0);assert(!mouseHook&&closeEnabled);
 reconcileMouse(mainWindow,77,0,0,0);assert(removes==1);
 reconcileMouse(mainWindow,77,0,1,1);assert(mouseHook&&adds==2);
 reconcileMouse(mainWindow,77,0,1,0);assert(mouseHook&&adds==2);
 reconcileMouse(mainWindow,77,1,0,0);assert(adds==2&&!restoreUntil);
 pressed=mainWindow;pressedPid=77;
 reconcileMouse(other,78,1,0,0);assert(!pressedPid&&mouseHook&&armed==other);
 reconcileMouse(NULL,0,0,0,0);assert(pressed&&mouseHook&&!armed);
 assert(mouse(0,WM_LBUTTONUP,0)==1&&!pressed);
 reconcileMouse(NULL,0,0,0,0);assert(!mouseHook&&removes==2);
 fail=1;reconcileMouse(other,78,1,0,0);assert(!mouseHook&&closeEnabled);
 fail=0;reconcileMouse(other,78,1,0,0);assert(adds==3);
 hookRetry=0;reconcileMouse(other,78,1,0,0);assert(mouseHook&&adds==4);
 trayReady=0;reconcileMouse(other,78,1,0,0);assert(!mouseHook);
 closeEnabled=0;trayReady=1;reconcileMouse(other,78,1,0,1);assert(!mouseHook);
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
