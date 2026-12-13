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
