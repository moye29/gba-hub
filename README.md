# GBA Hub — Pearl / 0.8 边框版

Nintendo DSi / DSpico 的 GBA 设置工具：在掌机上切换现有 GBARunner2、GBARunner3，管理显示、色彩和边框。无需修改固件或迁移存档。

## 下载与安装

[GitHub Releases](https://github.com/moye29/gba-hub/releases)

1. 备份卡上的 GBAHub.nds、配置与存档。
2. 将发布包中的 GBAHub.nds 放到已有 DSpico 或机身 SD 的对应目录。首次安装请先按 [BUILD.md](BUILD.md) 准备兼容的运行器和相关配置。
3. 打开 Hub，选中设置后按 A 保存。B 返回；边框页可直接预览和应用。无需更换 _picoboot.nds、BOOT.NDS 或 BIOS。

## 0.8 边框更新

- 13 款预置边框按色系排列，新增纯黑 Black 和纯白 White；默认仍为 Obsidian，已有 Ink 等原选择不变。
- 保留 GBARunner2/3 切换、中文界面及退出烧录卡显示修复。
- 不修改 Runner3 核心或当前存档路径。现阶段不提供合盖暂停或等比缩放选项。
- 自定义 256×192、8bpp BMP 边框的中央 240×160 区域必须是透明索引 0，不能覆盖游戏画面。

![预置边框预览（渲染示意，非实机照片）](docs/borders.png)

## 构建

[完整 0.8 操作说明](docs/usage-0.8.md)（新增边框以本文为准）。参考 [BUILD.md](BUILD.md) 和 `.github/workflows/build.yml`。在仓库根目录执行 `node tools/assets.cjs` 生成预置边框与图标，`python3 tools/font.py` 生成字体（依赖 Pillow 和 fontTools）；然后使用 BlocksDS 工具链 `make`。Windows 的本地构建脚本和离线回归资料也包含在发布源包内。

目标：不用任何私人存档、ROM、BIOS、账号或设备文件即可编译这个工具。运行需要已配置的兼容 GBARunner；本项目不提供游戏镜像、BIOS 或原厂固件。

## 许可证与素材

项目代码沿用仓库 [GPL 许可证](COPYING)。预置边框由本项目生成、可随源码复现；字体来自 [Fusion Pixel Font](https://github.com/TakWolf/fusion-pixel-font)，见 [OFL](LICENSE-OFL.txt)。Nintendo、GBARunner 和 DSpico 为各自项目或权利人的名称，本工具为非官方 homebrew。
