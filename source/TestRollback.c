#include "TrayMain.c"
#include <assert.h>
int main(void){
 // Exercise the real HTTP path with a release signed by the pinned key.
 DWORD previous=fetchRelease(NULL);
 assert(previous>0&&previous<=BUILD_NUMBER);
 printf("Verified public release #%lu via WinHTTP\n",previous);
 // The same or older image must be rejected after staging, restoring the running test file.
 WCHAR path[MAX_PATH];assert(GetModuleFileNameW(NULL,path,MAX_PATH));
 HANDLE file=CreateFileW(path,GENERIC_READ,FILE_SHARE_READ|FILE_SHARE_DELETE,NULL,OPEN_EXISTING,0,NULL);
 BY_HANDLE_FILE_INFORMATION before,after;
 assert(file!=INVALID_HANDLE_VALUE&&GetFileInformationByHandle(file,&before));
 CloseHandle(file);
 assert(!replaceSelf());
 file=CreateFileW(path,GENERIC_READ,FILE_SHARE_READ|FILE_SHARE_DELETE,NULL,OPEN_EXISTING,0,NULL);
 assert(file!=INVALID_HANDLE_VALUE&&GetFileInformationByHandle(file,&after));
 assert(before.nFileIndexHigh==after.nFileIndexHigh&&before.nFileIndexLow==after.nFileIndexLow);
 assert(GetFileAttributesW(oldPath)==INVALID_FILE_ATTRIBUTES);
 CloseHandle(file);free(packageBytes);
 puts("Rollback preserved the running file identity");
 return 0;
}
