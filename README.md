# GBA Hub · Pearl 0.6

内置 06 Porcelain、07 Graphite、08 Champagne、09 Midnight、10 Classic、11 Walnut。原五款和快捷键不变。只需替换 GBAHub.nds，无需复制图片。选择 GBARunner3，将边框模式设置为统一并按 A 保存，在选择边框行左右切换，按一次 A 写入。序号表示预览位置，不代表已加载的卡上图片。

GitHub Actions 中下载对应提交的构建产物，解压后将 GBAHub.nds 放在测试卡。首次验证用备份卡。无需替换 _picoboot.nds 或 BOOT.NDS。

## 自定义边框管理（GBARunner3）

- 在有效的 GBARunner3 配置下移到“选择边框”，按 Y 打开管理页，会在这张卡创建 /_gba/skins/。也可在电脑手动创建。用方向键左右查看全部边框，包括已隐藏和回收站图片。B 返回普通列表。
- 将任意数量不超过 64 张（含回收站）的自定义图片放在上述文件夹顶层，重开 Hub 自动扫描。不要热拔卡。推荐 1 到 16 个英文字符、数字或短横线的名字，如 Mint.bmp。中文或较长文件名显示为 Custom-序号，文件名总长度需小于 128 字节。以点开头的文件忽略。
- 格式为标准 256×192、8 位索引色、256 色调色板、无压缩、正高度的 Windows BMP，40 字节 DIB 头，像素偏移 1078，总大小 50230 字节。应用时正中 240×160 置为索引 0，保留原文件。格式错误时拒绝应用。
- 管理页按 A 两次可将自定义图片移至 skins/trash/ 或隐藏内置款。按 A 可恢复。不会覆盖同名文件。可用电脑清理回收站中的 BMP 永久释放空间，保留 .hide 标记。删除候选图不会改变已应用的 /_gba/border.bmp。按游戏边框文件夹 /_gba/borders/ 不受影响。
- 设置页单次 A 应用。边框模式需先保存为统一。预览是当前选择，重开 Hub 从首个可见项开始。

## 中文双屏界面

压缩包内 Preview.png 左列为设置，右列为边框管理。内置 Fusion Pixel Font 12px 简体中文界面字形，授权见 LICENSE-OFL.txt。上屏深色区域为游戏占位，文字不写入边框。方向键操作，不支持触控。
首次打开检查中文字形、上下屏方向及选项是否完整，再进行写入。色彩选项和跳过开机动画由相应 Runner 读取。

## 一次性实机测试

只需最新 GBAHub.nds。测试前复制 _pico/settings.json、_gba 和要试的游戏存档到电脑。使用一款无重要进度的游戏。
1. 在 Pico Launcher 启动 GBAHub.nds，选烧录卡和编辑配置 GBARunner3，将显示屏幕设为下屏，按一次 A。跳过动画与色彩同理。边框模式保存为统一后，在选择边框行选 Pearl 并保存。退出重进确认。
2. 在 Pico Launcher 打开测试游戏检查上下屏与边框。回 Hub 按 X，核对当前运行器和文件状态。选 Runner2 ARM9，按两次 A。B 回主页面，B 退出。重新启动 Pico Launcher 再打开同一游戏。若退出不被支持，等写入完成后关机重开。
3. 若 Runner2 显示文件选择器，请记录能否手动选游戏。若黑屏，重启后用同一工具切回 Runner3，或另试 ARM7。最后恢复 Runner3，并核对其他模拟器关联未变。Runner2/3 存档互通性未验证。
4. 若无法进入工具，先备份卡上现状，将最初的 settings.json 复制回 _pico。工具首次修改的备份是 _pico/settings.json.hub-bak。直接恢复整份可能覆盖后续修改，优先在工具中只切回 Runner3。

## 默认启动关联

仅 fat:/ 上按 X 修改 Pico Launcher 的 fileAssociations.gba.appPath。支持 /_gba/GBARunner3.nds 和 /_nds/GBARunner2_arm9dldi_ds.nds、/_nds/GBARunner2_arm7dldi_ds.nds。保留可选 fat: 前缀。只支持已知路径与简单 JSON，不创建新关联。found 表示文件存在且两个处理器的代码段在文件范围内，不保证能运行。不会安装运行器。R4 Wood 和主机 TWiLight 暂不切换默认运行器。

## 按键

- 上下选行，左右或 L/R 改当前值。A 单次确认单项写入，换行会放弃尚未确认的修改。B 取消或尝试退出，能否免重启返回取决于启动菜单。
- Card 选择 fat:/（烧录卡）或 sd:/（主机卡），仅显示当前环境有权限读取的设置。Edit 只选择编辑对象，不会改实际启动关联。
- Screen 设置 top 或 bottom，Runner2 对应 useBottomScreen。Color 对应色彩校正：GB Micro (OXY-001)、初代 GBA (AGB-001)、亮屏 GBA SP (AGS-101)，Runner2 为开关。Skip intro 只控制 GBA BIOS 标志，不控制 GBARunner3 自己的启动 Logo。单游戏配置可能覆盖全局。
- Runner3 在 Border 选 default 后保存，再到 BMP 选图并保存。none 关闭，game 使用已安装的游戏专属图。Runner2 仅开关已有 frame，不直接使用 BMP。
- 只支持已有的 /_gba/GBARunner3.json 与 /_gba/gbarunner2.ini 常见结构。未识别格式或缺少字段时不创建配置。Runner3 支持 runSettings 和 displaySettings 两组简单字段，Runner2 支持单个 emulation 节。下屏显示中文，橙点代表当前行有未保存改动。上屏始终演示候选边框，不读取现有自定义图片。实际显示取决于运行器与边框模式。

## 恢复

写入前请备份。每个已存在的目标文件首次替换时原件保留在同名 .hub-bak，后续保存不覆盖它。若发现 .hub-prev 或 .hub-new，停止写入，在电脑上复制整个 _gba 后再处理。若原名已丢失，可优先把 .hub-prev 副本复制回原名，否则使用 .hub-bak 副本。先核实配置可读再移走残留文件。旧版 C1 的 hub-old.bmp 需单独保留。
程序不写游戏、存档或启动器本体。v0.4 实机确认 DSpico 边框及上下屏生效；B 返回出现瞬时花屏，v0.5 退出前清屏待验证。FAT 断电恢复仍未验证。开发恢复见 RESUME.md。


