---
name: bbk9288s-app-development
description: 使用 BBK9288S SDK 构建、调试和优化步步高 9288S 的 D300 应用。适用于实体键和触屏界面、系统文件选择、LCD 绘制与实时调度、PCM 播放、装载空间诊断及真机回归。
---

# 9288S 应用开发

从项目已有的 `App_Main`、UI 和构建脚本入手。新应用参考 SDK 的 [快速开始](../../README.md) 与 [最小示例](../../examples/hello/main.c)。确认设备型号、固件和当前项目使用的 SDK 版本，按项目锁定的 S1C33 Windows 工具链构建 D300。

## 开发与排查

- 检查设备键标、触屏按钮和固件事件。9288S 的「确定」和「退出」分别对应 Enter 和 Escape。需要持续方向键和组合键时，使用 SDK 的 [实体组合键接口](references/firmware-and-device.md#实体组合键)。操作说明使用设备键标。
- 播放应用生成的 PCM 时，参考 SDK 的 [播放接口和缓冲策略](references/realtime.md#pcm-播放) 及 [可构建示例](../../examples/pcm-keys/main.c)。
- 需要打开文件时，优先取用项目已有的系统 `FileDialog` 封装。直接接管显存或隐藏系统栏的应用，按 [系统界面和真机验证](references/firmware-and-device.md) 处理输入释放、LCD 模式、状态栏和焦点交接。
- 遇到卡顿时，先在同一场景、相同输入下分段测量逻辑更新、绘制、送屏、消息等待和声音开销。根据热点采用 [显示、计时和音频](references/realtime.md) 中的做法。缓存图块、扫描线或界面像素时，为影响结果的每项状态建立失效条件。
- 遇到 `application exceeds loader limit` 时检查链接映像。SDK 的固定装载区是 1 MiB，代码、只读数据、初始化数据和 BSS 均计入。大型缓存或素材可按需申请或分段加载，并测试分配失败路径。固件装载约束见 [链接脚本](../../runtime/application.ld)。

## 验证

按改动选择宿主测试、原生 C33 QEMU 组件测试、完整固件回放和真机测试。SDK 的 `verify_qemu.py` 验证 D300 入口、ABI 与 CRT，窗口和文件选择还需在完整固件里跑实际入口。真机性能记录分开填写逻辑更新率、送屏率和音频断供，使用相同初始状态和输入做对照。

使用 Debug 时先识别当前设备、前台窗口和构建版本。更新应用后核对传输校验值，再启动并核对运行版本。涉及文件和存档时使用独立测试数据，或在测试前后逐字节核对已有文件。
