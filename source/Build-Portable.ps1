$ErrorActionPreference = 'Stop'
Set-Location $PSScriptRoot
windres portable.rc -O coff -o portable.o
if ($LASTEXITCODE) {exit 1}
gcc "-DBUILD_NUMBER=$env:GITHUB_RUN_NUMBER" -Os -s -mwindows -DUNICODE -D_UNICODE '-Wl,--no-insert-timestamp' TrayMain.c portable.o -o AppleMusicTray-Portable.exe -lshcore -lruntimeobject -lole32 -loleaut32 -lgdi32 -lshell32 -ladvapi32 -luser32 -lwinhttp -lbcrypt
exit $LASTEXITCODE
