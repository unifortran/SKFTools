#!/usr/bin/env bash
#
# 构建 SKFTools 并生成发布包到 release/
#
# 使用方式（MSYS2 UCRT64 终端）：
#   ./release.sh
#
# 说明：
#   - 日常构建产物 SKFTools.exe 输出到项目根目录，可直接运行。
#   - 本脚本重新构建后，把 exe、Qt 运行库、厂家 DLL 复制到 release/。
#   - release/ 是生成目录，每次运行都会清空重建。

set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
cd "$ROOT"

# 保证 qmake / mingw32-make / windeployqt 可用
export PATH="/c/msys64/ucrt64/bin:$PATH"

if tasklist 2>/dev/null | grep -qi 'SKFTools.exe'; then
    echo "错误：SKFTools.exe 正在运行，请先关闭程序再发布。" >&2
    exit 1
fi

echo "==> 构建 SKFTools"
(
    cd gui
    qmake SKFTools.pro
    mingw32-make -j8
)

for f in SKFTools.exe WTSKFInterface_x64.dll UKeySC.dll; do
    if [[ ! -f "$f" ]]; then
        echo "错误：根目录缺少 $f" >&2
        exit 1
    fi
done

echo "==> 组装 release/"
rm -rf release
mkdir -p release
cp SKFTools.exe WTSKFInterface_x64.dll UKeySC.dll release/

echo "==> 收集 Qt 依赖（windeployqt）"
if ! command -v windeployqt >/dev/null 2>&1; then
    echo "错误：找不到 windeployqt（应在 C:/msys64/ucrt64/bin）" >&2
    exit 1
fi
windeployqt --release --no-translations \
    --no-system-d3d-compiler --no-opengl-sw \
    --dir release release/SKFTools.exe

echo "==> 补齐 MinGW 运行库"
cp /c/msys64/ucrt64/bin/libstdc++-6.dll \
   /c/msys64/ucrt64/bin/libgcc_s_seh-1.dll \
   /c/msys64/ucrt64/bin/libwinpthread-1.dll release/

echo "==> 发布包自检（脱离 MSYS2 PATH）"
rm -f release/self-test.log
(
    cd release
    PATH="/c/Windows/System32:/c/Windows" ./SKFTools.exe --self-test
)
if ! grep -q '^result: PASS' release/self-test.log; then
    echo "错误：发布包自检失败" >&2
    cat release/self-test.log >&2
    exit 1
fi
grep -E '^(DLL load|Exports|SKF_EnumDev|Devices|result)' release/self-test.log
rm -f release/self-test.log

echo "==> 完成：$ROOT/release"
