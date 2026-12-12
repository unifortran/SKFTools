/*
 * skf_enumdev.c - 调用 WTSKFInterface_x86.dll 的 SKF_EnumDev 枚举设备
 *
 * 重要：WTSKFInterface_x86.dll 是 32 位 PE32/i386 DLL，本程序必须以 32 位编译，
 *       64 位进程无法加载该 DLL（LoadLibrary 会返回 ERROR_BAD_EXE_FORMAT=193）。
 *
 * 编译示例（MinGW-w64 32 位）：
 *   i686-w64-mingw32-gcc -std=c99 -Wall -Wextra -O2 -o skf_enumdev.exe skf_enumdev.c
 *
 * 编译示例（MSVC x86 Developer Command Prompt）：
 *   cl /W4 /source-charset:utf-8 skf_enumdev.c
 *   （源码含中文，/source-charset:utf-8 可避免 C4819/C4474 警告）
 *
 * 运行：把 WTSKFInterface_x86.dll 与 exe 放在同一目录，或在项目根目录运行。
 *
 * 接口原型（GM/T 0016 风格，32 位 __stdcall）：
 *   LONG SKF_EnumDev(BOOL bPresent, LPSTR szNameList, ULONG *pulSize);
 *
 * 本 DLL 实测行为（WTSKFInterface_x86.dll 4.0.0.0）：
 *   - bPresent 必须为 TRUE；传 FALSE 返回 SAR_FAIL (0x0A000001)
 *   - szNameList 可传 NULL，返回 SAR_OK 并写入所需字节数（本机为例 5）
 *   - 缓冲区不足时返回 0x0A000020，同时把 pulSize 更新为所需字节数
 *   - 设备名列表格式："dev1\0dev2\0\0"，pulSize 为实际字节数
 */

#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SAR_OK                      ((LONG)0x00000000)
#define SAR_FAIL                    ((LONG)0x0A000001)
#define SAR_BUFFER_TOO_SMALL        ((LONG)0x0A000026)  /* GM/T 0016 常见值 */
#define SAR_BUFFER_TOO_SMALL_VENDOR ((LONG)0x0A000020)  /* 本 DLL 实测返回值 */

#define MAX_RETRY 3

/* SKF_EnumDev 的函数指针类型（与 DLL 的 __stdcall 导出匹配） */
typedef LONG (__stdcall *PFN_SKF_EnumDev)(BOOL bPresent, LPSTR szNameList, ULONG *pulSize);

/* 在 max 字节范围内求字符串长度，避免异常列表导致越界 */
static size_t bounded_strlen(const char *s, size_t max)
{
    size_t n = 0;
    while (n < max && s[n] != '\0')
        n++;
    return n;
}

static int is_buffer_too_small(LONG rv)
{
    return rv == SAR_BUFFER_TOO_SMALL || rv == SAR_BUFFER_TOO_SMALL_VENDOR;
}

int main(void)
{
    HMODULE hDll;
    PFN_SKF_EnumDev enumDev;
    ULONG size = 0;
    ULONG got;
    LONG rv;
    char *list = NULL;
    ULONG offset;
    int attempt;

    hDll = LoadLibraryA("WTSKFInterface_x86.dll");
    if (hDll == NULL) {
        fprintf(stderr, "LoadLibraryA(WTSKFInterface_x86.dll) 失败，GetLastError=%lu\n",
                (unsigned long)GetLastError());
        fprintf(stderr, "请确认程序是 32 位，且 DLL 与 exe 在同一目录。\n");
        return 1;
    }

    enumDev = (PFN_SKF_EnumDev)GetProcAddress(hDll, "SKF_EnumDev");
    if (enumDev == NULL) {
        fprintf(stderr, "GetProcAddress(SKF_EnumDev) 失败，GetLastError=%lu\n",
                (unsigned long)GetLastError());
        FreeLibrary(hDll);
        return 1;
    }

    /*
     * 第一次调用：传 NULL 缓冲区，取所需字节数。
     * 本 DLL 已实测支持该用法，返回 SAR_OK 并写入 size。
     * 部分厂商实现可能返回“缓冲区不足”，同样会写入 size。
     */
    rv = enumDev(TRUE, NULL, &size);
    if (rv != SAR_OK && !is_buffer_too_small(rv)) {
        fprintf(stderr, "SKF_EnumDev(size) 失败，返回值=0x%08lX\n",
                (unsigned long)rv);
        FreeLibrary(hDll);
        return 1;
    }

    printf("所需缓冲区大小: %lu 字节\n", (unsigned long)size);
    if (size == 0) {
        printf("未发现设备。\n");
        FreeLibrary(hDll);
        return 0;
    }

    /*
     * 第二次调用。若两次调用之间设备列表变长，DLL 会返回缓冲区不足并
     * 更新 size，此时按新大小重试（最多 MAX_RETRY 次）。
     */
    for (attempt = 0; attempt < MAX_RETRY; attempt++) {
        list = (char *)malloc(size);
        if (list == NULL) {
            fprintf(stderr, "malloc(%lu) 失败\n", (unsigned long)size);
            FreeLibrary(hDll);
            return 1;
        }

        got = size;
        rv = enumDev(TRUE, list, &got);
        if (rv == SAR_OK) {
            size = got;
            break;
        }

        free(list);
        list = NULL;

        if (is_buffer_too_small(rv) && got > 0) {
            size = got;
            continue;
        }

        fprintf(stderr, "SKF_EnumDev(list) 失败，返回值=0x%08lX\n",
                (unsigned long)rv);
        FreeLibrary(hDll);
        return 1;
    }

    if (list == NULL) {
        fprintf(stderr, "SKF_EnumDev: 重试 %d 次后仍失败\n", MAX_RETRY);
        FreeLibrary(hDll);
        return 1;
    }

    printf("设备列表（%lu 字节，双 NUL 结尾）:\n", (unsigned long)size);
    offset = 0;
    while (offset < size) {
        size_t len = bounded_strlen(list + offset, (size_t)(size - offset));

        if (len == 0)       /* 列表结束标记 */
            break;

        printf("  [%lu] %.*s\n", (unsigned long)offset, (int)len, list + offset);
        offset += (ULONG)len + 1;
    }

    free(list);
    FreeLibrary(hDll);
    return 0;
}
