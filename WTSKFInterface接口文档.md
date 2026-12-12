# WTSKFInterface.dll 接口文档

| 文档信息 | 内容 |
| --- | --- |
| 分析对象 | `WTSKFInterface.dll`（本目录） |
| 生成日期 | 2026-12-12 |
| 分析方法 | PE 头解析、导出表解析、x86 反汇编（objdump）、Authenticode 签名校验 |
| 结论 | **32 位（PE32 / Intel i386）DLL**，共 **95 个可用导出函数** |

---

## 1. 文件与位数结论

**WTSKFInterface.dll 是 32 位 DLL（PE32，Intel i386），不是 64 位 DLL。**

64 位进程不能直接加载本 DLL；宿主程序（以及 Fortran 绑定/测试程序）必须编译为 32 位 x86，或在 64 位系统中通过 32 位代理进程调用。

| 项目 | 值 |
| --- | --- |
| 文件名 | `WTSKFInterface.dll` |
| 文件大小 | 183,592 字节（约 179.3 KiB） |
| SHA-256 | `aa986ec90e0d1f25bea42fb003ddf465da313cd020150fb514292506c941e29f` |
| PE 格式 | PE32（Optional Header Magic `0x010B`） |
| 目标架构 | Intel i386（Machine `0x014C`），32 位 x86 |
| 子系统 | Windows GUI（2） |
| 映像基址 | `0x10000000` |
| 入口点 | RVA `0x000187C7` |
| 链接器版本 | 10.0 |
| 编译时间戳 | 2024-11-26 11:20:49 UTC（北京时间 2024-11-26 19:20:49） |
| 节区 | 5 个：`.text`、`.rdata`、`.data`、`.rsrc`、`.reloc` |
| 安全特性 | ASLR（`DYNAMIC_BASE`）、DEP/NX（`NX_COMPAT`）；带 Authenticode 数字签名 |
| 依赖 DLL | `KERNEL32.dll`、`USER32.dll`、`ADVAPI32.dll` |
| 版本资源 | CompanyName=`CHINA`；ProductName=`CHINA SKF`；FileVersion/ProductVersion=`4.0.0.0`；LegalCopyright=`Copyright ? 2015` |
| 数字签名 | 状态有效；签名者：天津赢达信科技有限公司；颁发者：DigiCert Trusted G4 Code Signing RSA4096 SHA384 2021 CA1 |

---

## 2. 导出接口总览

| 项目 | 值 |
| --- | --- |
| 导出模块名 | `WTSKFInterface.dll` |
| 序号基（Ordinal Base） | 1 |
| 导出地址表项数（NumberOfFunctions） | 97 |
| 具名导出数（NumberOfNames） | 95 |
| 实际可调用函数数 | **95** |
| 空序号 | **92、93**（导出地址为 `0x00000000`，未使用，不可调用） |
| 导出名修饰 | 无 `@N` 后缀（按 `.def`/纯名字导出） |
| 调用约定 | **`__stdcall`（WINAPI）**：所有函数均以 `ret imm16` 结尾，由被调用方清理栈 |
| 返回类型 | 按 SKF 接口惯例为 `LONG`（32 位有符号）；成功为 `SAR_OK`（0），错误码形如 `0xA000xxxx` |
| 指针/句柄宽度 | 32 位（`DEVHANDLE`、`HCONTAINER`、`HANDLE` 均为 4 字节不透明句柄） |

> 说明：调用约定是从每个导出函数的机器码尾部 `ret imm16` 指令确认的，不是推测。`SKF_CancelWaitForDevEvent` 是一条无参跳转桩（thunk），同样属于 stdcall 无参函数。

### 2.1 分类统计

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

> “标准/厂商扩展”按函数名与 GM/T 0016-2012 常见 SKF 接口集的对应关系整理，仅作分类参考；具体参数定义最终以厂商头文件为准。带 `ExWT`、`Decrypt`、`PrvKeyDecrypt`、`Ext...KeyPair`、`GenCsr`、`ExchangeEnveloped`、`DeleteKeyPairOrCert`、`RemoteUnblockPIN`、`GetSecureState` 的接口属于厂商扩展。

---

## 3. 完整导出函数表

列说明：

- **序号**：PE 导出序号（Ordinal），可用于 `GetProcAddress(h, MAKEINTRESOURCEA(n))`。
- **RVA**：函数相对映像基址的地址；实际地址 = `0x10000000 + RVA`（若未被重定位）。
- **栈参数字节**：从函数尾部 `ret imm16` 提取，表示 32 位 stdcall 下该函数占用的参数字节数。
- **折算参数个数**：栈参数字节 ÷ 4，供参考；**若函数按值传递结构体，该数字会大于实际参数个数**（例如 `SKF_EncryptInit`/`SKF_DecryptInit` 的 48 字节中含 44 字节的 `BLOCKCIPHERPARAM` 结构体）。
- **来源/备注**：标准风格接口、厂商扩展、同实现别名、空槽等。

| 序号 | 函数名 | RVA | 栈参数字节 | 折算参数个数 | 分类 | 来源/备注 |
| ---: | --- | --- | ---: | ---: | --- | --- |
| 1 | `SKF_ChangeDevAuthKey` | `0x03EE0` | 12 | 3 | 设备管理 | 标准 |
| 2 | `SKF_ChangePIN` | `0x043B0` | 20 | 5 | PIN 与安全状态 | 标准 |
| 3 | `SKF_ClearSecureState` | `0x05700` | 4 | 1 | PIN 与安全状态 | 标准 |
| 4 | `SKF_CloseApplication` | `0x06600` | 4 | 1 | 应用管理 | 标准 |
| 5 | `SKF_CloseContainer` | `0x084B0` | 4 | 1 | 容器管理 | 标准 |
| 6 | `SKF_CloseHandle` | `0x11680` | 4 | 1 | 句柄管理 | 标准 |
| 7 | `SKF_ConnectDev` | `0x03080` | 8 | 2 | 设备管理 | 标准 |
| 8 | `SKF_CreateApplication` | `0x05720` | 32 | 8 | 应用管理 | 标准 |
| 9 | `SKF_CreateContainer` | `0x07950` | 12 | 3 | 容器管理 | 标准 |
| 10 | `SKF_CreateFile` | `0x067C0` | 20 | 5 | 文件管理 | 标准 |
| 11 | `SKF_Decrypt` | `0x0F030` | 20 | 5 | 对称运算 | 标准 |
| 12 | `SKF_DecryptFinal` | `0x0FBC0` | 12 | 3 | 对称运算 | 标准 |
| 13 | `SKF_DecryptInit` | `0x0ED20` | 48 | 12 | 对称运算 | 标准；含按值传递的 BLOCKCIPHERPARAM（44 字节） |
| 14 | `SKF_DecryptUpdate` | `0x0F640` | 20 | 5 | 对称运算 | 标准 |
| 15 | `SKF_DeleteApplication` | `0x06180` | 8 | 2 | 应用管理 | 标准 |
| 16 | `SKF_DeleteContainer` | `0x07F50` | 8 | 2 | 容器管理 | 标准 |
| 17 | `SKF_DeleteFile` | `0x06AC0` | 8 | 2 | 文件管理 | 标准 |
| 18 | `SKF_DevAuth` | `0x04090` | 12 | 3 | 设备管理 | 标准 |
| 19 | `SKF_Digest` | `0x106F0` | 20 | 5 | 摘要与 MAC | 标准 |
| 20 | `SKF_DigestFinal` | `0x10960` | 12 | 3 | 摘要与 MAC | 标准 |
| 21 | `SKF_DigestInit` | `0x10060` | 24 | 6 | 摘要与 MAC | 标准 |
| 22 | `SKF_DigestUpdate` | `0x10940` | 12 | 3 | 摘要与 MAC | 标准 |
| 23 | `SKF_DisConnectDev` | `0x03240` | 4 | 1 | 设备管理 | 标准 |
| 24 | `SKF_ECCExportSessionKey` | `0x0B6A0` | 20 | 5 | ECC 运算 | 标准 |
| 25 | `SKF_ECCSignData` | `0x0B210` | 16 | 4 | ECC 运算 | 标准 |
| 26 | `SKF_ECCVerify` | `0x0C220` | 20 | 5 | ECC 运算 | 标准 |
| 27 | `SKF_Encrypt` | `0x0DEC0` | 20 | 5 | 对称运算 | 标准 |
| 28 | `SKF_EncryptFinal` | `0x0E990` | 12 | 3 | 对称运算 | 标准 |
| 29 | `SKF_EncryptInit` | `0x0DB80` | 48 | 12 | 对称运算 | 标准；含按值传递的 BLOCKCIPHERPARAM（44 字节） |
| 30 | `SKF_EncryptUpdate` | `0x0E450` | 20 | 5 | 对称运算 | 标准 |
| 31 | `SKF_EnumApplication` | `0x05C50` | 12 | 3 | 应用管理 | 标准 |
| 32 | `SKF_EnumContainer` | `0x086A0` | 12 | 3 | 容器管理 | 标准 |
| 33 | `SKF_EnumDev` | `0x03060` | 12 | 3 | 设备管理 | 标准 |
| 34 | `SKF_EnumFiles` | `0x06CE0` | 12 | 3 | 文件管理 | 标准 |
| 35 | `SKF_ExportCertificate` | `0x09120` | 16 | 4 | 密钥与证书管理 | 标准 |
| 36 | `SKF_ExportPublicKey` | `0x0CD80` | 16 | 4 | 密钥与证书管理 | 标准 |
| 37 | `SKF_ExtECCDecrypt` | `0x0BCF0` | 20 | 5 | ECC 运算 | 标准 |
| 38 | `SKF_ExtECCEncrypt` | `0x0BA20` | 20 | 5 | ECC 运算 | 标准 |
| 39 | `SKF_ExtECCSign` | `0x0BFC0` | 20 | 5 | ECC 运算 | 标准 |
| 40 | `SKF_ExtECCVerify` | `0x0C220` | 20 | 5 | ECC 运算 | 标准；与 SKF_ECCVerify 同实现（RVA 0xC220） |
| 41 | `SKF_ExtRSAPriKeyOperation` | `0x0A920` | 24 | 6 | RSA 运算 | 标准 |
| 42 | `SKF_ExtRSAPubKeyOperation` | `0x0A680` | 24 | 6 | RSA 运算 | 标准 |
| 43 | `SKF_GenECCKeyPair` | `0x0AC50` | 12 | 3 | 密钥与证书管理 | 标准 |
| 44 | `SKF_GenExtRSAKey` | `0x095A0` | 12 | 3 | 密钥与证书管理 | 标准 |
| 45 | `SKF_GenRSAKeyPair` | `0x09750` | 12 | 3 | 密钥与证书管理 | 标准 |
| 46 | `SKF_GenRandom` | `0x093B0` | 12 | 3 | 密钥与证书管理 | 标准 |
| 47 | `SKF_GenerateAgreementDataAndKeyWithECC` | `0x0C570` | 40 | 10 | ECC 运算 | 标准 |
| 48 | `SKF_GenerateAgreementDataWithECC` | `0x0C250` | 24 | 6 | ECC 运算 | 标准；实测 24 字节栈参数（6 个双字） |
| 49 | `SKF_GenerateKeyWithECC` | `0x0C9F0` | 24 | 6 | ECC 运算 | 标准；实测 24 字节栈参数（6 个双字） |
| 50 | `SKF_GetDevInfo` | `0x03850` | 8 | 2 | 设备管理 | 标准 |
| 51 | `SKF_GetDevState` | `0x032E0` | 8 | 2 | 设备管理 | 标准 |
| 52 | `SKF_GetFileInfo` | `0x06ED0` | 12 | 3 | 文件管理 | 标准 |
| 53 | `SKF_GetPINInfo` | `0x04880` | 20 | 5 | PIN 与安全状态 | 标准 |
| 54 | `SKF_ImportCertificate` | `0x08980` | 16 | 4 | 密钥与证书管理 | 标准 |
| 55 | `SKF_ImportECCKeyPair` | `0x0AE90` | 8 | 2 | 密钥与证书管理 | 标准 |
| 56 | `SKF_ImportRSAKeyPair` | `0x099E0` | 24 | 6 | 密钥与证书管理 | 标准 |
| 57 | `SKF_ImportSessionKey` | `0x0D3A0` | 20 | 5 | 密钥与证书管理 | 标准 |
| 58 | `SKF_LockDev` | `0x03C00` | 8 | 2 | 设备管理 | 标准 |
| 59 | `SKF_OpenApplication` | `0x06360` | 12 | 3 | 应用管理 | 标准 |
| 60 | `SKF_OpenContainer` | `0x08000` | 12 | 3 | 容器管理 | 标准 |
| 61 | `SKF_RSAExportSessionKey` | `0x0A2F0` | 24 | 6 | RSA 运算 | 标准 |
| 62 | `SKF_RSASignData` | `0x09D00` | 20 | 5 | RSA 运算 | 标准 |
| 63 | `SKF_RSAVerify` | `0x09FE0` | 24 | 6 | RSA 运算 | 标准 |
| 64 | `SKF_ReadFile` | `0x071E0` | 24 | 6 | 文件管理 | 标准 |
| 65 | `SKF_SetLabel` | `0x03550` | 8 | 2 | 设备管理 | 标准 |
| 66 | `SKF_SetSymmKey` | `0x0D830` | 16 | 4 | 密钥与证书管理 | 标准 |
| 67 | `SKF_Transmit` | `0x03D90` | 20 | 5 | 设备管理 | 标准 |
| 68 | `SKF_UnblockPIN` | `0x05200` | 16 | 4 | PIN 与安全状态 | 标准 |
| 69 | `SKF_UnlockDev` | `0x03D20` | 4 | 1 | 设备管理 | 标准 |
| 70 | `SKF_VerifyPIN` | `0x04BC0` | 16 | 4 | PIN 与安全状态 | 标准 |
| 71 | `SKF_WaitForDevEvent` | `0x02D70` | 12 | 3 | 设备管理 | 标准 |
| 72 | `SKF_WriteFile` | `0x075F0` | 20 | 5 | 文件管理 | 标准 |
| 73 | `SKF_MacInit` | `0x10980` | 12 | 3 | 摘要与 MAC | 标准 |
| 74 | `SKF_Mac` | `0x10CF0` | 20 | 5 | 摘要与 MAC | 标准 |
| 75 | `SKF_MacUpdate` | `0x11090` | 12 | 3 | 摘要与 MAC | 标准 |
| 76 | `SKF_MacFinal` | `0x11440` | 12 | 3 | 摘要与 MAC | 标准 |
| 77 | `SKF_GetContainerType` | `0x08960` | 8 | 2 | 容器管理 | 标准 |
| 78 | `SKF_CancelWaitForDevEvent` | `0x02D90` | 0 | 0 | 设备管理 | 标准 |
| 79 | `SKF_GetSecureState` | `0x116D0` | 12 | 3 | PIN 与安全状态 | 厂商扩展 |
| 80 | `SKF_ImportExtRSAKeyPair` | `0x119F0` | 12 | 3 | 密钥与证书管理 | 厂商扩展 |
| 81 | `SKF_ImportExtECCKeyPair` | `0x11770` | 16 | 4 | 密钥与证书管理 | 厂商扩展 |
| 82 | `SKF_ECCDecrypt` | `0x11D40` | 20 | 5 | ECC 运算 | 厂商扩展 |
| 83 | `SKF_RSADecrypt` | `0x12070` | 24 | 6 | RSA 运算 | 厂商扩展 |
| 84 | `SKF_GenECCKeyPairExWT` | `0x120A0` | 16 | 4 | 密钥与证书管理 | 厂商扩展 |
| 85 | `SKF_ECCSignDataExWT` | `0x125E0` | 20 | 5 | ECC 运算 | 厂商扩展 |
| 86 | `SKF_GenRSAKeyPairExWT` | `0x12300` | 16 | 4 | 密钥与证书管理 | 厂商扩展 |
| 87 | `SKF_RSASignDataExWT` | `0x12860` | 24 | 6 | RSA 运算 | 厂商扩展 |
| 88 | `SKF_ECCDecryptExWT` | `0x11D40` | 20 | 5 | ECC 运算 | 厂商扩展；与 SKF_ECCDecrypt 同实现（RVA 0x11D40） |
| 89 | `SKF_RSADecryptExWT` | `0x12070` | 24 | 6 | RSA 运算 | 厂商扩展；与 SKF_RSADecrypt 同实现（RVA 0x12070） |
| 90 | `SKF_DeleteKeyPairOrCert` | `0x12B50` | 12 | 3 | 密钥与证书管理 | 厂商扩展 |
| 91 | `SKF_RemoteUnblockPIN` | `0x12DE0` | 16 | 4 | PIN 与安全状态 | 厂商扩展 |
| 92 | —（空槽） | `0x00000000` | — | — | — | 导出地址为 0，不可调用 |
| 93 | —（空槽） | `0x00000000` | — | — | — | 导出地址为 0，不可调用 |
| 94 | `SKF_ExchangeEnveloped` | `0x12FE0` | 148 | 37 | 密钥与证书管理 | 厂商扩展；栈参数 148 字节，含按值传递的大结构 |
| 95 | `SKF_GenCsr` | `0x150B0` | 16 | 4 | 密钥与证书管理 | 厂商扩展 |
| 96 | `SKF_ECCPrvKeyDecrypt` | `0x15400` | 16 | 4 | ECC 运算 | 厂商扩展 |
| 97 | `SKF_RSAPrvKeyDecrypt` | `0x153D0` | 20 | 5 | RSA 运算 | 厂商扩展 |

---

## 4. 使用注意事项

1. **必须使用 32 位宿主进程。** 本 DLL 为 PE32/i386，64 位程序直接 `LoadLibrary` 会失败（错误码 193，`ERROR_BAD_EXE_FORMAT`）。
2. **按名字调用。** 导出名没有 `@N` 修饰，可直接 `GetProcAddress(hDll, "SKF_EnumDev")`；不需要按序号调用。
3. **调用约定为 `__stdcall`。** 被调用方负责平衡栈；C/C++ 侧使用 `__stdcall`/`WINAPI`，Fortran 侧需按 stdcall 规则声明接口。参数均为 32 位宽度（指针、句柄、`ULONG` 均为 4 字节）。
4. **序号 92、93 为空槽**（RVA 为 0），不是有效函数，禁止调用。
5. **别名函数**（同一份机器码，仅导出名不同）：
   - `SKF_ExtECCVerify` ≡ `SKF_ECCVerify`（RVA `0xC220`）
   - `SKF_ECCDecryptExWT` ≡ `SKF_ECCDecrypt`（RVA `0x11D40`）
   - `SKF_RSADecryptExWT` ≡ `SKF_RSADecrypt`（RVA `0x12070`）
6. **两个 ECC 协商函数的实测栈参数为 24 字节（6 个双字）**：`SKF_GenerateAgreementDataWithECC`、`SKF_GenerateKeyWithECC`。这与常见 GM/T 0016 头文件中的 7 参数/5 参数原型可能不一致，封装时请以实测字节数为准，并优先参考厂商提供的头文件。
7. **`SKF_EncryptInit` / `SKF_DecryptInit` 的 48 字节栈参数**中包含按值传递的 `BLOCKCIPHERPARAM` 结构体（44 字节，通常为 `BYTE IV[32] + ULONG IVLen + ULONG PaddingType + ULONG FeedBitLen`），不是 12 个独立参数。
8. **`SKF_ExchangeEnveloped` 的 148 字节栈参数**很可能是多个按值传递的结构体（如 `ENVELOPEDKEYBLOB` 等），具体字段需参考厂商文档。
9. **返回值**：按 SKF 惯例，`SAR_OK = 0` 表示成功，失败返回 `0xA000xxxx` 形式的错误码（具体错误码定义以厂商文档为准）。
10. **版本资源与签名**表明该 DLL 为第三方（天津赢达信科技有限公司）发布的 “CHINA SKF” 4.0.0.0 版本，编译于 2024-11-26。

---

## 5. 复现分析方法

```bash
file WTSKFInterface.dll                 # PE32 executable ... Intel i386
objdump -p WTSKFInterface.dll           # PE 头 + 导出表
objdump -d -M intel WTSKFInterface.dll  # 反汇编，检查 ret imm16
sha256sum WTSKFInterface.dll
```

函数尾部的 `ret imm16` 给出 stdcall 参数字节数；例如 `SKF_EnumDev` 以 `ret 0x0C` 结尾，对应 12 字节（3 个 32 位参数），与其标准原型一致。
