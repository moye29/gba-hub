# GBA Hub · Pearl 0.1

在 GitHub Actions 下载对应提交的构建产物。将 GBAHub.nds 放在运行 GBARunner3 的同一张卡。首次测试用备份卡，确认 /_gba/GBARunner3.json 的 borderImage 已为 default。方向键预览，按两次 A 保存，B 取消或尝试退出。返回原菜单取决于启动器。界面暂用英文。
原边框首次保存为 /_gba/hub-old.bmp。手动恢复时先备份当前 border.bmp，再把 hub-old.bmp 改回 border.bmp。发现 hub-new.tmp 时先检查文件，勿直接覆盖备份。本版只切换边框，不写游戏、存档或配置。开发恢复读 RESUME.md。
