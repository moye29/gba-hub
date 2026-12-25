# GBA Hub 开发断点

目标为 moye29/gba-hub 私有仓库，通过 GitHub Actions 编译，不在 Windows 安装 SDK。
恢复时先看 git status、git log -3、本文件和远端最近一次构建。先确认远端仓库为 private。
每个可验证阶段更新本文件并提交，记录最后一次成功构建及尚未验证的功能。中断的构建从同一提交重跑。禁止提交用户配置、ROM、BIOS、存档。

C0 已记录需求。C1 计划实现 Pearl 系列实机预览、GBARunner3 边框应用与备份。尚未编译。
C2 安全编辑两代配置，屏幕、色彩、开机动画，分别适配 Runner2 帧格式和 Runner3 BMP。
C3 切换 Runner2/3，优先 DSpico，另测 R4、主机 SD 的 TWiLight Menu++。逐个验证退出和游戏路径传递。
C4 中文界面、单游戏设置、存档保护。同步另行评估。
已知 Pico Launcher 的 gba.appPath 指向 /_gba/GBARunner3.nds，borderImage 为 default。三张卡独立。禁止仅靠 ini 文件推断运行器已安装。
C1 源码已写入。五款素材通过 node tools/assets.cjs。云端构建查看 Actions 最新完整提交，实机未测。优先用测试卡检查文件写入路径及退出。
