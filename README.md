# GBA Hub · Pearl 0.2

GitHub Actions 中下载对应提交的构建产物，解压后将 GBAHub.nds 放在测试卡。首次验证用备份卡。无需替换 _picoboot.nds 或 BOOT.NDS。

## 按键

- 上下选行，左右或 L/R 改当前值。A 两次确认单项写入，换行会放弃尚未确认的修改。B 取消或尝试退出，能否免重启返回取决于启动菜单。
- Card 选择 fat:/（烧录卡）或 sd:/（主机卡），仅显示当前环境有权限读取的设置。Edit 只选择编辑对象，不会改实际启动关联。
- Screen 设置 top 或 bottom，Runner2 对应 useBottomScreen。Color 对应色彩校正，Runner2 为布尔值。Skip intro 为 true 表示跳过动画。
- Runner3 在 Border 选 default 后保存，再到 BMP 选图并保存。none 关闭，game 使用已安装的游戏专属图。Runner2 仅开关已有 frame，不直接使用 BMP。
- 只支持已有的 /_gba/GBARunner3.json 与 /_gba/gbarunner2.ini 常见结构。未识别格式或缺少字段时不创建配置。Runner3 支持 runSettings 和 displaySettings 两组简单字段，Runner2 支持单个 emulation 节。界面暂为英文。

## 恢复

写入前请备份。每个已存在的目标文件首次替换时原件保留在同名 .hub-bak，后续保存不覆盖它。若发现 .hub-prev 或 .hub-new，停止写入，在电脑上复制整个 _gba 后再处理。若原名已丢失，可优先把 .hub-prev 副本复制回原名，否则使用 .hub-bak 副本。先核实配置可读再移走残留文件。旧版 C1 的 hub-old.bmp 需单独保留。
程序不写游戏、存档或启动器。尚未验证真机卷标、FAT 断电恢复或菜单返回。开发恢复见 RESUME.md。
