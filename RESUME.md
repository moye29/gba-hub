# GBA Hub 开发断点

目标为 moye29/gba-hub 仓库，通过 GitHub Actions 编译，不在 Windows 安装 SDK。
恢复时先看 git status、git log -3、本文件和远端最近一次构建。只提交可公开的源码和说明。
每个可验证阶段更新本文件并提交，记录最后一次成功构建及尚未验证的功能。中断的构建从同一提交重跑。禁止提交用户配置、ROM、BIOS、存档。

C0 已记录需求。C1 计划实现 Pearl 系列实机预览、GBARunner3 边框应用与备份。尚未编译。
C2 安全编辑两代配置，屏幕、色彩、开机动画，分别适配 Runner2 帧格式和 Runner3 BMP。
C3 切换 Runner2/3，优先 DSpico，另测 R4、主机 SD 的 TWiLight Menu++。逐个验证退出和游戏路径传递。
C4 中文界面、单游戏设置、存档保护。同步另行评估。
已知 Pico Launcher 的 gba.appPath 指向 /_gba/GBARunner3.nds，borderImage 为 default。三张卡独立。禁止仅靠 ini 文件推断运行器已安装。
C1 源码已写入。五款素材通过 node tools/assets.cjs。云端构建查看 Actions 最新完整提交，实机未测。优先用测试卡检查文件写入路径及退出。

## C1 已通过云端编译
GitHub main 上 eb835fef11a11052db3e2210afca41e43bf5dda6 为首个成功构建。
https://github.com/moye29/gba-hub/actions/runs/51819717502
产物 17862131498，含 GBAHub.nds、SHA256SUMS 和 REVISION。若过期可在 Actions 手动执行 GBA Hub，或对该构建重跑。仓库内构建镜像已按摘要固定。此处记录的是开发进度，编译中断重跑整个任务。
本地 Windows 目录与 GitHub 通过连接器同步，Git 历史独立。以远端为准，先核实 main 和本地未提交改动，不要强推。
下一步 C2。先验证 C1 在备份卡预览、应用、再次切换、备份完整性和 B 返回。继续开发前增加文件操作测试，处理电源中断与多个存储卷。现版以默认卷为准，不要在同时挂载两张卡时试写。原卡模式不为 default 时只写 BMP 不会改变模式。未验证任何实机。

## C2 · 0.2 已通过编译，下一阶段 C3
远端 c363e84ec26a10eff4355e9b1acbfef48ec9a095，构建 https://github.com/moye29/gba-hub/actions/runs/51820143135 ，产物 17862445836。
运行 node tools/assets.cjs、C11 主机测试 tools/test.c、BlocksDS 构建均通过。模板查找可选资源目录提示不影响产物。未实机验证。当前优先读此段和 README.md，旧版默认卷方式已经改成显式选 fat:/ 与 sd:/。持久化仅单字段。Runner2 仅切换现有 frame，不写自定义 bin。
C3 需验证实际 Runner2 可执行文件路径、启动器传参，Edit 只切换编辑的配置，禁止误认为已切换默认运行器。先做独立探测与测试，缺失时禁止切换。DSpico 实机需验证 B 返回、卷选择和启动后实际读到的配置。其他环境分别测。

## C3 · 0.3 已完成 DSpico 关联切换，待合并实测
远端 5b054b0444fc47b24c7c8e71221b2a35290f922a，https://github.com/moye29/gba-hub/actions/runs/51828206770 ，产物 17864417982。仅测试最新包，不单测 v0.2。README.md 有步骤。云端素材、读写、关联往返、错误保护测试与编译成功。两张卡仅读取，未安装。Pico 卡检查过 3 个候选的代码段，另一张只找到 Runner3。默认切换仅 Pico，X 入口。未实测 Runner2 参数处理、返回菜单或存档互通。
下一步 C4 中文 Pearl 界面，保留 X 独立菜单。后续验证 R4 和主机入口、按游戏选择以及 Runner2 专属边框。提交前核对远端与本地差异，保留远端其他变更。


## C4 · 0.4 中文 Pearl 合并测试版
构建 c100b3b0d183b97e28126db9660fc15e0f2ec7e9 https://github.com/moye29/gba-hub/actions/runs/51829873932 产物 17866041661。五款素材、配置与切换回归、中文字形和布局、NDS 编译通过。已检查生成的 Preview.png。通过 tools/font.py 从固定的 Fusion Pixel Font 版本生成所需字形。不要提交生成的头文件。仅按键，无触控。未写用户卡。
下一阶段先读 README.md 进行一次合并实测。等待用户反馈上屏预览、下屏中文、卡槽读写、退出、Pico 重启后 Runner2 参数接收与切回情况。下阶段适配 R4 和 TM，注意不能凭配置判断程序存在。按需完善 Runner2 边框、存档保护。历史记录以本节为准。


## C4 · v0.5 实机反馈修订
v0.4 DSpico 实测边框与上下屏生效、B 退出有瞬间花屏。v0.5 改为单次 A 保存（包含默认运行器），色彩校正加屏幕类型和说明；跳过动画明确只指 GBA BIOS，Runner3 Logo 是独立程序启动画面，未改 Runner3 本体。B 退出前清屏缓解花屏，需再次实测。云构建以最新提交的成功 Actions 产物为准，尚待验证。后续如要去掉 Runner3 Logo，单独研究运行器源代码构建。不上传用户 ROM/BIOS/存档。

## v0.5.1 · 11 款边框
基于用户指定 v0.5，成功构建 43538abfc9601bf91c7b9ebf30e2535e4a5f223c，https://github.com/moye29/gba-hub/actions/runs/51835991811/artifacts/17867978300 。保留单次 A、色彩说明、退出清屏。增加 06–11 Studio 系列和序号，包内附 Borders.png。素材校验、配置与 Pico 回归、双屏预览和 NDS 编译通过。未写卡，待实测 05→06、11→01 循环及保存。保留字体许可文件。
## v0.6 · 自定义边框
构建 c24376c0e308ff0af847ee287f13818317e8e26b，https://github.com/moye29/gba-hub/actions/runs/51909214775/artifacts/17896801563 。Y 管理，选定卡的 /_gba/skins/，内置隐藏标记、自定义移入 trash、恢复、同名保护、无可见项、格式检查和多卡隔离已通过云端模拟测试。预览与编译通过。未动用户卡，实机待测。具体操作和格式见 README。后续可增加桌面转换工具、更多格式和当前边框识别。

## v0.6.1 取消回收站
构建 2d1f51c43f804847bcc9f470b1db9e63a02ffbbb https://github.com/moye29/gba-hub/actions/runs/51909683738/artifacts/17896708816 。管理页确认后自定义 BMP 直接永久删除，内置款在 skins 顶层用隐藏标记，旧 trash 不读不改。已通过模拟测试和编译，未实机测试。

## Pearl 0.7 双卡
构建 26ac545ef944d433f2b863564d87789d7fd85fa0 https://github.com/moye29/gba-hub/actions/runs/51930992272/artifacts/17905701319 。Hub SHA256 1f52465ef425fc0f1f147e260034514c6473600715d60942c25a4a997a36359d。主机模拟测试、预览和云编译通过。已部署两卡并回读。机身 Runner2、Pico Runner3，保持原关联。未实机验收。
大厅为单独的本地配套工程，工作区 work/hall.c、embed.s、loader.bin 和 build-hall.ps1，从工作区根目录构建。原件与配置备份在 backup-v070。请勿提交卡片数据或 loader。原大厅 SHA256 前缀 6BB3025F，新版 F5873060。下一步用大厅 Y 打开 Hub，机身 2→3→2，分别检查大厅直接传参、TWiLight 选择、按键、上下屏与边框。DSpico 独立测试 ARM9/ARM7 并恢复 3。若机身切回失败，在电脑将 emulators/GBARunner3.nds 改回 GBARunner3.nds.hub-off（不要覆盖同名文件），必要时从备份还原大厅和两个 Hub 入口至升级前状态。

## 0.8 来源返回和 Obsidian
0.7 实机确认机身切换、边框生效。0.8 云构建 74b457ef3a9abbcd54da1e5b7773f29975a7bf7b，Actions 52004577028。安装必须用完整双卡包，云产物仅含 Hub。配套大厅位于工作区 work/hall.c，旧版 work/hall-v07.c。大厅 SHA256 前缀 6086FB35，Hub FED1DA2B。工作区 outputs/GBAHub-0.8-DualCard.zip 已解包校验。未写卡，等待实机统一回归。配套大厅必须保留 SD-30 加载器，CRC 校验用于匹配版本。测试清单见包内 README.txt。

## v0.8 发布
用户已确认 0.8 实机验证通过。公开分发使用已验证的程序，构建与配套大厅说明见 BUILD.md。不要将卡片数据或个人信息加入仓库。
