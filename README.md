# Apple Music Tray · Portable

## 点 ×，音乐继续播放

在 Windows 11 上用官方 Apple Music 听歌时，点主窗口右上角的 **×** 或 **最小化**，窗口就会从任务栏收进系统托盘。两项默认开启。想换歌？把鼠标移到红色音符上就行。

**[下载 Windows x64 单文件版](https://github.com/863056768/AppleMusicTray/releases/latest/download/AppleMusicTray-Portable.exe)** · [版本记录](https://github.com/863056768/AppleMusicTray/releases) · [English](#english)

### 不用打开主窗口，也能控制播放

- **悬停看歌，直接切歌。** 封面、曲名和进度随手可见，上一首、暂停、下一首都在卡片里。
- **想把播放器留在桌面？** 点卡片右侧的窗口按钮，打开 Apple Music 原生迷你播放器，还能让它保持置顶。
- **双击音符，回到资料库。** 再双击一次就能收起窗口。要真正退出，右键选择「退出 Apple Music」。
- **单个 EXE，免安装。** 菜单跟随系统语言，支持九种语言。右键即可检查更新，验证签名并经你确认后原位升级。

## 快速上手

1. 安装 Microsoft Store 版 Apple Music。将下载的 `AppleMusicTray-Portable.exe` 放在当前用户可写的固定目录，直接运行。助手会尝试启动 Apple Music。
2. 在任务栏通知区域找到红色音符。看不到时展开隐藏图标。**双击**切换主窗口显示和隐藏，**右键**打开设置。
3. 播放一首歌，点主窗口的 **×**，再双击托盘音符恢复窗口。想让 × 按原来的方式退出？右键取消「点击关闭按钮时收进托盘」。升级会保留你明确关闭过的设置。

## 两种迷你播放器

| 功能 | 怎么用 |
| --- | --- |
| 托盘悬浮播放器 | 鼠标停在音符上约半秒，查看封面、歌名、歌手和进度。可切换上一首、播放或暂停、下一首。移开鼠标后自动收起。 |
| Apple Music 原生迷你播放器 | 点悬浮卡片最右侧的窗口按钮，或在 Apple Music 中按 `Ctrl+Shift+M`。可单独设置置顶。 |

只想用原生播放器？取消「悬停显示托盘播放器」即可。两个播放器的显示设置互相独立。

## 右键菜单

| 选项 | 初始状态 | 作用 |
| --- | --- | --- |
| 显示 / 隐藏 Apple Music | — | 手动恢复或收起主窗口 |
| 最小化到托盘 | 开 | 最小化后隐藏任务栏窗口。此项只在本次运行期间生效 |
| 点击关闭按钮时收进托盘 | 开 | 鼠标左键点击主窗口 × 时尝试隐藏窗口，保留播放 |
| 开机自启 | 关 | 当前用户登录 Windows 时启动助手 |
| 悬停显示托盘播放器 | 开 | 控制音符上方的悬浮卡片 |
| Apple Music 迷你播放器置顶 | 开 | 让原生迷你播放器保持在其他窗口上方 |
| 启动时检查更新 | 关 | 启动助手时检查新版本，有更新才提示 |
| 检查更新 | — | 查看当前构建号，手动检查并确认升级 |
| 仅退出托盘助手 | — | 恢复隐藏的主窗口，保留 Apple Music |
| 退出 Apple Music | — | 请求关闭 Apple Music 并退出助手 |

菜单和提示跟随 Windows 显示语言，支持简体中文、繁體中文、English、日本語、한국어、Deutsch、Français、Español、Português。其他语言使用英文。

## 常见问题

**为什么点 × 仍然会退出？** 先确认菜单已勾选对应选项。开启后助手使用 Windows 低级鼠标钩子，在主窗口上判断按下和松开的位置是否均为关闭按钮。自绘标题栏或窗口无响应可能导致识别失败。此时可用最小化或双击托盘图标。该选项不拦截 Alt+F4、任务栏关闭命令或原生迷你播放器的 ×。关闭选项时助手会卸载钩子。

**检查更新会做什么？** 助手将本仓库最新 Release 的 EXE 下载到内存，验证内嵌的 RSA-PSS/SHA-256 签名和构建号。确认后才在原目录替换并重启助手。若新进程未能初始化，会尝试回滚。异常中断时可检查同目录的 `.old` 备份。项目签名只用于自更新验证，不是 Windows Authenticode 签名。#1 和 #2 用户需手动替换一次。

**设置在哪里？如何移除？** 偏好保存在 `HKCU\Software\AppleMusicTray`，开机自启使用当前用户的 Run 项。移动文件前先取消开机自启。移除时取消自启，选择「仅退出托盘助手」并删除 EXE 即可。注册表偏好会保留。

## English

[Download the standalone Windows x64 EXE](https://github.com/863056768/AppleMusicTray/releases/latest/download/AppleMusicTray-Portable.exe) and run it from a writable folder. Requires the Microsoft Store version of Apple Music on Windows 11. The helper tries to launch Apple Music on startup.

- **Double-click** the tray note to hide or restore the main window. **Right-click** for settings. **Click × and keep listening.** Both close and minimize send the main window to the tray by default. If you previously turned off **Close button to tray**, your choice is preserved. This optional mouse hook relies on title-bar hit testing and does not intercept Alt+F4.
- **Hover** for artwork, progress and playback controls. The rightmost button opens Apple Music’s native MiniPlayer. Disable **Tray player on hover** to keep only the native player. Its always-on-top setting is independent.
- **Check for updates** downloads the latest EXE into memory and verifies its embedded project signature. Confirm to replace and restart the helper. Startup checks are opt-in. Builds #1 and #2 need one manual replacement.
- **Exit tray helper only** leaves Apple Music running. Disable **Start with Windows** before moving or deleting the EXE. Preferences remain in HKCU.

## Maintenance

[GitHub Actions](https://github.com/863056768/AppleMusicTray/actions/workflows/portable.yml) builds, signs, tests and publishes one EXE on pushes to `portable`. Update [release notes](source/ReleaseNotes.txt) before publishing (512 UTF-8 bytes maximum). Use `[skip ci]` for documentation-only commits. Keep the Actions secret `TRAY_SIGNING_KEY` paired with [the embedded public key](source/ReleaseKey.h). Key rotation requires a migration for existing clients.

Based on [DanDingMao/AppleMusicTray](https://github.com/DanDingMao/AppleMusicTray). Independent, unofficial companion. Apple Music and related marks belong to their respective owners. The upstream project has not specified an open-source license.
