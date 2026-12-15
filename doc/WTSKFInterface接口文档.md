# WTSKFInterface 接口文档（32/64 位通用）

> 文件名说明：项目中的 DLL 文件名为 `WTSKFInterface_x64.dll`（64 位）和 `WTSKFInterface_x86.dll`（32 位）。`WTSKFInterface.dll` 是该 DLL 的 PE 内部导出模块名（见第 3 节），不是当前磁盘上的文件名。

> 运行时依赖：`WTSKFInterface_x64.dll` 需要**同目录**下的 `UKeySC.dll`（x64，通常取自 `C:\Windows\System32\UKeySC.dll`）；32 位版本同理，需要同目录下的 32 位 `UKeySC.dll`（取自 `C:\Windows\SysWOW64\UKeySC.dll`）。缺少该文件时，即使 UKey 已插入，`SKF_EnumDev` 也会返回厂商码 `0x0F00000B`。

| 文档信息 | 内容 |
| --- | --- |
| 分析对象 | `WTSKFInterface_x86.dll`（32 位）、`WTSKFInterface_x64.dll`（64 位） |
| 生成日期 | 2026-12-12 |
| 分析方法 | PE 头/导出表解析、x86/x64 反汇编（objdump）、Authenticode 签名校验 |
| 结论 | **两个版本接口完全一致**：95 个可用导出函数，函数名与序号一一对应；差异仅在 ABI、指针/句柄宽度、结构体布局和函数 RVA |

> 选择哪个 DLL：32 位宿主程序用 `WTSKFInterface_x86.dll`，64 位宿主程序用 `WTSKFInterface_x64.dll`。位数不匹配时 `LoadLibrary` 会失败（错误码 193，`ERROR_BAD_EXE_FORMAT`）。

---

## 1. 文件与位数

| 项目 | 32 位 | 64 位 |
| --- | --- | --- |
| 文件名 | `WTSKFInterface_x86.dll` | `WTSKFInterface_x64.dll` |
| 来源/说明 | 项目内 32 位副本 | 项目内副本；与 `C:\Windows\System32\WTSKFInterface.dll` 哈希一致 |
| 文件大小 | 183,592 字节 | 226,088 字节 |
| SHA-256 | `aa986ec90e0d1f25bea42fb003ddf465da313cd020150fb514292506c941e29f` | `31a89426e23d1c9190af7fa845814c154352c254328450faed6e8e5c27077ab1` |
| PE 格式 | PE32（Magic `0x010B`） | PE32+（Magic `0x020B`） |
| 目标架构 | Intel i386（Machine `0x014C`） | x86-64（Machine `0x8664`） |
| 子系统 | Windows GUI（2） | Windows GUI（2） |
| 映像基址 | `0x10000000` | `0x180000000` |
| 入口点 | RVA `0x000187C7` | RVA `0x0001D3E4` |
| 链接器版本 | 10.0 | 10.0 |
| 编译时间戳 | 2024-11-26 11:20:49 UTC | 2024-11-26 11:20:38 UTC |
| 节区 | 5 个：`.text`、`.rdata`、`.data`、`.rsrc`、`.reloc` | 6 个：多 `.pdata`（x64 异常/展开信息） |
| 安全特性 | ASLR、DEP/NX、Authenticode 签名 | 同左 |
| 依赖 DLL | `KERNEL32.dll`、`USER32.dll`、`ADVAPI32.dll` | 同左 |
| 版本资源 | `CHINA SKF` 4.0.0.0，CompanyName=`CHINA` | 同左 |
| 数字签名 | 有效；天津赢达信科技有限公司 | 同左 |

---

## 2. 接口一致性核对

直接解析两个 DLL 的 PE 导出表，结果如下：

| 检查项 | 32 位 | 64 位 |
| --- | ---: | ---: |
| 序号基（Ordinal Base） | 1 | 1 |
| 导出地址表项（NumberOfFunctions） | 97 | 97 |
| 具名导出（NumberOfNames） | 95 | 95 |
| 空序号 | 92、93 | 92、93 |
| 转发导出（forwarder） | 无 | 无 |
| 名称/序号映射 | 基准 | **完全一致** |
| 各函数 RVA | 基准 | 全部不同（独立编译） |

结论：**除 RVA 外，两个版本的导出接口（序号、函数名、分类）完全一致**。因此本文使用同一张函数表，同时列出两套 RVA。

---

## 3. 导出接口总览

| 项目 | 值 |
| --- | --- |
| 导出模块名 | `WTSKFInterface.dll`（PE 内部名称） |
| 序号基（Ordinal Base） | 1 |
| 导出地址表项数（NumberOfFunctions） | 97 |
| 具名导出数（NumberOfNames） | 95 |
| 实际可调用函数数 | **95** |
| 空序号 | **92、93**（导出地址为 `0x00000000`，不可调用） |
| 导出名修饰 | 无 `@N` 后缀（按名字导出） |
| 标准风格接口 / 厂商扩展 | 78 / 17 |
| 返回类型 | 按 SKF 接口惯例为 `LONG`（32 位有符号）；成功为 `SAR_OK`（0），错误码形如 `0xA000xxxx` |

### 3.1 调用约定与数据宽度

| 项目 | 32 位 | 64 位 |
| --- | --- | --- |
| 调用约定 | `__stdcall`（WINAPI） | Microsoft x64 |
| 参数传递 | 栈，从右到左 | 前 4 个整型/指针参数放入 `RCX`、`RDX`、`R8`、`R9`，其余入栈 |
| 栈清理 | 被调用方（`ret imm16`） | 调用方；需预留 32 字节 shadow space |
| 指针 / 句柄 | 4 字节 | 8 字节 |
| `LONG` / `ULONG` / `BOOL` | 4 字节 | 4 字节 |
| 结构体布局 | 32 位对齐规则 | x64 对齐规则；含指针字段的结构体不同 |

### 3.2 分类统计

| 分类 | 数量 | 说明 |
| --- | ---: | --- |
| 设备管理 | 13 | 设备枚举、连接、状态、锁定、透传、设备认证、事件等待 |
| PIN 与安全状态 | 7 | PIN 修改/校验/解锁、安全状态清除/查询、远程解锁 |
| 应用管理 | 5 | 应用创建/枚举/删除/打开/关闭 |
| 容器管理 | 6 | 容器创建/删除/打开/关闭/枚举、容器类型 |
| 文件管理 | 6 | 设备内文件创建/删除/枚举/信息/读写 |
| 密钥与证书管理 | 18 | 随机数、RSA/ECC 密钥生成与导入、会话密钥、证书导入导出、CSR、信封交换 |
| RSA 运算 | 9 | 签名、验签、加密/解密、会话密钥导出、公私钥运算 |
| ECC 运算 | 14 | 签名、验签、加解密、会话密钥导出、密钥协商、私钥解密 |
| 对称运算 | 8 | 加密/解密 Init/Update/Final |
| 摘要与 MAC | 8 | 摘要与 MAC 的 Init/Update/Final |
| 句柄管理 | 1 | 关闭句柄 |
| **合计** | **95** | 其中标准风格接口 78 个，厂商扩展接口 17 个 |

> “标准/厂商扩展”按函数名与 GM/T 0016-2012 常见 SKF 接口集的对应关系整理，仅作分类参考；具体参数定义最终以厂商头文件为准。

---

## 4. 完整导出函数表

列说明：

- **序号**：PE 导出序号（Ordinal），可用于 `GetProcAddress(h, MAKEINTRESOURCEA(n))`。
- **RVA**：函数相对映像基址的地址；未重定位时实际地址 = 映像基址 + RVA（32 位基址 `0x10000000`，64 位基址 `0x180000000`）。
- **分类**：按函数名与 SKF 接口集对应关系整理，仅作参考。
- **备注**：标准风格、厂商扩展、同实现别名、空槽。

| 序号 | 函数名 | RVA（x86） | RVA（x64） | 分类 | 备注 |
| ---: | --- | --- | --- | --- | --- |
| 1 | `SKF_ChangeDevAuthKey` | `0x03EE0` | `0x04260` | 设备管理 | 标准 |
| 2 | `SKF_ChangePIN` | `0x043B0` | `0x04920` | PIN 与安全状态 | 标准 |
| 3 | `SKF_ClearSecureState` | `0x05700` | `0x05F60` | PIN 与安全状态 | 标准 |
| 4 | `SKF_CloseApplication` | `0x06600` | `0x07340` | 应用管理 | 标准 |
| 5 | `SKF_CloseContainer` | `0x084B0` | `0x099D0` | 容器管理 | 标准 |
| 6 | `SKF_CloseHandle` | `0x11680` | `0x15260` | 句柄管理 | 标准 |
| 7 | `SKF_ConnectDev` | `0x03080` | `0x02EC0` | 设备管理 | 标准 |
| 8 | `SKF_CreateApplication` | `0x05720` | `0x05F70` | 应用管理 | 标准 |
| 9 | `SKF_CreateContainer` | `0x07950` | `0x08C00` | 容器管理 | 标准 |
| 10 | `SKF_CreateFile` | `0x067C0` | `0x07580` | 文件管理 | 标准 |
| 11 | `SKF_Decrypt` | `0x0F030` | `0x12490` | 对称运算 | 标准 |
| 12 | `SKF_DecryptFinal` | `0x0FBC0` | `0x131A0` | 对称运算 | 标准 |
| 13 | `SKF_DecryptInit` | `0x0ED20` | `0x12100` | 对称运算 | 标准；含按值传递的 `BLOCKCIPHERPARAM`（见 5.1） |
| 14 | `SKF_DecryptUpdate` | `0x0F640` | `0x12B20` | 对称运算 | 标准 |
| 15 | `SKF_DeleteApplication` | `0x06180` | `0x06D00` | 应用管理 | 标准 |
| 16 | `SKF_DeleteContainer` | `0x07F50` | `0x09330` | 容器管理 | 标准 |
| 17 | `SKF_DeleteFile` | `0x06AC0` | `0x07980` | 文件管理 | 标准 |
| 18 | `SKF_DevAuth` | `0x04090` | `0x044F0` | 设备管理 | 标准 |
| 19 | `SKF_Digest` | `0x106F0` | `0x14010` | 摘要与 MAC | 标准 |
| 20 | `SKF_DigestFinal` | `0x10960` | `0x14320` | 摘要与 MAC | 标准 |
| 21 | `SKF_DigestInit` | `0x10060` | `0x136E0` | 摘要与 MAC | 标准 |
| 22 | `SKF_DigestUpdate` | `0x10940` | `0x14310` | 摘要与 MAC | 标准 |
| 23 | `SKF_DisConnectDev` | `0x03240` | `0x03140` | 设备管理 | 标准 |
| 24 | `SKF_ECCExportSessionKey` | `0x0B6A0` | `0x0DCB0` | ECC 运算 | 标准 |
| 25 | `SKF_ECCSignData` | `0x0B210` | `0x0D670` | ECC 运算 | 标准 |
| 26 | `SKF_ECCVerify` | `0x0C220` | `0x0DC90` | ECC 运算 | 标准；与 `SKF_ExtECCVerify` 同实现 |
| 27 | `SKF_Encrypt` | `0x0DEC0` | `0x10FB0` | 对称运算 | 标准 |
| 28 | `SKF_EncryptFinal` | `0x0E990` | `0x11C70` | 对称运算 | 标准 |
| 29 | `SKF_EncryptInit` | `0x0DB80` | `0x10BE0` | 对称运算 | 标准；含按值传递的 `BLOCKCIPHERPARAM`（见 5.1） |
| 30 | `SKF_EncryptUpdate` | `0x0E450` | `0x11640` | 对称运算 | 标准 |
| 31 | `SKF_EnumApplication` | `0x05C50` | `0x065F0` | 应用管理 | 标准 |
| 32 | `SKF_EnumContainer` | `0x086A0` | `0x09D00` | 容器管理 | 标准 |
| 33 | `SKF_EnumDev` | `0x03060` | `0x02EB0` | 设备管理 | 标准 |
| 34 | `SKF_EnumFiles` | `0x06CE0` | `0x07C70` | 文件管理 | 标准 |
| 35 | `SKF_ExportCertificate` | `0x09120` | `0x0A9D0` | 密钥与证书管理 | 标准 |
| 36 | `SKF_ExportPublicKey` | `0x0CD80` | `0x0FA40` | 密钥与证书管理 | 标准 |
| 37 | `SKF_ExtECCDecrypt` | `0x0BCF0` | `0x0E500` | ECC 运算 | 标准 |
| 38 | `SKF_ExtECCEncrypt` | `0x0BA20` | `0x0E160` | ECC 运算 | 标准 |
| 39 | `SKF_ExtECCSign` | `0x0BFC0` | `0x0E8C0` | ECC 运算 | 标准 |
| 40 | `SKF_ExtECCVerify` | `0x0C220` | `0x0DC90` | ECC 运算 | 标准；与 `SKF_ECCVerify` 同实现 |
| 41 | `SKF_ExtRSAPriKeyOperation` | `0x0A920` | `0x0C990` | RSA 运算 | 标准 |
| 42 | `SKF_ExtRSAPubKeyOperation` | `0x0A680` | `0x0C630` | RSA 运算 | 标准 |
| 43 | `SKF_GenECCKeyPair` | `0x0AC50` | `0x0CDD0` | 密钥与证书管理 | 标准 |
| 44 | `SKF_GenExtRSAKey` | `0x095A0` | `0x0AFB0` | 密钥与证书管理 | 标准 |
| 45 | `SKF_GenRSAKeyPair` | `0x09750` | `0x0B230` | 密钥与证书管理 | 标准 |
| 46 | `SKF_GenRandom` | `0x093B0` | `0x0AD10` | 密钥与证书管理 | 标准 |
| 47 | `SKF_GenerateAgreementDataAndKeyWithECC` | `0x0C570` | `0x0EFD0` | ECC 运算 | 标准 |
| 48 | `SKF_GenerateAgreementDataWithECC` | `0x0C250` | `0x0EBC0` | ECC 运算 | 标准；32 位栈参数实测 24 字节（见 5.1） |
| 49 | `SKF_GenerateKeyWithECC` | `0x0C9F0` | `0x0F590` | ECC 运算 | 标准；32 位栈参数实测 24 字节（见 5.1） |
| 50 | `SKF_GetDevInfo` | `0x03850` | `0x03900` | 设备管理 | 标准 |
| 51 | `SKF_GetDevState` | `0x032E0` | `0x03220` | 设备管理 | 标准 |
| 52 | `SKF_GetFileInfo` | `0x06ED0` | `0x07F30` | 文件管理 | 标准 |
| 53 | `SKF_GetPINInfo` | `0x04880` | `0x04EA0` | PIN 与安全状态 | 标准 |
| 54 | `SKF_ImportCertificate` | `0x08980` | `0x0A0E0` | 密钥与证书管理 | 标准 |
| 55 | `SKF_ImportECCKeyPair` | `0x0AE90` | `0x0D130` | 密钥与证书管理 | 标准 |
| 56 | `SKF_ImportRSAKeyPair` | `0x099E0` | `0x0B610` | 密钥与证书管理 | 标准 |
| 57 | `SKF_ImportSessionKey` | `0x0D3A0` | `0x101D0` | 密钥与证书管理 | 标准 |
| 58 | `SKF_LockDev` | `0x03C00` | `0x03DC0` | 设备管理 | 标准 |
| 59 | `SKF_OpenApplication` | `0x06360` | `0x06FE0` | 应用管理 | 标准 |
| 60 | `SKF_OpenContainer` | `0x08000` | `0x09420` | 容器管理 | 标准 |
| 61 | `SKF_RSAExportSessionKey` | `0x0A2F0` | `0x0C1F0` | RSA 运算 | 标准 |
| 62 | `SKF_RSASignData` | `0x09D00` | `0x0BA80` | RSA 运算 | 标准 |
| 63 | `SKF_RSAVerify` | `0x09FE0` | `0x0BE20` | RSA 运算 | 标准 |
| 64 | `SKF_ReadFile` | `0x071E0` | `0x08310` | 文件管理 | 标准 |
| 65 | `SKF_SetLabel` | `0x03550` | `0x034C0` | 设备管理 | 标准 |
| 66 | `SKF_SetSymmKey` | `0x0D830` | `0x10790` | 密钥与证书管理 | 标准 |
| 67 | `SKF_Transmit` | `0x03D90` | `0x04010` | 设备管理 | 标准 |
| 68 | `SKF_UnblockPIN` | `0x05200` | `0x059D0` | PIN 与安全状态 | 标准 |
| 69 | `SKF_UnlockDev` | `0x03D20` | `0x03F40` | 设备管理 | 标准 |
| 70 | `SKF_VerifyPIN` | `0x04BC0` | `0x052E0` | PIN 与安全状态 | 标准 |
| 71 | `SKF_WaitForDevEvent` | `0x02D70` | `0x02BA0` | 设备管理 | 标准 |
| 72 | `SKF_WriteFile` | `0x075F0` | `0x087D0` | 文件管理 | 标准 |
| 73 | `SKF_MacInit` | `0x10980` | `0x14330` | 摘要与 MAC | 标准 |
| 74 | `SKF_Mac` | `0x10CF0` | `0x14720` | 摘要与 MAC | 标准 |
| 75 | `SKF_MacUpdate` | `0x11090` | `0x14B60` | 摘要与 MAC | 标准 |
| 76 | `SKF_MacFinal` | `0x11440` | `0x14F80` | 摘要与 MAC | 标准 |
| 77 | `SKF_GetContainerType` | `0x08960` | `0x0A0D0` | 容器管理 | 标准 |
| 78 | `SKF_CancelWaitForDevEvent` | `0x02D90` | `0x02BB0` | 设备管理 | 标准 |
| 79 | `SKF_GetSecureState` | `0x116D0` | `0x152C0` | PIN 与安全状态 | 厂商扩展 |
| 80 | `SKF_ImportExtRSAKeyPair` | `0x119F0` | `0x15780` | 密钥与证书管理 | 厂商扩展 |
| 81 | `SKF_ImportExtECCKeyPair` | `0x11770` | `0x153C0` | 密钥与证书管理 | 厂商扩展 |
| 82 | `SKF_ECCDecrypt` | `0x11D40` | `0x16020` | ECC 运算 | 厂商扩展；与 `SKF_ECCDecryptExWT` 同实现 |
| 83 | `SKF_RSADecrypt` | `0x12070` | `0x15FF0` | RSA 运算 | 厂商扩展；与 `SKF_RSADecryptExWT` 同实现 |
| 84 | `SKF_GenECCKeyPairExWT` | `0x120A0` | `0x16040` | 密钥与证书管理 | 厂商扩展 |
| 85 | `SKF_ECCSignDataExWT` | `0x125E0` | `0x167A0` | ECC 运算 | 厂商扩展 |
| 86 | `SKF_GenRSAKeyPairExWT` | `0x12300` | `0x163B0` | 密钥与证书管理 | 厂商扩展 |
| 87 | `SKF_RSASignDataExWT` | `0x12860` | `0x16B10` | RSA 运算 | 厂商扩展 |
| 88 | `SKF_ECCDecryptExWT` | `0x11D40` | `0x16020` | ECC 运算 | 厂商扩展；与 `SKF_ECCDecrypt` 同实现 |
| 89 | `SKF_RSADecryptExWT` | `0x12070` | `0x15FF0` | RSA 运算 | 厂商扩展；与 `SKF_RSADecrypt` 同实现 |
| 90 | `SKF_DeleteKeyPairOrCert` | `0x12B50` | `0x16EC0` | 密钥与证书管理 | 厂商扩展 |
| 91 | `SKF_RemoteUnblockPIN` | `0x12DE0` | `0x17390` | PIN 与安全状态 | 厂商扩展 |
| 92 | —（空槽） | `0x00000000` | `0x00000000` | — | 不可调用 |
| 93 | —（空槽） | `0x00000000` | `0x00000000` | — | 不可调用 |
| 94 | `SKF_ExchangeEnveloped` | `0x12FE0` | `0x17610` | 密钥与证书管理 | 厂商扩展；32 位栈参数 148 字节（见 5.1） |
| 95 | `SKF_GenCsr` | `0x150B0` | `0x19C70` | 密钥与证书管理 | 厂商扩展 |
| 96 | `SKF_ECCPrvKeyDecrypt` | `0x15400` | `0x1A000` | ECC 运算 | 厂商扩展 |
| 97 | `SKF_RSAPrvKeyDecrypt` | `0x153D0` | `0x19FD0` | RSA 运算 | 厂商扩展 |

---

## 5. 位数相关细节

### 5.1 32 位（`__stdcall`）

- 所有导出函数以 `ret imm16` 结尾，由被调用方清栈；C/C++ 侧使用 `__stdcall`/`WINAPI`，Fortran 侧按 stdcall 规则声明。
- 指针、句柄、`ULONG` 均为 4 字节。
- 大多数函数的栈参数字节与标准 SKF 原型一致，以下函数需要特别注意（实测值）：

| 函数 | 栈参数字节 | 说明 |
| --- | ---: | --- |
| `SKF_EncryptInit`、`SKF_DecryptInit` | 48 | 含按值传递的 `BLOCKCIPHERPARAM`（44 字节），不是 12 个独立参数 |
| `SKF_ExchangeEnveloped` | 148 | 疑含多个按值大结构（如 `ENVELOPEDKEYBLOB`），字段以厂商头文件为准 |
| `SKF_GenerateAgreementDataWithECC`、`SKF_GenerateKeyWithECC` | 24 | 实测 6 个双字，可能与常见 7/5 参数原型不一致 |
| `SKF_CancelWaitForDevEvent` | 0 | 无参跳转桩 |

> 其余函数的栈参数字节可从每条函数尾部 `ret imm16` 直接提取（方法见第 7 节）。

### 5.2 64 位（Microsoft x64）

- 前 4 个整型/指针参数放入 `RCX`、`RDX`、`R8`、`R9`，其余从右到左压栈；调用方负责分配 32 字节 shadow space。
- 没有 `ret imm16` 清栈机制；x64 上 `__stdcall` 会被忽略，直接使用普通函数指针即可：
  ```c
  typedef LONG (*PFN_SKF_EnumDev)(BOOL bPresent, LPSTR szNameList, ULONG *pulSize);
  ```
- `LONG`、`ULONG`、`BOOL` 仍是 4 字节；`HANDLE`、`DEVHANDLE`、`HCONTAINER`、指针是 8 字节。
- 反汇编 `SKF_EnumDev` 可确认：`bPresent` 从 `ECX` 读取，`szNameList` 从 `RDX`，`pulSize` 从 `R8`。
- **不要复用 32 位结构体布局**：`BLOCKCIPHERPARAM`、`ECCPUBLICKEYBLOB`、`ENVELOPEDKEYBLOB`、`DEVINFO` 等在 64 位下会因指针宽度和对齐规则变化而不同，应使用厂商 64 位头文件或按 x64 ABI 重新定义。

### 5.3 同实现别名函数

以下函数名不同，但机器码相同（两套 RVA 一致）：

| 函数 | 同实现函数 | RVA（x86） | RVA（x64） |
| --- | --- | --- | --- |
| `SKF_ECCVerify` | `SKF_ExtECCVerify` | `0x0C220` | `0x0DC90` |
| `SKF_ECCDecrypt` | `SKF_ECCDecryptExWT` | `0x11D40` | `0x16020` |
| `SKF_RSADecrypt` | `SKF_RSADecryptExWT` | `0x12070` | `0x15FF0` |

---

## 6. 使用注意事项

### 6.1 通用

1. **按名字加载。** 导出名没有 `@N` 修饰，可直接 `GetProcAddress(h, "SKF_EnumDev")` 或 `QLibrary::resolve("SKF_EnumDev")`，不需要按序号调用。
2. **序号 92、93 为空槽**（RVA 为 0），不是有效函数，禁止调用。
3. **返回值**：按 SKF 惯例，`SAR_OK = 0` 表示成功，失败返回 `0xA000xxxx` 形式的错误码（具体定义以厂商文档为准）。
4. **部署时明确加载来源**：优先使用应用目录下的 DLL 副本，避免误加载系统目录中的同名 DLL。
5. **同目录依赖 `UKeySC.dll`**：`WTSKFInterface_x64.dll` 运行时会从自身所在目录加载 x64 `UKeySC.dll`；32 位版本需要同目录的 x86 `UKeySC.dll`。缺少该文件时 `SKF_EnumDev` 返回 `0x0F00000B`。
6. **版本资源与签名**：天津赢达信科技有限公司发布的 “CHINA SKF” 4.0.0.0，编译于 2024-11-26。

### 6.2 32 位程序

1. **必须使用 32 位宿主进程。** 32 位 DLL 不能被 64 位程序加载。
2. **调用约定为 `__stdcall`。** 被调用方负责平衡栈；C/C++ 侧使用 `__stdcall`/`WINAPI`，Fortran 侧需按 stdcall 规则声明接口。
3. **数据宽度**：指针、句柄、`ULONG` 均为 4 字节；结构体按 32 位布局。
4. **特殊栈参数**见 5.1（`EncryptInit`/`DecryptInit`、`ExchangeEnveloped`、两个 ECC 协商函数等）。

### 6.3 64 位程序

1. **必须使用 64 位宿主进程。** 64 位 DLL 不能被 32 位程序加载（错误码 193）。
2. **调用约定为 Microsoft x64。** 在 x64 上 `__stdcall` 会被忽略，普通 C/C++ 函数指针即可。
3. **数据宽度**：`LONG`/`ULONG`/`BOOL` 为 4 字节，指针和句柄为 8 字节。
4. **结构体必须按 x64 布局定义**，不能复用 32 位头文件中的二进制布局。
5. **Qt 程序**需使用 64 位 Kit，可通过 `QLibrary` 或 `LoadLibrary` 加载。
6. **`DEVINFO` 布局（`SKF_GetDevInfo`）**：厂家头文件 `SKFDemo/SKFInterface.h` 使用 `#pragma pack(push, 1)` 定义，布局与 GM/T 0016 常见 4 字节 `Version` 布局不同：`Version`（`VERSION{major, minor}`，2 字节，偏移 0）、`Manufacturer@2`、`Issuer@66`、`Label@130`、`SerialNumber@162`、`HWVersion@194`（2 字节 `VERSION`）、`FirmwareVersion@196`（2 字节 `VERSION`）、`AlgSymCap@198`、`AlgAsymCap@202`、`AlgHashCap@206`、`DevAuthAlgId@210`、`TotalSpace@214`、`FreeSpace@218`、`MaxECCBufferSize@222`、`MaxBufferSize@226`、`Reserved[64]@230`，结构体总长 294 字节。

---

## 7. 复现分析方法

```bash
file WTSKFInterface_x86.dll
file WTSKFInterface_x64.dll
objdump -p WTSKFInterface_x86.dll           # PE 头 + 导出表
objdump -p WTSKFInterface_x64.dll
objdump -d -M intel WTSKFInterface_x86.dll  # 32 位函数尾部 ret imm16
sha256sum WTSKFInterface_x86.dll WTSKFInterface_x64.dll
```

导出表统计：两个文件均为 97 个地址表项、95 个具名导出、无转发导出、空序号 92/93；名称/序号映射完全一致。
