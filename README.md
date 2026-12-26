# GBA Hub · Pearl 0.8

在 Nintendo DSi 或 DSpico 上管理 GBARunner2 / 3 的显示、色彩和边框，支持切换默认运行器。中文界面，按键操作。两张卡可以使用同一个程序，各自保存设置。

**[下载 v0.8](https://github.com/moye29/gba-hub/releases/tag/v0.8)** · [版本说明](CHANGELOG.md) · [构建和第三方代码](BUILD.md)

## 安装

先备份已有程序、`_gba`、`_pico/settings.json` 和游戏存档。下载 Release 附件中的程序包，解压后按下表复制。不需要替换 BOOT.NDS 或 _picoboot.nds。

| 使用环境 | 复制到对应卡根目录 |
| --- | --- |
| DSpico | DSpico 文件夹中的 GBAHub.nds |
| 机身 SD，使用 TWiLight Menu++ | DSi 文件夹中的 GBAHub.nds |
| 机身已有配套 GBA 大厅 | 另外更新 DSi/_gba/hall/hall.nds，保留原有字体、目录和封面数据 |

大厅程序仅用于升级已有的配套大厅。普通用户只需 GBAHub.nds。请自行准备运行器与已有配置，包内不含 ROM、BIOS、存档或完整系统。只管理启动所在的卡，无法判断来源时停止写入。

## 0.8 升级

两卡根目录各用同一份 GBAHub.nds，机身另需更新 /_gba/hall/hall.nds。配套大厅通过单次启动参数传递列表与位置，B 松开后直接回大厅。其他入口沿用启动菜单自身的退出程序。旧大厅没有来源参数。配套大厅不可用时再按 B 尝试默认退出。管理页 B 返回设置。
Obsidian 替代 Silver，默认预览近黑底与 1 px 深灰内框。已应用的边框需在统一模式下明确按 A 才替换。隐藏 Obsidian 后预览首个可见项。

## 切换内核

在「运行内核」行左右选择，按 A 保存。上下移走会取消未确认的内核选择。保存后重新打开游戏菜单。原来的 X 页已合并进主界面。无法识别启动关联时只编辑配置。

| 启动来源 | 切换方式 |
| --- | --- |
| DSpico 的 Pico Launcher | 修改 fat:/_pico/settings.json 中 fileAssociations.gba.appPath。可选 /_gba/GBARunner3.nds 和 /_nds/GBARunner2_arm9dldi_ds.nds、/_nds/GBARunner2_arm7dldi_ds.nds。 |
| 机身 TWiLight Menu++ 27.25.1 默认 GBA 规则 | Runner2 保留 sd:/_nds/GBARunner2_arm7dldi_dsi.nds。Runner3 在 sd:/_nds/TWiLightMenu/emulators/ 目录切换 GBARunner3.nds 和 GBARunner3.nds.hub-off。两者同时存在时拒绝覆盖。 |
| 适配后的机身游戏大厅 | Y 或点 Y Hub 启动根目录 GBAHub.nds。大厅与 TWiLight 共用 Runner3 文件状态。旧版大厅可能固定使用 Runner2，单独更新 Hub 不会升级大厅。 |

请自行准备兼容的运行器及配置。机身启用 Runner3 需要 _gba/bios.bin（16 KiB）。Hub 只检查文件结构和大小，无法保证运行效果。更改过 config.gba.ini 的机身、其他启动器和 R4 尚未验证。先用无重要进度的游戏测试两个入口，尚未验证跨内核存档互通。

## 自定义边框管理（GBARunner3）

- 在有效的 GBARunner3 配置下移到“选择边框”，按 Y 打开管理页，会在这张卡创建 /_gba/skins/。也可在电脑手动创建。用方向键左右查看全部边框，包括已隐藏的内置款。B 返回普通列表。
- 将任意数量不超过 64 张的自定义图片放在上述文件夹顶层，重开 Hub 自动扫描。不要热拔卡。推荐 1 到 16 个英文字符、数字或短横线的名字，如 Mint.bmp。中文或较长文件名显示为 Custom-序号，文件名总长度需小于 128 字节。以点开头的文件忽略。
- 格式为标准 256×192、8 位索引色、256 色调色板、无压缩、正高度的 Windows BMP，40 字节 DIB 头，像素偏移 1078，总大小 50230 字节。应用时正中 240×160 置为索引 0，保留原文件。格式错误时拒绝应用。
- 管理页按 A 后再次按 A 永久删除所选自定义 BMP，B 取消。内置款可隐藏和恢复，隐藏标记在 skins 顶层。旧版本的 trash 目录不读取、不修改，原隐藏的内置款升级后会重新显示。删除候选图不会改变已应用的 /_gba/border.bmp。按游戏边框文件夹 /_gba/borders/ 不受影响。
- 设置页单次 A 应用。边框模式需先保存为统一。预览是当前选择，重开 Hub 从首个可见项开始。

## 中文双屏界面

压缩包内 Preview.png 左列为设置，右列为边框管理。内置 Fusion Pixel Font 12px 简体中文界面字形，授权见 LICENSE-OFL.txt。上屏深色区域为游戏占位，文字不写入边框。方向键操作，不支持触控。
首次打开检查中文字形、上下屏方向及选项是否完整，再进行写入。色彩选项和跳过开机动画由相应 Runner 读取。

## 按键

- 上下选行，左右或 L/R 改当前值。A 单次确认单项写入，换行会放弃尚未确认的修改。B 取消或尝试退出，能否免重启返回取决于启动菜单。
- Screen 设置 top 或 bottom，Runner2 对应 useBottomScreen。Color 对应色彩校正：GB Micro (OXY-001)、初代 GBA (AGB-001)、亮屏 GBA SP (AGS-101)，Runner2 为开关。Skip intro 只控制 GBA BIOS 标志，不控制 GBARunner3 自己的启动 Logo。单游戏配置可能覆盖全局。
- Runner3 在 Border 选 default 后保存，再到 BMP 选图并保存。none 关闭，game 使用已安装的游戏专属图。Runner2 仅开关已有 frame，不直接使用 BMP。
- 只支持已有的 /_gba/GBARunner3.json 与 /_gba/gbarunner2.ini 常见结构。未识别格式或缺少字段时不创建配置。Runner3 支持 runSettings 和 displaySettings 两组简单字段，Runner2 支持emulation 节及其后的可选 input 节（保留按键映射）。下屏显示中文，橙点代表当前行有未保存改动。上屏始终演示候选边框，不读取现有自定义图片。实际显示取决于运行器与边框模式。

## 恢复

写入前请备份。每个已存在的目标文件首次替换时原件保留在同名 .hub-bak，后续保存不覆盖它。若发现 .hub-prev 或 .hub-new，停止写入，在电脑上复制整个 _gba 后再处理。若原名已丢失，可优先把 .hub-prev 副本复制回原名，否则使用 .hub-bak 副本。先核实配置可读再移走残留文件。旧版 C1 的 hub-old.bmp 需单独保留。
Hub 不改写游戏和存档。0.8 已在 DSi 机身与 DSpico 环境实机验证。不同启动器的退出行为可能有差异，写入时请勿断电。


