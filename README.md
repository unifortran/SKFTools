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

直接双击项目根目录的 `SKFTools.exe`。根目录已包含 Qt 运行库、插件和以下厂家 DLL：

- `WTSKFInterface_x64.dll`
- `UKeySC.dll`（x64，来自 `C:\Windows\System32\UKeySC.dll`）

缺少 `UKeySC.dll` 时，`SKF_EnumDev` 会返回厂商码 `0x0F00000B`，即使 UKey 已插入。

## 发布

```bash
./release.sh
```

脚本会重新构建，并把 `SKFTools.exe`、Qt 运行库、`WTSKFInterface_x64.dll`、`UKeySC.dll` 复制到 `release/`，最后对发布包执行一次自检。`release/` 是生成目录，每次都会清空重建。

## 目录

- `gui/`：Qt 工程源码和 `build/` 中间产物
- `src/`：32 位示例 `skf_enumdev`、`WTSKFInterface_x86.dll` 和 `UKeySC.dll`（x86）
- `doc/`：接口文档
- `release/`：发布包（由 `release.sh` 生成，仅 x64 GUI）

## 功能

- 设备枚举、连接、断开、状态查询
- 设备信息（DEVINFO）读取与标签写入
- 应用枚举/打开/关闭、PIN 验证
- 容器枚举/打开/关闭
- 随机数生成
- 全部 95 个导出接口的浏览与解析状态

接口说明见 `doc/WTSKFInterface接口文档.md`。
