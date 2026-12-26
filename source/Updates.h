#ifdef _WIN32
#include <winhttp.h>
#include <bcrypt.h>
#include <stdio.h>
#include <string.h>
#include "ReleaseKey.h"
#ifndef BUILD_NUMBER
#define BUILD_NUMBER 0
#endif
#define UPDATE_DONE (WM_APP+15)
#define MAX_UPDATE (8*1024*1024)
#define SIG_SIZE 384
#define NOTES_SIZE 512
static int checking,autoCheck,silentCheck;
static HANDLE updateThread;
static BYTE *packageBytes;
static DWORD packageSize;
static WCHAR updateNotes[NOTES_SIZE+1];
static WCHAR oldPath[MAX_PATH],readyName[100];
static HANDLE handoff;
static void updateOption(int save){
 DWORD value=autoCheck,n=sizeof(value);
 if(save)RegSetKeyValueW(HKEY_CURRENT_USER,L"Software\\AppleMusicTray",L"CheckOnStart",
                          REG_DWORD,&value,sizeof(value));
 else if(!RegGetValueW(HKEY_CURRENT_USER,L"Software\\AppleMusicTray",L"CheckOnStart",
                      RRF_RT_REG_DWORD,NULL,&value,&n))autoCheck=value==1;
}
// Trailer: UTF-8 release notes, little-endian build number, RSA-PSS signature.
static DWORD verifiedVersion(BYTE *data,DWORD size){
 if(size<=SIG_SIZE+NOTES_SIZE+4||size>MAX_UPDATE||data[0]!='M'||data[1]!='Z')return 0;
 DWORD length=size-SIG_SIZE,version=0;
 BCRYPT_ALG_HANDLE sha=NULL,rsa=NULL;
 BCRYPT_KEY_HANDLE key=NULL;
 BYTE digest[32];
 BCRYPT_PSS_PADDING_INFO pad={BCRYPT_SHA256_ALGORITHM,32};
 if(!BCryptOpenAlgorithmProvider(&sha,BCRYPT_SHA256_ALGORITHM,NULL,0)&&
    !BCryptHash(sha,NULL,0,data,length,digest,sizeof(digest))&&
    !BCryptOpenAlgorithmProvider(&rsa,BCRYPT_RSA_ALGORITHM,NULL,0)&&
    !BCryptImportKeyPair(rsa,NULL,BCRYPT_RSAPUBLIC_BLOB,&key,(PUCHAR)releaseKey,sizeof(releaseKey),0)&&
    !BCryptVerifySignature(key,&pad,digest,sizeof(digest),data+length,SIG_SIZE,BCRYPT_PAD_PSS))
  memcpy(&version,data+length-4,4);
 if(key)BCryptDestroyKey(key);
 if(rsa)BCryptCloseAlgorithmProvider(rsa,0);
 if(sha)BCryptCloseAlgorithmProvider(sha,0);
 return version;
}
static DWORD WINAPI fetchRelease(void *unused){
 DWORD version=0,status=0,n=0,len=sizeof(status);
 HINTERNET session=WinHttpOpen(L"AppleMusicTray",WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY,NULL,NULL,0);
 HINTERNET server=NULL,req=NULL;
 if(session){
  WinHttpSetTimeouts(session,6000,6000,8000,15000);
  server=WinHttpConnect(session,L"github.com",INTERNET_DEFAULT_HTTPS_PORT,0);
 }
 if(server)req=WinHttpOpenRequest(server,L"GET",
  L"/863056768/AppleMusicTray/releases/latest/download/AppleMusicTray-Portable.exe",
  NULL,NULL,NULL,WINHTTP_FLAG_SECURE|WINHTTP_FLAG_REFRESH);
 DWORD policy=WINHTTP_OPTION_REDIRECT_POLICY_DISALLOW_HTTPS_TO_HTTP;
 packageSize=0;
 if(req&&WinHttpSetOption(req,WINHTTP_OPTION_REDIRECT_POLICY,&policy,sizeof(policy))&&
    WinHttpSendRequest(req,NULL,0,NULL,0,0,0)&&WinHttpReceiveResponse(req,NULL)&&
    WinHttpQueryHeaders(req,WINHTTP_QUERY_STATUS_CODE|WINHTTP_QUERY_FLAG_NUMBER,NULL,&status,&len,NULL)&&status==200){
  packageBytes=malloc(MAX_UPDATE);
  while(packageBytes&&packageSize<MAX_UPDATE&&WinHttpReadData(req,packageBytes+packageSize,MAX_UPDATE-packageSize,&n)){
   if(!n){version=verifiedVersion(packageBytes,packageSize);break;}
   packageSize+=n;
  }
 }
 if(req)WinHttpCloseHandle(req);
 if(server)WinHttpCloseHandle(server);
 if(session)WinHttpCloseHandle(session);
 return version;
}
static void beginCheck(int silent){
 if(checking)return;
 updateThread=CreateThread(NULL,0,fetchRelease,NULL,0,NULL);
 if(updateThread){checking=1;silentCheck=silent;}
 else if(!silent)MessageBoxW(host,TXT(Error),L"Apple Music Tray",MB_ICONWARNING);
}
static int makePaths(WCHAR *self,U64 token){
 DWORD n=GetModuleFileNameW(NULL,self,MAX_PATH);
 if(!n||n>MAX_PATH-32)return 0;
 swprintf(oldPath,MAX_PATH,L"%ls.%016llx.old",self,token);
 swprintf(readyName,100,L"Local\\AMTrayReady-%016llx",token);
 return 1;
}
static void detectHandoff(const char *args){
 U64 token=0;WCHAR self[MAX_PATH];
 if(sscanf(args,"--updated=%llx",&token)==1&&token&&makePaths(self,token))
  handoff=OpenEventW(EVENT_MODIFY_STATE,FALSE,readyName);
}
static void signalReady(void){
 SetEvent(handoff);CloseHandle(handoff);
 // The previous process exits after receiving the signal. Clean up only its signed image.
 for(int attempt=0;attempt<60;attempt++){
  HANDLE f=CreateFileW(oldPath,GENERIC_READ|DELETE,FILE_SHARE_READ,NULL,OPEN_EXISTING,FILE_FLAG_OPEN_REPARSE_POINT,NULL);
  if(f!=INVALID_HANDLE_VALUE){
   DWORD size=GetFileSize(f,NULL),n=0;
   BYTE *data=size<MAX_UPDATE?malloc(size):NULL;
   if(data&&ReadFile(f,data,size,&n,NULL)&&n==size){
    DWORD v=verifiedVersion(data,n);
    if(v&&v<BUILD_NUMBER){
     FILE_DISPOSITION_INFO info={TRUE};
     if(SetFileInformationByHandle(f,FileDispositionInfo,&info,sizeof(info))){
      free(data);CloseHandle(f);break;
     }
    }else{free(data);CloseHandle(f);break;}
   }
   free(data);CloseHandle(f);
  }
  Sleep(100);
 }
}
static int replaceSelf(void){
 WCHAR self[MAX_PATH],stage[MAX_PATH],command[MAX_PATH+64];
 U64 token=0;
 if(BCryptGenRandom(NULL,(BYTE*)&token,sizeof(token),BCRYPT_USE_SYSTEM_PREFERRED_RNG)||!token||!makePaths(self,token))return 0;
 swprintf(stage,MAX_PATH,L"%ls.%016llx.tmp",self,token);
 HANDLE ready=CreateEventW(NULL,TRUE,FALSE,readyName);
 if(!ready)return 0;
 HANDLE f=CreateFileW(stage,GENERIC_WRITE,0,NULL,CREATE_NEW,FILE_ATTRIBUTE_NORMAL,NULL);
 if(f==INVALID_HANDLE_VALUE){CloseHandle(ready);return 0;}
 DWORD n=0;
 int ok=WriteFile(f,packageBytes,packageSize,&n,NULL)&&n==packageSize&&FlushFileBuffers(f);
 CloseHandle(f);
 if(!ok||!MoveFileW(self,oldPath)){DeleteFileW(stage);CloseHandle(ready);return 0;}
 int moved=MoveFileW(stage,self);
 ok=0;
 if(moved){
  // Verify the actual replacement again before starting it, with write/delete sharing denied.
  f=CreateFileW(self,GENERIC_READ,FILE_SHARE_READ,NULL,OPEN_EXISTING,FILE_FLAG_OPEN_REPARSE_POINT,NULL);
  if(f!=INVALID_HANDLE_VALUE){
   if(GetFileSize(f,NULL)==packageSize&&ReadFile(f,packageBytes,packageSize,&n,NULL)&&n==packageSize&&
      verifiedVersion(packageBytes,n)>BUILD_NUMBER){
    STARTUPINFOW si={0};si.cb=sizeof(si);PROCESS_INFORMATION pi={0};
    swprintf(command,MAX_PATH+64,L"\"%ls\" --updated=%016llx",self,token);
    if(CreateProcessW(self,command,NULL,NULL,FALSE,0,NULL,NULL,&si,&pi)){
     HANDLE wait[2]={ready,pi.hProcess};
     ok=WaitForMultipleObjects(2,wait,FALSE,15000)==WAIT_OBJECT_0;
     if(!ok&&WaitForSingleObject(pi.hProcess,0)==WAIT_TIMEOUT){
      TerminateProcess(pi.hProcess,1);WaitForSingleObject(pi.hProcess,5000);
     }
     CloseHandle(pi.hThread);CloseHandle(pi.hProcess);
    }
   }
   CloseHandle(f);
  }
 }
 CloseHandle(ready);
 if(!ok){
  if(!moved)DeleteFileW(stage);
  for(int i=0;i<20;i++){
   if(MoveFileExW(oldPath,self,moved?MOVEFILE_REPLACE_EXISTING:0))break;
   Sleep(100);
  }
 }
 return ok;
}
static void pollUpdate(void){
 if(!updateThread||WaitForSingleObject(updateThread,0)!=WAIT_OBJECT_0)return;
 DWORD version=0;GetExitCodeThread(updateThread,&version);
 CloseHandle(updateThread);updateThread=NULL;
 WCHAR text[1024];
 int restart=0;
 if(!version){
  if(!silentCheck)MessageBoxW(host,TXT(Error),L"Apple Music Tray",MB_ICONWARNING);
 }else if(version<=BUILD_NUMBER){
  if(!silentCheck){
   swprintf(text,1024,TXT(Current),(unsigned)BUILD_NUMBER);
   MessageBoxW(host,text,L"Apple Music Tray",MB_ICONINFORMATION);
  }
 }else{
  int count=MultiByteToWideChar(CP_UTF8,0,(char*)packageBytes+packageSize-SIG_SIZE-4-NOTES_SIZE,
                                 NOTES_SIZE,updateNotes,NOTES_SIZE);
  updateNotes[count]=0;
  swprintf(text,1024,TXT(New),(unsigned)version,(unsigned)BUILD_NUMBER,updateNotes);
  if(MessageBoxW(host,text,L"Apple Music Tray",MB_YESNO|MB_DEFBUTTON2|MB_ICONINFORMATION)==IDYES){
   restart=replaceSelf();
   if(!restart)MessageBoxW(host,TXT(ReplaceFail),L"Apple Music Tray",MB_ICONWARNING);
  }
 }
 free(packageBytes);packageBytes=NULL;checking=0;
 if(restart){hidden=NULL;DestroyWindow(host);}
}
#endif
