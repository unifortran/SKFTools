#!/usr/bin/env bash
#
# 构建 SKFTools 并生成发布包到 release/
#
# 使用方式（MSYS2 UCRT64 终端）：
#   ./build.sh
#   SKFTOOLS_REQUIRE_DEVICE=0 ./build.sh   # 构建机没有插入设备时跳过设备检查
#
# 流程：
#   1. 构建根目录 SKFTools.exe
#   2. 在临时 staging 目录组装发布包
#   3. windeployqt 收集 Qt 依赖，复制厂家 DLL 和 MinGW 运行库
#   4. 发布包自检 + GUI 冒烟 + 设备检查
#   5. 全部通过后原子替换 release/；失败时保留上一版

set -euo pipefail

ROOT="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd -P)"
cd "$ROOT"

RELEASE="$ROOT/release"
STAGE="$ROOT/release.staging.$$"
OLD="$ROOT/release.old.$$"
EXE="$ROOT/SKFTools.exe"
REQUIRE_DEVICE="${SKFTOOLS_REQUIRE_DEVICE:-1}"

die() {
    printf '错误：%s\n' "$*" >&2
    exit 1
}

cleanup() {
    local rc=$?
    trap - EXIT
    rm -rf -- "$STAGE" 2>/dev/null || true
    if [[ $rc -ne 0 && ! -e "$RELEASE" && -e "$OLD" ]]; then
        mv -- "$OLD" "$RELEASE" 2>/dev/null || true
    fi
    exit "$rc"
}
trap cleanup EXIT

# 定位 Qt 工具链（不写死 MSYS2 安装路径）
if ! command -v qmake >/dev/null 2>&1; then
    for prefix in /c/msys64/ucrt64/bin /c/msys64/mingw64/bin /c/msys64/clang64/bin; do
        if [[ -x "$prefix/qmake.exe" ]]; then
            export PATH="$prefix:$PATH"
            break
        fi
    done
fi
command -v qmake >/dev/null 2>&1 || die "找不到 qmake，请从 MSYS2 Qt 环境运行"
command -v cygpath >/dev/null 2>&1 || die "找不到 cygpath"

QT_BIN_WIN="$(qmake -query QT_INSTALL_BINS)"
QT_BIN="$(cygpath -u "$QT_BIN_WIN")"
export PATH="$QT_BIN:$PATH"

command -v mingw32-make >/dev/null 2>&1 || die "找不到 mingw32-make"
command -v windeployqt >/dev/null 2>&1 || die "找不到 windeployqt"
JOBS="$(nproc 2>/dev/null || echo 4)"

if tasklist 2>/dev/null | grep -qi 'SKFTools.exe'; then
    die "SKFTools.exe 正在运行，请先关闭程序再发布。"
fi

echo "==> 构建 SKFTools（jobs=$JOBS）"
(
    cd "$ROOT/gui"
    qmake SKFTools.pro
    mingw32-make -j"$JOBS"
)
[[ -f "$EXE" ]] || die "构建后未找到 $EXE"

for f in "$EXE" "$ROOT/WTSKFInterface_x64.dll" "$ROOT/UKeySC.dll"; do
    [[ -f "$f" ]] || die "根目录缺少 $(basename "$f")"
done

echo "==> 组装发布包（staging）"
rm -rf -- "$STAGE" "$OLD"
mkdir -p -- "$STAGE"
cp "$EXE" "$ROOT/WTSKFInterface_x64.dll" "$ROOT/UKeySC.dll" "$STAGE/"

echo "==> 收集 Qt 依赖（windeployqt）"
STAGE_WIN="$(cygpath -w "$STAGE")"
EXE_WIN="$(cygpath -w "$STAGE/SKFTools.exe")"
windeployqt --release --no-translations \
    --no-system-d3d-compiler --no-opengl-sw \
    --dir "$STAGE_WIN" "$EXE_WIN"

echo "==> 补齐 MinGW 运行库"
for f in libstdc++-6.dll libgcc_s_seh-1.dll libwinpthread-1.dll; do
    [[ -f "$QT_BIN/$f" ]] || die "缺少 $QT_BIN/$f"
    cp "$QT_BIN/$f" "$STAGE/$f"
done

for f in SKFTools.exe WTSKFInterface_x64.dll UKeySC.dll \
         Qt6Core.dll Qt6Gui.dll Qt6Widgets.dll platforms/qwindows.dll; do
    [[ -f "$STAGE/$f" ]] || die "发布包缺少 $f"
done

echo "==> 发布包自检"
rm -f "$STAGE/self-test.log"
set +e
( cd "$STAGE" && PATH="/c/Windows/System32:/c/Windows" ./SKFTools.exe --self-test )
rc=$?
set -e
[[ $rc -eq 0 ]] || { cat "$STAGE/self-test.log" 2>/dev/null || true; die "自检退出码 $rc"; }
[[ -f "$STAGE/self-test.log" ]] || die "自检未生成日志"
grep -q '^result: PASS' "$STAGE/self-test.log" \
    || { cat "$STAGE/self-test.log" >&2 || true; die "发布包自检失败"; }

if [[ "$REQUIRE_DEVICE" == "1" ]]; then
    grep -q '^SKF_EnumDev: OK' "$STAGE/self-test.log" \
        || { cat "$STAGE/self-test.log" >&2; die "SKF_EnumDev 未成功；构建机无设备时可设置 SKFTOOLS_REQUIRE_DEVICE=0"; }
    grep -qE '^Devices: [1-9]' "$STAGE/self-test.log" \
        || { cat "$STAGE/self-test.log" >&2; die "未枚举到设备；构建机无设备时可设置 SKFTOOLS_REQUIRE_DEVICE=0"; }
fi

grep -E '^(DLL load|Exports|SKF_EnumDev|Devices|result)' "$STAGE/self-test.log"
rm -f "$STAGE/self-test.log"

echo "==> GUI 冒烟测试"
set +e
( cd "$STAGE" && PATH="/c/Windows/System32:/c/Windows" ./SKFTools.exe --smoke-test )
rc=$?
set -e
[[ $rc -eq 0 ]] || die "GUI 冒烟测试失败（退出码 $rc），请检查 platforms/qwindows.dll"

echo "==> 安装到 release/"
if [[ -e "$RELEASE" ]]; then
    mv -- "$RELEASE" "$OLD" || die "无法重命名旧 release（可能被占用）"
fi
if ! mv -- "$STAGE" "$RELEASE"; then
    [[ -e "$OLD" ]] && mv -- "$OLD" "$RELEASE" || true
    die "安装新 release 失败"
fi
if [[ -e "$OLD" ]]; then
    rm -rf -- "$OLD" || echo "警告：旧 release 备份未删除：$OLD"
fi

trap - EXIT
echo "==> 完成：$RELEASE"
