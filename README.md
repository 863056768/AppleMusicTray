# Apple Music Tray · Portable

[下载 Windows x64 单文件版 / Download for Windows x64](https://github.com/863056768/AppleMusicTray/releases/latest/download/AppleMusicTray-Portable.exe) · [Releases](https://github.com/863056768/AppleMusicTray/releases)

将 EXE 保存到有写入权限的独立目录后直接运行。旧版 #1 和 #2 请先选择「仅退出托盘助手」，再手动替换一次。自 #3 起，右键「检查更新」会在内存中下载最新文件并验证签名，确认后原位替换。启动时检查默认关闭。设置保存在当前用户的注册表中。移动文件前请先关闭开机自启。

Run the EXE from a writable folder. For builds #1 and #2, exit the helper and replace it manually once. From #3, right-click to check for updates. The helper downloads the latest EXE into memory and verifies its embedded RSA-PSS/SHA-256 signature before asking to restart. Startup checks are optional and off by default. Settings use HKCU. Disable automatic startup before moving the file.

The updater temporarily keeps the running EXE as a backup. It tries to restore the previous file if the new process fails to initialize. If interrupted, check the folder for a backup ending in .old. The update signature is specific to this project and does not serve as Windows Authenticode.

## Maintenance

Push to portable to build, sign, test and publish with GitHub Actions. Edit source/ReleaseNotes.txt before release (up to 512 UTF-8 bytes). Keep TRAY_SIGNING_KEY paired with source/ReleaseKey.h. Changing that key requires a migration for existing clients.

Based on [DanDingMao/AppleMusicTray](https://github.com/DanDingMao/AppleMusicTray). Independent, unofficial companion. Apple Music and related marks belong to their respective owners. The upstream project has not specified an open-source license.
