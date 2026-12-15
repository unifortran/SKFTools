# SKF 接口测试进度

- 测试日期：2026-12-12
- 测试环境：`WTSKFInterface_x64.dll` + `UKeySC.dll 1.0.7.0`，设备 `769`（nTrust / _TOKEN）
- 标注：`✅ 已测试` = 实际调用并成功返回；未标注 = 尚未测试或尚未封装
- 统计：95 个具名导出；已测试 7 个，GUI 已封装但未测试 10 个，其余 78 个未封装

```text
ordinal base 1 num funcs 97 num names 95
named: 95
ordinal-only: [92, 93]
all ordinals covered 1..97
1 SKF_ChangeDevAuthKey
2 SKF_ChangePIN
3 SKF_ClearSecureState
4 SKF_CloseApplication
5 SKF_CloseContainer
6 SKF_CloseHandle
7 SKF_ConnectDev  ✅ 已测试
8 SKF_CreateApplication
9 SKF_CreateContainer
10 SKF_CreateFile
11 SKF_Decrypt
12 SKF_DecryptFinal
13 SKF_DecryptInit
14 SKF_DecryptUpdate
15 SKF_DeleteApplication
16 SKF_DeleteContainer
17 SKF_DeleteFile
18 SKF_DevAuth
19 SKF_Digest
20 SKF_DigestFinal
21 SKF_DigestInit
22 SKF_DigestUpdate
23 SKF_DisConnectDev  ✅ 已测试
24 SKF_ECCExportSessionKey
25 SKF_ECCSignData
26 SKF_ECCVerify
27 SKF_Encrypt
28 SKF_EncryptFinal
29 SKF_EncryptInit
30 SKF_EncryptUpdate
31 SKF_EnumApplication  ✅ 已测试
32 SKF_EnumContainer
33 SKF_EnumDev  ✅ 已测试
34 SKF_EnumFiles
35 SKF_ExportCertificate
36 SKF_ExportPublicKey
37 SKF_ExtECCDecrypt
38 SKF_ExtECCEncrypt
39 SKF_ExtECCSign
40 SKF_ExtECCVerify
41 SKF_ExtRSAPriKeyOperation
42 SKF_ExtRSAPubKeyOperation
43 SKF_GenECCKeyPair
44 SKF_GenExtRSAKey
45 SKF_GenRSAKeyPair
46 SKF_GenRandom  ✅ 已测试
47 SKF_GenerateAgreementDataAndKeyWithECC
48 SKF_GenerateAgreementDataWithECC
49 SKF_GenerateKeyWithECC
50 SKF_GetDevInfo  ✅ 已测试
51 SKF_GetDevState  ✅ 已测试
52 SKF_GetFileInfo
53 SKF_GetPINInfo
54 SKF_ImportCertificate
55 SKF_ImportECCKeyPair
56 SKF_ImportRSAKeyPair
57 SKF_ImportSessionKey
58 SKF_LockDev
59 SKF_OpenApplication
60 SKF_OpenContainer
61 SKF_RSAExportSessionKey
62 SKF_RSASignData
63 SKF_RSAVerify
64 SKF_ReadFile
65 SKF_SetLabel
66 SKF_SetSymmKey
67 SKF_Transmit
68 SKF_UnblockPIN
69 SKF_UnlockDev
70 SKF_VerifyPIN
71 SKF_WaitForDevEvent
72 SKF_WriteFile
73 SKF_MacInit
74 SKF_Mac
75 SKF_MacUpdate
76 SKF_MacFinal
77 SKF_GetContainerType
78 SKF_CancelWaitForDevEvent
79 SKF_GetSecureState
80 SKF_ImportExtRSAKeyPair
81 SKF_ImportExtECCKeyPair
82 SKF_ECCDecrypt
83 SKF_RSADecrypt
84 SKF_GenECCKeyPairExWT
85 SKF_ECCSignDataExWT
86 SKF_GenRSAKeyPairExWT
87 SKF_RSASignDataExWT
88 SKF_ECCDecryptExWT
89 SKF_RSADecryptExWT
90 SKF_DeleteKeyPairOrCert
91 SKF_RemoteUnblockPIN
94 SKF_ExchangeEnveloped
95 SKF_GenCsr
96 SKF_ECCPrvKeyDecrypt
97 SKF_RSAPrvKeyDecrypt
```

## 已封装但未测试（10 个）

- `SKF_CloseApplication`
- `SKF_CloseContainer`
- `SKF_CreateApplication`
- `SKF_DevAuth`
- `SKF_EnumContainer`
- `SKF_OpenApplication`
- `SKF_OpenContainer`
- `SKF_SetLabel`
- `SKF_VerifyPIN`
- `SKF_GetContainerType`

## 说明

- `SKF_VerifyPIN` 需要正确的 PIN；错误 PIN 会消耗设备重试次数，测试前请确认。
- `SKF_SetLabel` 会写入设备标签，测试前请确认。
- 其余 78 个接口尚未封装到 GUI，需要后续增加调用入口和参数面板。

## 当前进展（2026-12-15）

- 已修正 `SKF_GetDevInfo` 的 DEVINFO 解析：按厂家头文件 `SKFDemo/SKFInterface.h` 的 packed 布局（总长 294 字节）解析全部字段，原始数据完整显示 294 字节；已通过 `--self-test` 与 GUI 截图验证（日志/截图见 `DebugInfo/phase1-self-test.log`、`DebugInfo/phase1-gui.png`）。
- 本阶段修改尚未提交 git。

## 下一步计划

### 阶段 2：已封装接口的健壮性修补与上机测试（优先）

1. 健壮性修补
   - [x] `createApplication()`：默认 `dwCreateFileRights` 改为 `SECURE_ANYONE_ACCOUNT`（0xFF，与 SKFDemo 一致）。
   - [x] `closeCurrentApplication()`：`SKF_CloseApplication` 失败时保留 `m_app`，避免句柄泄漏/状态失同步。
   - [x] `refreshDevices()`：枚举失败时清空旧设备列表并更新 UI，避免设备移除后仍可点击“连接”。
   - [x] `applyLabel()`：校验标签本地编码后字节数最多 31 字节（`Label[32]` 保留结尾 `\0`），给出明确提示。
   - [x] `parseHexBytes()`：兼容 `0x` 前缀输入。
   - [x] `SkfApi` 处理缺失导出函数的返回错误（`-1` 显示“未找到导出函数”），避免界面显示 `0xFFFFFFFF 未知错误码`。
2. DevAuth 便捷流程（待确认）
   - [ ] 评估增加“自动生成认证数据”：`SKF_GenRandom(8)` → `SKF_SetSymmKey(SMS4_ECB, "1234567812345678")` → `SKF_EncryptInit` → `SKF_Encrypt(16 字节)` → `SKF_DevAuth`。
   - [ ] 如允许，按厂家头文件定义 packed 的 `BLOCKCIPHERPARAM`（44 字节）并封装相关接口。
3. 已封装但未测试的 10 个接口上机验证
   - [ ] `SKF_DevAuth`
   - [ ] `SKF_CreateApplication`（会修改设备，测试前确认）
   - [ ] `SKF_OpenApplication` / `SKF_CloseApplication`
   - [ ] `SKF_VerifyPIN`（确认正确 PIN，避免消耗重试次数）
   - [ ] `SKF_EnumContainer` / `SKF_OpenContainer` / `SKF_CloseContainer` / `SKF_GetContainerType`
   - [ ] `SKF_SetLabel`（会改写标签，最后测试）
4. 更新本文件测试状态与接口文档。

### 阶段 3：封装剩余 78 个接口

先做公共 UI/封装基础：
- 通用 Hex/文本输入输出控件、结果复制、写操作确认框。
- 统一 `SKF_CloseHandle` 管理密钥/摘要/MAC 临时句柄。
- 确认 x64 下按值传递的 packed 结构（`BLOCKCIPHERPARAM` 44 字节等）的 ABI 调用方式。
- 所有新接口接入 `SkfApi` 日志追踪。

建议实现顺序（按分类）：
1. 句柄管理（1）：`SKF_CloseHandle`
2. 应用/容器剩余（3）：`SKF_DeleteApplication`、`SKF_CreateContainer`、`SKF_DeleteContainer`
3. 文件管理（6）：`SKF_CreateFile`、`SKF_DeleteFile`、`SKF_EnumFiles`、`SKF_GetFileInfo`、`SKF_ReadFile`、`SKF_WriteFile`
4. 对称运算（8）：`SKF_SetSymmKey`、`SKF_ImportSessionKey`、`SKF_EncryptInit`/`Update`/`Final`/`Encrypt`、`SKF_DecryptInit`/`Update`/`Final`/`Decrypt`（注意 `EncryptInit`/`DecryptInit` 的 `BLOCKCIPHERPARAM` 按值传参）
5. 摘要与 MAC（8）：`SKF_DigestInit`/`Update`/`Final`/`Digest`、`SKF_MacInit`/`Update`/`Final`/`Mac`
6. PIN 与安全状态剩余（6）：`SKF_ChangePIN`、`SKF_GetPINInfo`、`SKF_UnblockPIN`、`SKF_ClearSecureState`、`SKF_GetSecureState`、`SKF_RemoteUnblockPIN`
7. 设备管理剩余（6）：`SKF_LockDev`、`SKF_UnlockDev`、`SKF_Transmit`、`SKF_ChangeDevAuthKey`、`SKF_WaitForDevEvent`、`SKF_CancelWaitForDevEvent`（`WaitForDevEvent` 为阻塞接口，需放到工作线程/可取消）
8. 密钥与证书管理剩余（17）：密钥生成/导入/导出、证书导入导出、会话密钥、CSR、信封交换等
9. RSA 运算（9）与 ECC 运算（14）：签名/验签/加解密/密钥协商/ExWT/私钥解密等

每组接口完成后：
- [ ] `gui/skfapi.h/.cpp` 封装与日志
- [ ] `gui/mainwindow.*` 参数面板与结果输出
- [ ] 只读接口可加入 `--self-test`（避免副作用）
- [ ] 更新本文件与 `doc/WTSKFInterface接口文档.md`

### 阶段 4：发布回归

- [ ] 有设备时执行 `./build.sh`（无设备时使用 `SKFTOOLS_REQUIRE_DEVICE=0`）
- [ ] 检查 `release/` 自检、GUI 冒烟，日志/截图归档到 `DebugInfo/`
- [ ] 更新 `README.md`、`TodoList.md`，确认后再提交 git

### 待确认事项

- `CreateFileRights` 默认值是否改为 0xFF（与 SKFDemo 一致）？
- 是否允许 GUI 自动生成 DevAuth 认证数据（使用 Demo 中的测试密钥流程），还是保持手动输入 Hex？
- 阶段 3 接口优先级是否按上述顺序推进？
