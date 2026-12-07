# BBK9288S SDK

9288S 原版下载应用接口的私有整理版，提供固定版本的 Windows 原生 ABI LLVM、freestanding CRT、GUI/文件系统/ROS33 接口封装、D300 打包校验与最小示例。当前版本 **v0.1.0-alpha.1**。

## 快速开始

从本仓库 [Releases](../../releases) 下载 SDK 源码包和 `Hello9288S.exe`；这是设备上的 **D300 下载应用**，不是 Windows 程序。原版 9288S 可按现有下载应用的安装方式放入 `A:\娱乐\Hello9288S.exe`，在“娱乐”中启动，显示提示框，确认后返回。此安装与界面流程尚待完整模拟器/真机验收；听说王 600 的分类和标记不同，不能仅凭此示例声称兼容。

Windows 开发环境需要 Python 3.11+、Git、GitHub CLI，且 `gh auth login` 登录账号有本私有仓库读取权限：

```powershell
git clone https://github.com/HelloClyde/BBK9288S-sdk.git
cd BBK9288S-sdk
python tools/bootstrap.py
python tools/build.py
python tools/verify_qemu.py
```

输出 `build/hello/Hello9288S.exe`、ELF、raw 与 JSON 报告。编译自己的 `App_Main`：

```powershell
python tools/build.py --source path/to/main.c --output build/my-app --title "My app"
```

源码 `#include "9288s_sdk.h"`，接口示例见 `examples/hello/main.c`。`--toolchain` 或 `BBK9288S_TOOLCHAIN` 指向含 `bin` 和 `manifest.json` 的工具链根目录。离线准备好依赖 ZIP 后可用 `python tools/bootstrap.py --from-dir path/to/downloads`，仍逐项校验 SHA-256。

## 开发技能

[9288S 应用开发技能](skills/bbk9288s-app-development/SKILL.md) 汇总了 Game Boy 模拟器开发中的真机经验。后续开发 D300 应用时，从该入口查阅系统文件选择、显示与调度、PCM 播放及真机验证的做法。

## PCM 播放与实体键

`main` 上的 SDK 会在 CRT 启动时绑定原厂音频服务表。`9288s_pcm.h` 提供 8 kHz、16 位单声道 PCM 播放，优先走固件混音回调，也支持按块调用 `AudioWrite`。`9288s_keys.h` 提供四个方向键、确定和退出的按下位掩码，同一份掩码可以包含多个键。

两项功能可以直接使用 SDK 的构建命令。示例中按住确定发声，同时按右键切换到高音，按退出关闭。 [PCM 与组合键示例](examples/pcm-keys/main.c)

```powershell
python tools/build.py --source examples/pcm-keys/main.c --output build/pcm-keys --title "PCM + Keys"
```

- 音频应用先零初始化一个 `bb9288_pcm_t`，用 `bb9288_pcm_write` 提交样本并检查实际写入数，再在同一任务中调用 `bb9288_pcm_service`。预缓冲参数以样本计，时钟周期参数是一块 200 个样本所占的 25 ms。`bb9288_pcm_stop` 成功后即可重用或释放缓冲。
- 在应用焦点窗口启用键盘后调用 `bb9288_keys_init`。初始化成功时，每隔几毫秒调用 `bb9288_keys_poll`，用位运算检查所需按键。重新拿到焦点时调用 `bb9288_keys_reset`，让关闭菜单时仍按着的键先松开再进入游戏。固件签名不匹配时使用应用的普通键盘消息。

`python tools/verify_qemu.py` 覆盖音频服务表绑定、PCM 回调、欠供补静音、部分写入、关闭重试和逐键消抖。 [显示、计时和音频](skills/bbk9288s-app-development/references/realtime.md#pcm-播放) · [实体组合键](skills/bbk9288s-app-development/references/firmware-and-device.md#实体组合键)

## 截图与验证范围

本 SDK 示例目前完成编译、D300 结构/图标/原始 payload 校验，以及 **无固件、无 NAND 的原生 C33 CPU/ABI 组件执行**。测试检查入口地址、BSS 初始化、服务表、R6–R9 参数、R4 返回值与 CRT 返回。MessageBox 使用模拟服务入口；**没有 GUI 渲染截图或完整应用启动验收，也没有真机验收**。不会以其他应用截图代替本例截图。

## 依赖与 ABI

- 目标：BBK 9288S，S1C33，固定应用地址 `0x02700000`，text 地址 `0x02701800`，完整装载范围最大 1 MiB。
- 编译器：`autch/llvm-s1c33` 提交 `f6e7f2d31f56b80e74f116f96f6fac5ffb126cf7`，叠加 `toolchain/9288-gnu33-abi.patch`；传参 R6–R9，返回 R4，保留 R15。上游默认 ABI 与此不同，不能直接替换编译器。
- 工具链和 QEMU 固定在 `dependencies.lock.json`，从**本仓库**私有 `build-deps-20261130` Release 下载。二进制具有 SHA-256 锁定，尚未证明从 LLVM/QEMU 源码构建的逐字节可复现性。
- `vendor/Down_Include`、原始 CRT 与例程来自用户本地原版 `app_env_9288s` 包；原样保存。现代构建会生成仅修正 include 反斜杠的副本。
- `include/9288s_sdk.h`、CRT 和 D300 校验衍生自 [BBK9288S-600-BBasic](https://github.com/HelloClyde/BBK9288S-600-BBasic/tree/85390b4e0e1336f876f292a3045b21d08440b732)，固定提交如链接所示，Apache-2.0。
- `vendor/apmk/Apmk.exe` 是原版 Windows 打包器；此 SDK 的完整构建仅验证 Windows。原始包缺失的 `gnu_lib` 没有补造；现代入口采用 freestanding 构建，未承诺完整 hosted libc、浮点及编译器辅助函数支持。
- QEMU 只用于开发测试；设备运行下载应用不需要 PC 工具链。

## 与新内核的关系

[BBK9288S-kernel](https://github.com/HelloClyde/BBK9288S-kernel) 提供听说王 600 适配实验内核。其补丁采用固定地址，独立重建，不依赖将本 SDK 头文件链接进固件。这里发布的是应用开发 SDK，内核文件不随 SDK 源码包分发。

## 感谢与来源

感谢 BBK、SEIKO EPSON 原版接口作者，autch 的 S1C33 LLVM 工作、QEMU 项目，以及 HelloClyde 的 9288S 模拟器、BBasic 适配与原生 ABI 研究。第三方权利和范围见 [NOTICE.md](NOTICE.md)，原始文件保留其版权声明。仓库目前保持私有。

## CI 发布方式

main/PR 运行只读构建与组件验证；版本标签在同一 runner 中构建、测试、打包并直接上传本次 Release。账号 Actions 临时产物存储已满，因此不使用 upload-artifact，也不删除其他项目的产物。Release 发布权限仅授予标签任务，普通构建保持只读。
