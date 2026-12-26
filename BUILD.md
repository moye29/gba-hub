# 构建与许可

## GBA Hub

以 [.github/workflows/build.yml](.github/workflows/build.yml) 为准。使用 Node.js 生成边框，Python 3、Pillow 和 fontTools 生成字形，再用 BlocksDS 编译。主机测试只能在空的临时目录运行。v0.8 的 GBAHub.nds 来自提交 74b457ef3a9abbcd54da1e5b7773f29975a7bf7b，SHA-256 为 `fed1da2bac2dda2138a8b7d413fff6a96e381cbc667ac027ebaf50c23178bff8`。

## 可选的配套大厅

独立编译，只用于升级已有大厅。程序依赖机身已有的 _gba/hall/font.bin、art.bin、catalog.tsv 和 roms/gba 目录。Hub 本身不依赖这些资源。

1. 获取 [NTR_Forwarder SD-30 完整源代码](https://github.com/RocketRobz/NTR_Forwarder/archive/7f69da9f6953313af3a316d891bca455aa6fb1bd.zip)。在 devkitARM 环境进入 SD_Card/sd，运行 `make bootloader`。将 data/load.bin 复制到本仓库 hall/loader.bin。对应 [加载器源码](https://github.com/RocketRobz/NTR_Forwarder/tree/7f69da9f6953313af3a316d891bca455aa6fb1bd/SD_Card/sd/bootloader)。
2. 从仓库根目录运行 `sh hall/build.sh`。Hub 返回时校验加载器的长度与 CRC。不同工具链生成的加载器可能不一致，请同时核对 source/return.h 和 hall/hall.c。配套文件 loader.bin 的 SHA-256 为 `ba46dcffb67cf9f4b1b3f09048d2432a63d1c809a5c04da0927b4c2d8ad63eb6`。
3. 已验证的 hall.nds SHA-256 为 `6086fb350b8eb6ebef2f082e396f39a5e2e879ec55e770a56379378c7b66846d`。

## 许可与致谢

GBA Hub 和配套大厅程序按 GNU GPL v2 或更高版本分发，详见 [COPYING](COPYING)。不提供担保。SD 启动和返回逻辑改编自 [nds_loader_arm9](https://github.com/RocketRobz/NTR_Forwarder/blob/7f69da9f6953313af3a316d891bca455aa6fb1bd/SD_Card/sd/arm9/source/nds_loader_arm9.c)，Copyright (C) 2005–2010 Michael “Chishm” Chisholm 和 Dave “WinterMute” Murphy。感谢 RocketRobz 和 NTR_Forwarder 贡献者。0.8 增加了基于启动参数的大厅往返和列表恢复。

Fusion Pixel Font 字形按 [SIL OFL 1.1](LICENSE-OFL.txt) 分发。BlocksDS Makefile 保留原有 CC0-1.0 声明。项目独立开发，与任天堂及相关运行器项目无隶属关系。
