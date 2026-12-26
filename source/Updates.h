#ifdef _WIN32
#include <winhttp.h>
#include <stdio.h>
#include <string.h>
#ifndef BUILD_NUMBER
#define BUILD_NUMBER 0
#endif
#define UPDATE_DONE (WM_APP+15)
static int checking;
static const char *numberField(const char *json,const char *key,U64 *out){
 const char *p=strstr(json,key);
 if(!p)return NULL;
 p+=strlen(key);p+=strspn(p," \t\r\n");
 if(*p++!=':')return NULL;
 p+=strspn(p," \t\r\n");
 size_t n=strspn(p,"0123456789");
 if(!n||n>18)return NULL;
 U64 v=0;
 while(n--)v=v*10+(*p++-'0');
 p+=strspn(p," \t\r\n");
 if(!v||(*p!=','&&*p!='}'))return NULL;
 *out=v;return p;
}
static unsigned parseRun(const char *body,U64 *id){
 const char *runs=strstr(body,"\"workflow_runs\"");
 U64 num=0;
 if(!runs||!numberField(runs,"\"run_number\"",&num)||num>0x7fffffff||
    !numberField(runs,"\"id\"",id))return 0;
 return (unsigned)num;
}
static DWORD WINAPI checkThread(void *window){
 U64 id=0;
 unsigned number=0;
 HINTERNET session=WinHttpOpen(L"AppleMusicTray-Portable",WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY,NULL,NULL,0);
 HINTERNET connection=NULL,request=NULL;
 if(session){
  WinHttpSetTimeouts(session,5000,5000,5000,8000);
  connection=WinHttpConnect(session,L"api.github.com",INTERNET_DEFAULT_HTTPS_PORT,0);
 }
 if(connection)request=WinHttpOpenRequest(connection,L"GET",
  L"/repos/863056768/AppleMusicTray/actions/workflows/portable.yml/runs?branch=portable&status=success&per_page=1",
  NULL,NULL,NULL,WINHTTP_FLAG_SECURE|WINHTTP_FLAG_REFRESH);
 DWORD status=0,size=sizeof(status),policy=WINHTTP_OPTION_REDIRECT_POLICY_NEVER;
 if(request&&WinHttpSetOption(request,WINHTTP_OPTION_REDIRECT_POLICY,&policy,sizeof(policy))&&
    WinHttpSendRequest(request,NULL,0,NULL,0,0,0)&&WinHttpReceiveResponse(request,NULL)&&
    WinHttpQueryHeaders(request,WINHTTP_QUERY_STATUS_CODE|WINHTTP_QUERY_FLAG_NUMBER,NULL,&status,&size,NULL)&&status==200){
  char body[65536];DWORD used=0,n=0;
  while(used<sizeof(body)-1&&WinHttpReadData(request,body+used,sizeof(body)-1-used,&n)){
   if(!n){body[used]=0;number=parseRun(body,&id);break;}
   used+=n;
  }
 }
 if(request)WinHttpCloseHandle(request);
 if(connection)WinHttpCloseHandle(connection);
 if(session)WinHttpCloseHandle(session);
 PostMessageW((HWND)window,UPDATE_DONE,number,(LPARAM)id);
 return 0;
}
static void beginCheck(void){
 if(checking)return;
 HANDLE thread=CreateThread(NULL,0,checkThread,host,0,NULL);
 if(thread){checking=1;CloseHandle(thread);}
 else MessageBoxW(host,TXT(Error),L"Apple Music Tray",MB_ICONWARNING);
}
static void finishCheck(unsigned number,U64 id){
 if(!checking)return;
 checking=0;
 WCHAR text[640],url[160];
 if(!number||!id){MessageBoxW(host,TXT(Error),L"Apple Music Tray",MB_ICONWARNING);return;}
 if(number<=BUILD_NUMBER){
  swprintf(text,640,TXT(Current),(unsigned)BUILD_NUMBER);
  MessageBoxW(host,text,L"Apple Music Tray",MB_ICONINFORMATION);return;
 }
 swprintf(text,640,TXT(New),number,(unsigned)BUILD_NUMBER);
 if(MessageBoxW(host,text,L"Apple Music Tray",MB_YESNO|MB_ICONINFORMATION)==IDYES){
  swprintf(url,160,L"https://github.com/863056768/AppleMusicTray/actions/runs/%llu",id);
  if((INT_PTR)ShellExecuteW(host,L"open",url,NULL,NULL,SW_SHOWNORMAL)<=32)
   MessageBoxW(host,TXT(Browser),L"Apple Music Tray",MB_ICONWARNING);
 }
}
#endif
