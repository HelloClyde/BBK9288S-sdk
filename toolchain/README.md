# 固定原生 ABI 工具链

发布的 Windows 二进制和 SHA-256 见根目录 dependencies.lock.json。它们可以重建本项目产物，工具链本身尚未经过从上游源码重建的逐字节一致性验证。

源码来源 https://github.com/autch/llvm-s1c33.git ，固定提交见 manifest.json。针对该提交使用 `git apply 9288-gnu33-abi.patch`；需构建 S1C33 后端、clang、lld、llvm-objcopy、llvm-readelf。使用 LLVM 的 CMake/Ninja 构建方式，启用实验性 S1C33 目标；具体构建环境尚未作为本次已验证的 CI 任务提供。

native patch 改变调用约定与保留寄存器，不能用上游未经修改的编译器替换。软件浮点、libc 和 libgcc/compiler-rt 并非此 freestanding SDK 的完整组成部分，示例不使用它们。
