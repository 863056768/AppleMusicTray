$ErrorActionPreference = 'Stop'
Set-Location $PSScriptRoot
gcc -Os -s -mwindows -DUNICODE -D_UNICODE '-Wl,--no-insert-timestamp' TrayMain.c -o AppleMusicTray-Portable.exe -lshcore -lruntimeobject -lole32 -loleaut32 -lgdi32 -lshell32 -ladvapi32 -luser32
exit $LASTEXITCODE
