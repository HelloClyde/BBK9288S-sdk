9288S SDK 私有首次预发布：原版头文件/例程/打包器、现代原生 ABI LLVM 工具链入口、freestanding CRT、Hello9288S 示例及 D300 校验。

构建、图标/元数据/payload 校验与 C33 CRT/原生 ABI 组件测试已验证。MessageBox 采用模拟服务表，不表示 GUI 渲染、应用完整安装启动或真机验收。原版 gnu_lib 缺失，未承诺 hosted libc 完整支持。

Release 包含源码、示例 EXE/ELF/raw 和报告；固定工具链和 QEMU 在同仓库 build-deps-20261130 私有 Release，可经 bootstrap.py 哈希校验下载。原版材料的第三方权利未被自有代码许可证重新许可。仓库保持私有。
