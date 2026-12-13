# SKFTools

采用 Qt（x64）开发的 SKF 接口测试工具，用于调用 `WTSKFInterface_x64.dll`。

## 构建

```bash
cd gui
qmake SKFTools.pro
mingw32-make -j8
```

生成的 `SKFTools.exe` 输出到项目根目录。

## 运行

直接双击项目根目录的 `SKFTools.exe`。根目录只保留 exe 和厂家 DLL：

- `WTSKFInterface_x64.dll`
- `UKeySC.dll`（x64，来自 `C:\Windows\System32\UKeySC.dll`）

Qt 运行库来自系统中安装的 MSYS2 UCRT64 Qt，因此需要确保 `C:\msys64\ucrt64\bin` 在 Windows 的 PATH 中，并且排在可能包含同名 `zlib1.dll` 的其他目录之前。

缺少 `UKeySC.dll` 时，`SKF_EnumDev` 会返回厂商码 `0x0F00000B`，即使 UKey 已插入。

## 发布

```bash
./build.sh
```

脚本会：

- 重新构建根目录 `SKFTools.exe`
- 在临时 staging 目录组装发布包（不会先删除旧 `release/`）
- 用 `windeployqt` 收集 Qt 依赖，并复制厂家 DLL 和 MinGW 运行库
- 执行发布包自检、GUI 冒烟测试，并检查设备是否枚举成功
- 全部通过后原子替换 `release/`；失败时保留上一版

构建机没有插入设备时，可以跳过设备检查：

```bash
SKFTOOLS_REQUIRE_DEVICE=0 ./build.sh
```

## 目录

- `gui/`：Qt 工程源码和 `build/` 中间产物
- `src/`：32 位示例 `skf_enumdev`、`WTSKFInterface_x86.dll` 和 `UKeySC.dll`（x86）
- `doc/`：接口文档
- `release/`：发布包（由 `build.sh` 生成，仅 x64 GUI，自带 Qt 依赖）
- `build.sh`：构建并生成发布包

## 功能

- 设备枚举、连接、断开、状态查询
- 设备信息（DEVINFO）读取与标签写入
- 应用创建（可选设备认证）/枚举/打开/关闭、PIN 验证
- 容器枚举/打开/关闭
- 随机数生成
- 日志面板打印每次 SKF 调用的参数和返回值（句柄以地址显示，PIN 脱敏）
- 全部 95 个导出接口的浏览与解析状态

接口说明见 `doc/WTSKFInterface接口文档.md`。
