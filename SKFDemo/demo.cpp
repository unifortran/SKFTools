#include <stdio.h>
#include <windows.h>
#include <stdlib.h>
#include "SKFError.h"
#include "SKFInterface.h"
#include "StrToHexTest.h"

#ifdef __cplusplus
extern "C"{
#endif

	ULONG(DEVAPI *SKF_EnumDev)(BOOL bPresent, LPSTR szNameList, ULONG *pulSize) = NULL;
	ULONG(DEVAPI *SKF_ConnectDev)(LPSTR szName, DEVHANDLE *phDev) = NULL;
	ULONG(DEVAPI *SKF_GetDevInfo)(DEVHANDLE hDev, DEVINFO *pDevInfo) = NULL;
	ULONG(DEVAPI *SKF_EnumApplication)(DEVHANDLE hDev, LPSTR szAppName, ULONG *pulSize) = NULL;
	ULONG(DEVAPI *SKF_OpenApplication)(DEVHANDLE hDev, LPSTR szAppName, HAPPLICATION *phApplication) = NULL;
	ULONG(DEVAPI *SKF_EnumContainer)(HAPPLICATION hApplication, LPSTR szContainerName, ULONG *pulSize) = NULL;
	ULONG(DEVAPI *SKF_CreateContainer)(HAPPLICATION hApplication, LPSTR szContainerName, HCONTAINER* phContainer) = NULL; 
	ULONG(DEVAPI *SKF_GenECCKeyPair)(HCONTAINER hContainer, ULONG ulAlgId, ECCPUBLICKEYBLOB* pBlob) = NULL;  //生成ECC签名密钥对
	ULONG(DEVAPI *SKF_ImportECCKeyPair)(HCONTAINER hContainer, PENVELOPEDKEYBLOB pEnvelopedKeyBlob) = NULL; //导入加密密钥对
	ULONG(DEVAPI *SKF_OpenContainer)(HAPPLICATION hApplication, LPSTR szContainerName, HCONTAINER *phContainer) = NULL;
	ULONG(DEVAPI *SKF_GetContainerType)(HCONTAINER hContainer, ULONG *pulContainerType) = NULL;
	ULONG(DEVAPI *SKF_VerifyPIN)(HAPPLICATION hApplication, ULONG  ulPINType, LPSTR szPIN, ULONG *pulRetryCount) = NULL;
	ULONG(DEVAPI *SKF_ECCSignData)(HCONTAINER hContainer, BYTE *pbData, ULONG  ulDataLen, PECCSIGNATUREBLOB pSignature) = NULL;
	ULONG(DEVAPI *SKF_ExportPublicKey)(HCONTAINER hContainer, BOOL bSignFlag, BYTE* pbBlob, ULONG* pulBlobLen) = NULL;
	ULONG(DEVAPI *SKF_ExtECCVerify)(DEVHANDLE hDev, ECCPUBLICKEYBLOB*  pECCPubKeyBlob, BYTE* pbData, ULONG ulDataLen, PECCSIGNATUREBLOB pSignature) = NULL;
	ULONG(DEVAPI *SKF_ExtECCEncrypt)(DEVHANDLE hDev, ECCPUBLICKEYBLOB*  pECCPubKeyBlob, BYTE* pbPlainText, ULONG ulPlainTextLen, PECCCIPHERBLOB pCipherText) = NULL;
	ULONG(DEVAPI *SKF_DigestInit)(DEVHANDLE hDev, ULONG ulAlgID, ECCPUBLICKEYBLOB *pPubKey, unsigned char *pucID, ULONG ulIDLen, HANDLE *phHash) = NULL;
	ULONG(DEVAPI *SKF_Digest)(HANDLE hHash, BYTE *pbData, ULONG ulDataLen, BYTE *pbHashData, ULONG *pulHashLen) = NULL;
	ULONG(DEVAPI *SKF_CloseContainer)(HCONTAINER hContainer) = NULL;
	ULONG(DEVAPI *SKF_CloseApplication)(HAPPLICATION hApplication) = NULL;
	ULONG(DEVAPI *SKF_DisConnectDev)(DEVHANDLE hDev) = NULL;
	ULONG(DEVAPI *SKF_CloseHandle)(HANDLE hHandle) = NULL;

	ULONG(DEVAPI *SKF_CreateFile)(HAPPLICATION hApplication, LPSTR szFileName, ULONG ulFileSize, ULONG ulReadRights, ULONG ulWriteRights) = NULL;
	ULONG(DEVAPI *SKF_DeleteFile)(HAPPLICATION hApplication, LPSTR szFileName) = NULL;
	ULONG(DEVAPI *SKF_EnumFiles)(HAPPLICATION hApplication, LPSTR szFileList, ULONG *pulSize) = NULL;
	ULONG(DEVAPI *SKF_GetFileInfo)(HAPPLICATION hApplication, LPSTR szFileName, FILEATTRIBUTE *pFileInfo) = NULL;
	ULONG(DEVAPI *SKF_ReadFile)(HAPPLICATION hApplication, LPSTR szFileName, ULONG ulOffset, ULONG ulSize, BYTE * pbOutData, ULONG *pulSize) = NULL;
	ULONG(DEVAPI *SKF_WriteFile)(HAPPLICATION hApplication, LPSTR szFileName, ULONG  ulOffset, BYTE *pbInData, ULONG ulSize) = NULL;

	ULONG(DEVAPI *SKF_EncryptInit)(HANDLE hKey, BLOCKCIPHERPARAM EncryptParam) = NULL;
	ULONG(DEVAPI *SKF_Encrypt)(HANDLE hKey, BYTE* pbData, ULONG ulDataLen, BYTE* pbEncryptedData, ULONG* pulEncryptedLen) = NULL;  
	ULONG(DEVAPI *SKF_DecryptInit)(HANDLE hKey, BLOCKCIPHERPARAM DecryptParam) = NULL; 
	ULONG(DEVAPI *SKF_Decrypt)(HANDLE hKey, BYTE * pbEncryptedData, ULONG
		ulEncryptedLen, BYTE * pbData, ULONG * pulDataLen) = NULL;					
	ULONG(DEVAPI *SKF_SetSymmKey)(DEVHANDLE hDev, BYTE* pbKey, ULONG
		ulAlgID, HANDLE* phKey) = NULL;													
	ULONG(DEVAPI *SKF_EncryptUpdate)(HANDLE hKey, BYTE * pbData, ULONG ulDataLen,
		BYTE *pbEncryptedData, ULONG *pulEncryptedLen) = NULL;							
	ULONG(DEVAPI *SKF_EncryptFinal)(HANDLE hKey, BYTE *pbEncryptedData, ULONG
		*ulEncryptedDataLen) = NULL;													
	ULONG(DEVAPI *SKF_DecryptUpdate)(HANDLE hKey, BYTE * pbEncryptedData, ULONG
		ulEncryptedLen, BYTE * pbData, ULONG * pulDataLen) = NULL;                   
	ULONG(DEVAPI *SKF_DecryptFinal)(HANDLE hKey, BYTE *pbDecryptedData, ULONG
		*pulDecryptedDataLen) = NULL;													

	ULONG(DEVAPI *SKF_GenRSAKeyPair)(HCONTAINER hContainer, ULONG ulBitsLen
		, RSAPUBLICKEYBLOB *pBlob) = NULL;                                      
	ULONG(DEVAPI *SKF_RSASignData)(HCONTAINER hContainer, BYTE *pbData, ULONG
		ulDataLen, BYTE *pbSignature, ULONG *pulSignLen) = NULL;					
	ULONG(DEVAPI *SKF_RSAVerify)(DEVHANDLE hDev, RSAPUBLICKEYBLOB*
		pRSAPubKeyBlob, BYTE *pbData, ULONG ulDataLen, BYTE *pbSignature, ULONG
		ulSignLen) = NULL;															
	ULONG(DEVAPI *SKF_ECCExportSessionKey)(HCONTAINER hContainer, ULONG ulAlgId,
		ECCPUBLICKEYBLOB *pPubKey, PECCCIPHERBLOB pData, HANDLE *phSessionKey) = NULL; 

	ULONG(DEVAPI *SKF_ImportSessionKey)(HCONTAINER hContainer, ULONG
		ulAlgId, BYTE *pbWrapedData, ULONG ulWrapedLen, HANDLE *phKey) = NULL;         

	ULONG(DEVAPI *SKF_GenECCKeyPairExWT)(HCONTAINER hContainer, BOOL bSignFlag, ULONG ulAlgId, ECCPUBLICKEYBLOB *pBlob) = NULL;																	    //生成ECC加密密钥

	ULONG(DEVAPI *SKF_CreateApplication)(DEVHANDLE hDev, LPSTR szAppName, LPSTR
		szAdminPin, DWORD dwAdminPinRetryCount, LPSTR szUserPin, DWORD
		dwUserPinRetryCount, DWORD dwCreateFileRights, HAPPLICATION *phApplication) = NULL;  

	ULONG(DEVAPI *SKF_GenRandom)(DEVHANDLE hDev, BYTE *pbRandom, ULONG
		ulRandomLen) = NULL;																

	ULONG(DEVAPI *SKF_DevAuth)(DEVHANDLE hDev, BYTE *pbAuthData, ULONG ulLen) = NULL;      

	ULONG(DEVAPI *SKF_ChangeDevAuthKey)(DEVHANDLE hDev, BYTE *pbKeyValue, ULONG ulKeyLen) = NULL; 

	ULONG(DEVAPI *SKF_GenExtRSAKey)(DEVHANDLE hDev, ULONG ulBitsLen,
		RSAPRIVATEKEYBLOB *pBlob) = NULL;												

	ULONG(DEVAPI *SKF_ExtRSAPriKeyOperation)(DEVHANDLE hDev,
		RSAPRIVATEKEYBLOB* pRSAPriKeyBlob, BYTE* pbInput, ULONG ulInputLen,
		BYTE* pbOutput, ULONG* pulOutputLen) = NULL;										

	ULONG(DEVAPI *SKF_ExtRSAPubKeyOperation)(DEVHANDLE hDev,
		RSAPUBLICKEYBLOB* pRSAPubKeyBlob, BYTE* pbInput, ULONG ulInputLen,
		BYTE* pbOutput, ULONG* pulOutputLen) = NULL;                                   	
	ULONG(DEVAPI *SKF_ChangePIN)(HAPPLICATION hApplication, ULONG ulPINType,
		LPSTR szOldPin, LPSTR szNewPin, ULONG *pulRetryCount) = NULL;						
	ULONG (DEVAPI *SKF_MacInit)(HANDLE hKey, BLOCKCIPHERPARAM* pMacParam, HANDLE
		*phMac) = NULL;																	
	ULONG (DEVAPI *SKF_Mac)(HANDLE hMac, BYTE* pbData, ULONG ulDataLen, BYTE
		*pbMacData, ULONG *pulMacLen) = NULL;											    
	ULONG (DEVAPI *SKF_MacUpdate)(HANDLE hMac, BYTE * pbData, ULONG ulDataLen) = NULL;		
	ULONG (DEVAPI *SKF_MacFinal)(HANDLE hMac, BYTE *pbMacData, ULONG
		*pulMacDataLen) = NULL;																
	ULONG (DEVAPI *SKF_DigestUpdate)(HANDLE hHash, BYTE *pbData, ULONG
		ulDataLen) = NULL;																	
	ULONG (DEVAPI *SKF_DigestFinal)(HANDLE hHash, BYTE *pHashData, ULONG
		*pulHashLen) = NULL;
	ULONG (DEVAPI *SKF_RSAExportSessionKey)(HCONTAINER hContainer, ULONG ulAlgId,
		RSAPUBLICKEYBLOB *pPubKey, BYTE *pbData, ULONG *pulDataLen, HANDLE
		*phSessionKey) = NULL;																
	ULONG (DEVAPI *SKF_ImportRSAKeyPair)(HCONTAINER hContainer, ULONG ulSymAlgId,BYTE *pbWrappedKey, ULONG ulWrappedKeyLen,BYTE *pbEncryptedData, ULONG ulEncryptedDataLen) = NULL;			  //导入RSA密钥对

	ULONG (DEVAPI *SKF_WaitForDevEvent)(LPSTR szDevName, ULONG *pulDevNameLen, ULONG
		*pulEvent) = NULL;													  
	ULONG(DEVAPI *SKF_CancelWaitForDevEvent)() = NULL;							
	ULONG(DEVAPI *SKF_GetDevState)(LPSTR szDevName, ULONG *pulDevState) = NULL; 
	ULONG(DEVAPI *SKF_SetLabel)(DEVHANDLE hDev, LPSTR szLabel) = NULL;        
	ULONG(DEVAPI *SKF_LockDev)(DEVHANDLE hDev, ULONG ulTimeOut) = NULL;        
	ULONG(DEVAPI *SKF_UnlockDev)(DEVHANDLE hDev) = NULL;						
	ULONG(DEVAPI *SKF_Transmit)(DEVHANDLE hDev, BYTE* pbCommand, ULONG
		ulCommandLen, BYTE* pbData, ULONG* pulDataLen) = NULL;				
	ULONG(DEVAPI *SKF_GetPINInfo)(HAPPLICATION hApplication, ULONG ulPINType,
		ULONG *pulMaxRetryCount, ULONG *pulRemainRetryCount, BOOL *pbDefaultPin) = NULL; 
	ULONG(DEVAPI *SKF_UnblockPIN)(HAPPLICATION hApplication, LPSTR szAdminPIN,
		LPSTR szNewUserPIN, ULONG *pulRetryCount) = NULL;							
	ULONG(DEVAPI *SKF_DeleteApplication)(DEVHANDLE hDev, LPSTR szAppName) = NULL;   
	ULONG(DEVAPI *SKF_DeleteContainer)(HAPPLICATION hApplication, LPSTR
		szContainerName) = NULL;													
	ULONG(DEVAPI *SKF_ImportCertificate)(HCONTAINER hContainer, BOOL bSignFlag,
		BYTE* pbCert, ULONG ulCertLen) = NULL;                                    
	ULONG(DEVAPI *SKF_ExportCertificate)(HCONTAINER hContainer, BOOL bSignFlag,
		BYTE* pbCert, ULONG *pulCertLen) = NULL;		
#ifdef __cplusplus
}	
#endif

HMODULE hDll;//声明用来加载dll的句柄

// 动态加载dll
bool loadDll()
{
	hDll = LoadLibraryA("WTSKFInterface.dll");//动态加载DLL模块句柄
	if (hDll)
	{
		// 枚举设备
		(FARPROC&)SKF_EnumDev = GetProcAddress(hDll, "SKF_EnumDev");
		if (!SKF_EnumDev) return false;
		// 连接设备
		(FARPROC&)SKF_ConnectDev = GetProcAddress(hDll, "SKF_ConnectDev");
		if (!SKF_ConnectDev) return false;
		(FARPROC&)SKF_GetDevInfo = GetProcAddress(hDll, "SKF_GetDevInfo");
		if (!SKF_GetDevInfo) return false;
		// 枚举应用
		(FARPROC&)SKF_EnumApplication = GetProcAddress(hDll, "SKF_EnumApplication");
		if (!SKF_EnumApplication) return false;
		// 打开应用
		(FARPROC&)SKF_OpenApplication = GetProcAddress(hDll, "SKF_OpenApplication");
		if (!SKF_OpenApplication) return false;
		// 枚举容器
		(FARPROC&)SKF_EnumContainer = GetProcAddress(hDll, "SKF_EnumContainer");
		if (!SKF_EnumContainer) return false;
		// 打开容器
		(FARPROC&)SKF_OpenContainer = GetProcAddress(hDll, "SKF_OpenContainer");
		if (!SKF_OpenContainer) return false;
		// 创建容器
		(FARPROC&)SKF_CreateContainer = GetProcAddress(hDll, "SKF_CreateContainer");
		if (!SKF_CreateContainer) return false;
		//生成ECC签名密钥对 
		(FARPROC&)SKF_GenECCKeyPair = GetProcAddress(hDll, "SKF_GenECCKeyPair");
		if (!SKF_GenECCKeyPair) return false;
		//导入ECC加密密钥对
		(FARPROC&)SKF_ImportECCKeyPair = GetProcAddress(hDll, "SKF_ImportECCKeyPair");
		if (!SKF_ImportECCKeyPair) return false;
		// 获取容器类型
		(FARPROC&)SKF_GetContainerType = GetProcAddress(hDll, "SKF_GetContainerType");
		if (!SKF_GetContainerType) return false;
		// 校验PIN
		(FARPROC&)SKF_VerifyPIN = GetProcAddress(hDll, "SKF_VerifyPIN");
		if (!SKF_VerifyPIN) return false;
		// ECC签名
		(FARPROC&)SKF_ECCSignData = GetProcAddress(hDll, "SKF_ECCSignData");
		if (!SKF_ECCSignData) return false;
		// 导出公钥
		(FARPROC&)SKF_ExportPublicKey = GetProcAddress(hDll, "SKF_ExportPublicKey");
		if (!SKF_ExportPublicKey) return false;
		// ECC外来公钥验签
		(FARPROC&)SKF_ExtECCVerify = GetProcAddress(hDll, "SKF_ExtECCVerify");
		if (!SKF_ExtECCVerify) return false;
		// ECC外来公钥加密
		(FARPROC&)SKF_ExtECCEncrypt = GetProcAddress(hDll, "SKF_ExtECCEncrypt");
		if (!SKF_ExtECCEncrypt) return false;
		// 密码杂凑初始化
		(FARPROC&)SKF_DigestInit = GetProcAddress(hDll, "SKF_DigestInit");
		if (!SKF_DigestInit) return false;
		// 单组数据密码杂凑
		(FARPROC&)SKF_Digest = GetProcAddress(hDll, "SKF_Digest");
		if (!SKF_Digest) return false;
		// 关闭容器
		(FARPROC&)SKF_CloseContainer = GetProcAddress(hDll, "SKF_CloseContainer");
		if (!SKF_CloseContainer) return false;
		// 关闭容器
		(FARPROC&)SKF_CloseApplication = GetProcAddress(hDll, "SKF_CloseApplication");
		if (!SKF_CloseApplication) return false;
		// 断开连接
		(FARPROC&)SKF_DisConnectDev = GetProcAddress(hDll, "SKF_DisConnectDev");
		if (!SKF_DisConnectDev) return false;
		// 断开连接
		(FARPROC&)SKF_CloseHandle = GetProcAddress(hDll, "SKF_CloseHandle");
		if (!SKF_CloseHandle) return false;

		(FARPROC&)SKF_CreateFile = GetProcAddress(hDll, "SKF_CreateFile");
		if (!SKF_CreateFile) return false;

		(FARPROC&)SKF_DeleteFile = GetProcAddress(hDll, "SKF_DeleteFile");
		if (!SKF_DeleteFile) return false;

		(FARPROC&)SKF_EnumFiles = GetProcAddress(hDll, "SKF_EnumFiles");
		if (!SKF_EnumFiles) return false;

		(FARPROC&)SKF_GetFileInfo = GetProcAddress(hDll, "SKF_GetFileInfo");
		if (!SKF_GetFileInfo) return false;

		(FARPROC&)SKF_ReadFile = GetProcAddress(hDll, "SKF_ReadFile");
		if (!SKF_ReadFile) return false;

		(FARPROC&)SKF_WriteFile = GetProcAddress(hDll, "SKF_WriteFile");
		if (!SKF_WriteFile) return false;

		//加密初始化
		(FARPROC&)SKF_EncryptInit = GetProcAddress(hDll, "SKF_EncryptInit");
		if (!SKF_EncryptInit) return false;

		//加密
		(FARPROC&)SKF_Encrypt = GetProcAddress(hDll, "SKF_Encrypt");
		if (!SKF_Encrypt) return false;

		//解密初始化
		(FARPROC&)SKF_DecryptInit = GetProcAddress(hDll, "SKF_DecryptInit");
		if (!SKF_DecryptInit) return false;

		//解密
		(FARPROC&)SKF_Decrypt = GetProcAddress(hDll, "SKF_Decrypt");
		if (!SKF_Decrypt) return false;

		//设置对称密钥句柄
		(FARPROC&)SKF_SetSymmKey = GetProcAddress(hDll, "SKF_SetSymmKey");
		if (!SKF_SetSymmKey) return false;

		//多组数据加密
		(FARPROC&)SKF_EncryptUpdate = GetProcAddress(hDll, "SKF_EncryptUpdate");
		if (!SKF_EncryptUpdate) return false;

		//多组数据加密结束
		(FARPROC&)SKF_EncryptFinal = GetProcAddress(hDll, "SKF_EncryptFinal");
		if (!SKF_EncryptFinal)  return false;

		//多组数据解密
		(FARPROC&)SKF_DecryptUpdate = GetProcAddress(hDll, "SKF_DecryptUpdate");
		if (!SKF_DecryptUpdate) return false;

		//多组数据解密结束      
		(FARPROC&)SKF_DecryptFinal = GetProcAddress(hDll, "SKF_DecryptFinal");
		if (!SKF_DecryptFinal) return false;
		
		//生成RSA签名密钥对
		(FARPROC&)SKF_GenRSAKeyPair = GetProcAddress(hDll, "SKF_GenRSAKeyPair");
		if (!SKF_GenRSAKeyPair) return false;

		//RSA签名
		(FARPROC&)SKF_RSASignData = GetProcAddress(hDll, "SKF_RSASignData");
		if (!SKF_RSASignData) return false;

		//RSA验签
		(FARPROC&)SKF_RSAVerify = GetProcAddress(hDll, "SKF_RSAVerify");
		if (!SKF_RSAVerify)  return false;
		
		//hash摘要
		(FARPROC&)SKF_Digest = GetProcAddress(hDll, "SKF_Digest");
		if (!SKF_Digest)  return false;

		//导出会话密钥
		(FARPROC&)SKF_ECCExportSessionKey = GetProcAddress(hDll, "SKF_ECCExportSessionKey");
		if (!SKF_ECCExportSessionKey) return false;

		//导入会话密钥
		(FARPROC&)SKF_ImportSessionKey = GetProcAddress(hDll, "SKF_ImportSessionKey");
		if (!SKF_ImportSessionKey) return false;

		//创建应用
		(FARPROC&)SKF_CreateApplication = GetProcAddress(hDll, "SKF_CreateApplication");
		if (!SKF_CreateApplication) return false;

		//获取随机数
		(FARPROC&)SKF_GenRandom = GetProcAddress(hDll, "SKF_GenRandom");
		if (!SKF_GenRandom) return false;

		//设备认证
		(FARPROC&)SKF_DevAuth = GetProcAddress(hDll, "SKF_DevAuth");
		if (!SKF_DevAuth) return false;

		//更改设备认证密钥
		(FARPROC&)SKF_ChangeDevAuthKey = GetProcAddress(hDll, "SKF_ChangeDevAuthKey");
		if (!SKF_ChangeDevAuthKey) return false;

		//RSA公钥运算
		(FARPROC&)SKF_ExtRSAPubKeyOperation = GetProcAddress(hDll, "SKF_ExtRSAPubKeyOperation");
		if (!SKF_ExtRSAPubKeyOperation) return false;

		//RSA私钥运算
		(FARPROC&)SKF_ExtRSAPriKeyOperation = GetProcAddress(hDll, "SKF_ExtRSAPriKeyOperation");
		if (!SKF_ExtRSAPriKeyOperation) return false;

		//修改PIN
		(FARPROC&)SKF_ChangePIN = GetProcAddress(hDll, "SKF_ChangePIN");
		if (!SKF_ChangePIN) return false;

		//MAC初始化
		(FARPROC&)SKF_MacInit = GetProcAddress(hDll, "SKF_MacInit");
		if (!SKF_MacInit) return false;

		//单组Mac运算
		(FARPROC&)SKF_Mac = GetProcAddress(hDll, "SKF_Mac");	
		if (!SKF_Mac) return false;
		
		//多组Mac计算
		(FARPROC&)SKF_MacUpdate = GetProcAddress(hDll, "SKF_MacUpdate");
		if (!SKF_MacUpdate) return false;
		
		//结束Mac
		(FARPROC&)SKF_MacFinal = GetProcAddress(hDll, "SKF_MacFinal");
		if (!SKF_MacFinal)  return false;

		//多组密码杂凑
		(FARPROC&)SKF_DigestUpdate = GetProcAddress(hDll, "SKF_DigestUpdate");
		if (!SKF_DigestUpdate) return false;

		//多组数据杂凑结束
		(FARPROC&)SKF_DigestFinal = GetProcAddress(hDll, "SKF_DigestFinal");
		if (!SKF_DigestFinal) return false;
		
		//导出RSA会话密钥
		(FARPROC&)SKF_RSAExportSessionKey = GetProcAddress(hDll, "SKF_RSAExportSessionKey");
		if (!SKF_RSAExportSessionKey)  return false;

		//导入RSA密钥对
		(FARPROC&)SKF_ImportRSAKeyPair = GetProcAddress(hDll, "SKF_ImportRSAKeyPair");
		if (!SKF_ImportRSAKeyPair)	return false;

		//等待设备插拔事件
		(FARPROC&)SKF_WaitForDevEvent = GetProcAddress(hDll, "SKF_WaitForDevEvent");
		if (!SKF_WaitForDevEvent) return false;

		(FARPROC&)SKF_CancelWaitForDevEvent = GetProcAddress(hDll, "SKF_CancelWaitForDevEvent");			
		if (!SKF_CancelWaitForDevEvent) return false;							  //取消等待设备插拔事件

		(FARPROC&)SKF_GetDevState = GetProcAddress(hDll, "SKF_GetDevState");	  //获取设备状态
		if (!SKF_GetDevState) return  false;

		(FARPROC&)SKF_SetLabel = GetProcAddress(hDll, "SKF_SetLabel");            //设置设备标签
		if (!SKF_SetLabel) return false;

		(FARPROC&)SKF_LockDev = GetProcAddress(hDll, "SKF_LockDev");			   //锁定设备
		if (!SKF_LockDev) return false;

		(FARPROC&)SKF_UnlockDev = GetProcAddress(hDll, "SKF_UnlockDev");			//解锁设备
		if (!SKF_UnlockDev) return false;

		(FARPROC&)SKF_Transmit = GetProcAddress(hDll, "SKF_Transmit");			 //设备命令传输
		if (!SKF_Transmit)  return false;

		(FARPROC&)SKF_GetPINInfo = GetProcAddress(hDll, "SKF_GetPINInfo");		 //获取PIN信息
		if (!SKF_GetPINInfo)  return false;

		(FARPROC&)SKF_UnblockPIN = GetProcAddress(hDll, "SKF_UnblockPIN");
		if (!SKF_UnblockPIN)   return false;										//解锁PIN

		(FARPROC&)SKF_DeleteApplication = GetProcAddress(hDll, "SKF_DeleteApplication");  //删除应用
		if (!SKF_DeleteApplication) return false;

		(FARPROC&)SKF_DeleteContainer = GetProcAddress(hDll, "SKF_DeleteContainer");	//删除容器
		if (!SKF_DeleteContainer) return false;

		(FARPROC&)SKF_ImportCertificate = GetProcAddress(hDll, "SKF_ImportCertificate"); //导入数字证书
		if (!SKF_ImportCertificate) return false;

		(FARPROC&)SKF_ExportCertificate = GetProcAddress(hDll, "SKF_ExportCertificate"); //导出数字证书
		if (!SKF_ExportCertificate) return false;

		return true;
	}
	return false;
}

void DevInfo()
{
	ULONG ulRet, ulSize;
	char szNameList[256]={0}, *pszTmp = NULL;
	DEVHANDLE hDev = NULL;
	DEVINFO devInfo;
	ULONG   ulTimeOut,ulCommandLen,ulCommandOutLen;
	char  szLabel[32]; 
	BYTE  bCommand[64],bCommandOut[64];
	ULONG ulEvent = 0;
	CHAR* pDevType = NULL;

	ulSize = sizeof(szNameList);
	memset(szNameList, 0x00, ulSize);
	ulRet = SKF_EnumDev(TRUE, szNameList, &ulSize);
	if (ulRet != SAR_OK)
	{
		printf("SKF_EnumDev error, ret=0x%x\n", ulRet);
		goto err;
	}

	if (szNameList[0] == 0)
	{
		printf("设备不存在！\n");
		goto err;
	}
	printf("设备名称：%s\n", szNameList);

	ulRet = SKF_ConnectDev(szNameList, &hDev);
	if (ulRet != SAR_OK)
	{
		printf("SKF_ConnectDev error, ret=0x%x\n", ulRet);
		goto err;
	}

	memset(&devInfo, 0x00, sizeof(DEVINFO));
	ulRet = SKF_GetDevInfo(hDev, &devInfo);
	if (ulRet != SAR_OK)
	{
		printf("SKF_ConnectDev error, ret=0x%x\n", ulRet);
		goto err;
	}

	printf("设备标签：%s\n", devInfo.Label);
	printf("设备序号：%s\n", devInfo.SerialNumber);
	printf("设备空间大小：%dKB \n", devInfo.TotalSpace/1024);
	printf("剩余空间:%dKB\n", devInfo.FreeSpace / 1024);

err:
	if (hDev != NULL)
		SKF_DisConnectDev(hDev);
	
	return;
}

//应用操作
void AppOpt()
{
	ULONG			 ulSize, ulRet, ulRandomLen, ulDataLen, ulEncryptedDataLen;
	ULONG			 ulContainerNameListLen;
	CHAR			 szNameList[128] = { 0 }, szAppName[128] = { 0 }, szAdminPIN[128] = { 0 }, szUserPIN[128] = { 0 };
	BYTE			 pbRandom[128] = { 0 }, pbEncryptData[128] = { 0 }, pbDecryptData[128] = { 0 };
	DWORD			 dwAdminPINCount = 10, dwUserPINCount = 10;
	DEVHANDLE		 hDev = NULL;
	HAPPLICATION	 hApplication = NULL;
	BYTE*			 pbKey = NULL;
	HANDLE			 hKey = NULL;
	BLOCKCIPHERPARAM EncryptParam;

	ulSize = sizeof(szNameList);
	memset(szNameList, 0x00, ulSize);
	ulRet = SKF_EnumDev(TRUE, szNameList, &ulSize); //设备
	if (ulRet != SAR_OK)
	{
		printf("SKF_EnumDev error, ret=0x%x\n", ulRet);
		goto err;
	}
	if (*szNameList == 0x00)
	{
		printf("no device\n");
		goto err;
	}

	//连接设备
	ulRet = SKF_ConnectDev(szNameList, &hDev);
	if (ulRet != SAR_OK)
	{
		printf("SKF_ConnectDev error, ret=0x%x\n", ulRet);
		goto err;
	}

	//设备认证
	ulRandomLen = 8;
	memset(pbRandom, 0x00, sizeof(pbRandom));
	ulRet = SKF_GenRandom(hDev, pbRandom, ulRandomLen);
	if (ulRet != NULL)
	{
		printf("SKF_GenRandom error,ret=%x", ulRet);
		goto err;
	}

	//分组算法加密
	pbKey = (BYTE*)"\x31\x32\x33\x34\x35\x36\x37\x38\x31\x32\x33\x34\x35\x36\x37\x38";
	ulRet = SKF_SetSymmKey(hDev, pbKey, SGD_SMS4_ECB, &hKey);
	if (ulRet != SAR_OK)
	{
		printf("SKF_SetSymmkey error ret=0x%x\n", ulRet);
		goto err;
	}

	//初始化
	memset(&EncryptParam, 0x00, sizeof(EncryptParam));
	ulRet = SKF_EncryptInit(hKey, EncryptParam);
	if (ulRet != SAR_OK)
	{
		printf("SKF_EncryptInit, error,ret=%x\n", ulRet);
		goto err;
	}

	ulDataLen = 16;
	ulEncryptedDataLen = sizeof(pbEncryptData);
	ulRet = SKF_Encrypt(hKey, pbRandom, ulDataLen, pbEncryptData, &ulEncryptedDataLen);
	if (ulRet != SAR_OK)
	{
		printf("SKF_Encrypt error,ret=%x", ulRet);
		goto err;
	}

	ulRet = SKF_DevAuth(hDev, pbEncryptData, ulEncryptedDataLen);
	if (ulRet != SAR_OK)
	{
		printf("SKF_DevAuth,ret=%x", ulRet);
		goto err;
	}

	printf("设备认证成功\n");

	//创建应用 指定用户PIN 管理员PIN
	printf("请输入应用名：\n");
	scanf("%s", szAppName);
	printf("请输入管理员PIN:\n");
	scanf("%s", szAdminPIN);
	printf("请输入用户PIN:\n");
	scanf("%s", szUserPIN);

	ulRet = SKF_CreateApplication(hDev, szAppName, szAdminPIN, dwAdminPINCount, szUserPIN, dwUserPINCount, SECURE_ANYONE_ACCOUNT, &hApplication);
	if (ulRet != SAR_OK)
	{
		printf("SKF_CreateApplication error,ret=%x", ulRet);
		goto err;
	}

	printf("%s应用创建成功！\n", szAppName);

err:
	if (hKey != NULL)
		SKF_CloseHandle(hKey);
	if (hApplication != NULL)
		SKF_CloseApplication(hApplication);
	if (hDev != NULL)
		SKF_DisConnectDev(hDev);
	return;
}


//RSA签名/验签
void RSASignatureVerification()
{
	ULONG			   ulRet;
	char			   szNameList[2048] = { 0 }, *pszTmp = NULL;
	ULONG			   ulSize, ulBitsLen = 2048;
	DEVHANDLE		   hDev = NULL;
	HAPPLICATION	   hApplication = NULL;

	char			   szAppName[128] = { 0 };
	char			   szUserPIN[33] = { 0 };
	char			   szContainerNameList[256] = { 0 }, *pszContainerName = NULL, szConName[65] = { 0 };
	ULONG			   ulContainerNameListLen;
	int				   index = 0, appIndex;
	HCONTAINER		   hContainer = NULL;
	RSAPUBLICKEYBLOB   pRSAPubKeyBlob = { 0 };
	RSAPUBLICKEYBLOB   RSAPub = { 0 };
	PECCCIPHERBLOB	   pECCCipherBlob = NULL;
	ECCPRIVATEKEYBLOB  pECCPriKeyBlob = { 0 };
	ECCSIGNATUREBLOB   pSignature = { 0 };
	BYTE			   pbSignature[512] = { 0 };
	ULONG              ulSigLen, ulDataLen;
	ULONG			   digest_len;
	BYTE			   bData[128] = { 0 };
	BYTE               bSignData[128] = { 0 };
	ULONG			   ulContainerType, ulRemainRetryNum;
	HANDLE			   hHash = NULL;
	unsigned char	   digest_value[64];
	BYTE               bPubOut[128] = { 0 }, bPriOut[128] = { 0 }, bEncryptData[128] = { 0 }, bRandmData[128] = { 0 };
	ULONG              ulRSAMaxLen = 128;
	UINT               i = 0;
	BYTE*              pbHashHeader = NULL;
	ULONG              ulHashHeaderLen;


	ulSize = sizeof(szNameList);
	ulRet = SKF_EnumDev(TRUE, szNameList, &ulSize); //获取设备名
	if (ulRet != SAR_OK)
	{
		printf("SKF_EnumDev error, ret=0x%x\n", ulRet);
		goto err;
	}

	ulRet = SKF_ConnectDev(szNameList, &hDev);//连接设备
	if (ulRet != SAR_OK)
	{
		printf("SKF_ConnectDev error, ret=0x%x\n", ulRet);
		goto err;
	}

	ulSize = sizeof(szNameList);
	memset(szNameList, 0x00, ulSize);
	ulRet = SKF_EnumApplication(hDev, szNameList, &ulSize);//枚举应用
	if (ulRet != SAR_OK)
	{
		printf("SKF_CreateApplication error, ret=0x%x\n", ulRet);
		goto err;
	}

	printf("应用列表: \n");
	index = 1;
	pszTmp = szNameList;
	while (*pszTmp != 0x00)
	{
		printf("    %d. %s\n", index++, pszTmp);
		pszTmp += strlen(pszTmp) + 1;
	}
	printf("选择应用：");
	scanf("%d", &appIndex);
	if (appIndex < 0 || appIndex >= index)
	{
		printf("选择错误，操作被取消。\n");
		goto err;
	}
	pszTmp = szNameList;
	for (index = 1; index < appIndex; index++)
		pszTmp += strlen(pszTmp) + 1;
	strcpy(szAppName, pszTmp);

	ulRet = SKF_OpenApplication(hDev, szAppName, &hApplication);//打开应用
	if (ulRet != SAR_OK)
	{
		printf("SKF_CreateApplication error, ret=0x%x\n", ulRet);
		goto err;
	}

	//验证用户权限
	printf("输入用户PIN码：\n");
	scanf("%s", szUserPIN);

	ulRet = SKF_VerifyPIN(hApplication, USER_TYPE, szUserPIN, &ulRemainRetryNum);
	if (ulRet != SAR_OK)
	{
		printf("SKF_VerifyPIN error, ret=0x%x\n", ulRet);
		goto err;
	}

	//创建容器
	memset(szConName, 0x00, sizeof(szConName));
	strcpy(szConName, "RSASIGN_CON");
	ulRet = SKF_CreateContainer(hApplication, szConName, &hContainer);
	if (ulRet != SAR_OK)
	{
		printf("SKF_CreateContainer error,ret=0x%x\n", ulRet);
		goto err;
	}
	
	printf("测试容器%s创建成功!\n",szConName);

	//创建RSA签名密钥对 需要用户权限
	ulRet = SKF_GenRSAKeyPair(hContainer, ulBitsLen, &pRSAPubKeyBlob);
	if (ulRet != SAR_OK)
	{
		printf("SKF_GenECCKeyPair '%s' error, ret=0x%x\n", szConName, ulRet);
		goto err;
	}

	ulDataLen = 16;
	memset(bData, 0x32, sizeof(bData));
	memset(bData, 0x31, sizeof(BYTE)*ulDataLen);
	memset(pbSignature, 0x00, sizeof(pbSignature));

	//预处理
	ulRet = SKF_DigestInit(hDev, SGD_SHA1, NULL, NULL/*(BYTE*)"1234567812345678"*/, 0/*16*/, &hHash);
	if (ulRet != SAR_OK)
	{
		printf("SKF_DigestInit error, ret=%x\n", ulRet);
		goto err;
	}

	//处理Hash数据
	digest_len = sizeof(digest_value);
	memset(digest_value, 0x00, digest_len);
	ulRet = SKF_Digest(hHash, bData, ulDataLen, digest_value, &digest_len);
	if (ulRet != SAR_OK)
	{
		printf("SKF_Digest error,ret=%x\n", ulRet);
		goto err;
	}

	//PKCS#1填充 0x0001FFF...FF00 + Data
	//SHA1 HashHeader: \x30\x21\x30\x09\x06\x05\x2b\x0E\x03\x02\x1A\x05\x00\x04\x14;
	pbHashHeader = (BYTE*)"\x30\x21\x30\x09\x06\x05\x2b\x0E\x03\x02\x1A\x05\x00\x04\x14";
	ulHashHeaderLen = strlen((char*)pbHashHeader);
	memcpy(bSignData, pbHashHeader, ulHashHeaderLen);
	memcpy(bSignData + ulHashHeaderLen, digest_value, digest_len);
	
	ulDataLen = ulHashHeaderLen + digest_len;

	//digest_value
	ulSigLen = sizeof(pbSignature);
	memset(pbSignature, 0x00, ulSigLen);
	ulRet = SKF_RSASignData(hContainer, bSignData, ulDataLen, pbSignature, &ulSigLen);
	if (ulRet != SAR_OK)
	{
		printf("SKF_RSASignData error, ret=0x%x\n", ulRet);
		goto err;
	}

	//验签测试
	ulRet = SKF_RSAVerify(hDev, &pRSAPubKeyBlob, bSignData, ulDataLen, pbSignature, ulSigLen);
	if (ulRet != SAR_OK)
	{
		printf("RSA验签失败 ret=0x%x\n", ulRet);
		goto err;
	}

	printf("RSA签名/验签成功\n");

err:
	if (hHash != NULL)
		SKF_CloseHandle(hHash);
	if (hContainer != NULL)
	{
		SKF_CloseContainer(hContainer);
		SKF_DeleteContainer(hApplication,szConName);
	}
	if (hApplication != NULL)
		SKF_CloseApplication(hApplication);
	if (hDev != NULL)
		SKF_DisConnectDev(hDev);
	
	return;
}

//SM2签名、验签
void SM2SignatureVerification()
{
	unsigned long	   ulRet;
	char			   szNameList[2048] = { 0 }, *pszTmp = NULL;
	unsigned long	   ulSize;
	DEVHANDLE		   hDev = NULL;
	HAPPLICATION	   hApplication = NULL;
	char			   szAppName[128] = { 0 };
	char			   szUserPIN[33] = { 0 };
	char			   szConName[65] = { 0 };
	int				   index = 0, appIndex;
	HCONTAINER		   hContainer = NULL;
	ECCPUBLICKEYBLOB   pECCPubKeyBlob = { 0 };
	ECCPUBLICKEYBLOB   sm2Pub = { 0 };
	ECCCIPHERBLOB	  *pECCCipherBlob = NULL;
	ECCPRIVATEKEYBLOB  pECCPriKeyBlob = { 0 };
	ECCSIGNATUREBLOB   pSignature = { 0 };
	ULONG			   ulLen;
	ULONG			   ulSM2PubLen;
	ULONG		       digest_len;
	BYTE			   bData[512];
	ULONG			   ulPlaintextLen;//, ulCiphertextLen;
	ULONG			   ulRemainRetryNum;
	HANDLE			   hHash = NULL;
	BYTE			   digest_value[64];

	ulSize = sizeof(szNameList);
	ulRet = SKF_EnumDev(TRUE, szNameList, &ulSize); //获取设备名
	if (ulRet != SAR_OK)
	{
		printf("SKF_EnumDev error, ret=0x%x\n", ulRet);
		goto err;
	}

	ulRet = SKF_ConnectDev(szNameList, &hDev);//连接设备
	if (ulRet != SAR_OK)
	{
		printf("SKF_ConnectDev error, ret=0x%x\n", ulRet);
		goto err;
	}

	ulSize = sizeof(szNameList);
	memset(szNameList, 0x00, ulSize);
	ulRet = SKF_EnumApplication(hDev, szNameList, &ulSize);//获取应用程序名
	if (ulRet != SAR_OK)
	{
		printf("SKF_CreateApplication error, ret=0x%x\n", ulRet);
		goto err;
	}

	printf("应用列表: \n");
	index = 1;
	pszTmp = szNameList;
	while (*pszTmp != 0x00)
	{
		printf("    %d. %s\n", index++, pszTmp);
		pszTmp += strlen(pszTmp) + 1;
	}
	printf("选择应用：");
	scanf("%d", &appIndex);
	if (appIndex<0 || appIndex >= index)
	{
		printf("选择错误，操作被取消。\n");
		goto err;
	}
	pszTmp = szNameList;
	for (index = 1; index<appIndex; index++)
		pszTmp += strlen(pszTmp) + 1;
	strcpy(szAppName, pszTmp);

	ulRet = SKF_OpenApplication(hDev, szAppName, &hApplication);//打开应用程序
	if (ulRet != SAR_OK)
	{
		printf("SKF_CreateApplication error, ret=0x%x\n", ulRet);
		goto err;
	}

	printf("输入用户PIN：");
	scanf("%s", szUserPIN);
	ulRet = SKF_VerifyPIN(hApplication, USER_TYPE, szUserPIN, &ulRemainRetryNum);
	if (ulRet != SAR_OK)
	{
		printf("SKF_VerifyPIN error, ret=0x%x\n", ulRet);
		goto err;
	}

	//创建容器
	memset(szConName, 0x00, sizeof(szConName));
	strcpy(szConName, "ECCSIGN_CON");
	ulRet = SKF_CreateContainer(hApplication, szConName, &hContainer); //需要用户权限
	if (ulRet != SAR_OK)
	{
		printf("SKF_CreateContainer error,ret=0x%x\n", ulRet);
		goto err;
	}

	printf("ECC签名测试容器%s生成成功\n", szConName);

	//创建ECC密钥对
	ulRet = SKF_GenECCKeyPair(hContainer, SGD_SM2_1, &pECCPubKeyBlob); 
	if (ulRet != SAR_OK)
	{
		printf("SKF_GenECCKeyPair '%s' error, ret=0x%x\n", szConName,ulRet);
		goto err;
	}

	// SM2签名/验签测试
	ulPlaintextLen = 32;
	memset(bData, 0x31, sizeof(bData));

	//预处理
	ulSM2PubLen = sizeof(sm2Pub);
	ulRet = SKF_ExportPublicKey(hContainer, TRUE, (BYTE*)&sm2Pub, &ulSM2PubLen);//导出签名公钥   
	if (ulRet != SAR_OK)
	{
		printf("SKF_ExportPublicKey error, ret=0x%x\n",ulRet);
		goto err;
	}

	//公钥加密并转化为Hash值
	ulRet = SKF_DigestInit(hDev, SGD_SM3, &sm2Pub, (BYTE*)"1234567812345678", 16, &hHash);
	if (ulRet != SAR_OK)
	{
		printf("SKF_DigestInit error, ret=0x%x\n", ulRet);
		goto err;
	}
	digest_len = sizeof(digest_value);
	memset(digest_value, 0x00, digest_len);
	ulRet = SKF_Digest(hHash, bData, digest_len, digest_value, &digest_len); //获取摘要数据
	SKF_CloseHandle(hHash);
	if (ulRet != 0)
	{
		printf("SKF_Digest error, ret=0x%x\n", ulRet);
		goto err;
	}

	//签名 采用ECC算法和指定私钥对digest_value进行签名
	ulRet = SKF_ECCSignData(hContainer, digest_value, ulPlaintextLen, &pSignature);
	if (ulRet != SAR_OK)
	{
		printf("SKF_ECCSignData error, ret=0x%x\n", ulRet);
		goto err;
	}

	ulLen = sizeof(ECCPUBLICKEYBLOB);
	memset(&pECCPubKeyBlob, 0x00, ulLen);
	ulRet = SKF_ExportPublicKey(hContainer, TRUE, (BYTE*)&pECCPubKeyBlob, &ulLen);  //导出签名公钥
	if (ulRet != SAR_OK)
	{
		printf("SKF_ExportPublicKey<Sign> error, ret=0x%x\n", ulRet);
		goto err;
	}

	//验签
	ulRet = SKF_ExtECCVerify(hDev, &pECCPubKeyBlob, digest_value, ulPlaintextLen, &pSignature);
	if (ulRet != SAR_OK)
	{
		printf("SKF_ExtECCVerify error, ret=0x%x\n", ulRet);
		goto err;
	}

	printf("容器：%s，签名/验签测试1成功。\n", szConName);

err:
	if (hContainer != NULL)
	{
		SKF_CloseContainer(hContainer);
		SKF_DeleteContainer(hApplication,szConName);
	}
	if (hApplication != NULL)
		SKF_CloseApplication(hApplication);
	if (hDev != NULL)
		SKF_DisConnectDev(hDev);
	return;
}


void ExportPublikKey()
{
	unsigned long		 ulRet;
	char				 szNameList[2048] = { 0 }, *pszTmp = NULL;
	unsigned long		 ulSize;
	DEVHANDLE			 hDev = NULL;
	HAPPLICATION		 hApplication = NULL;
	char				 szAppName[128] = { 0 };
	char				 szUserPIN[33] = { 0 };
	char				 szContainerNameList[256] = { 0 }, *pszContainerName = NULL, szConName[65] = { 0 };
	ULONG				 ulContainerNameListLen;
	int					 index = 0, appIndex,conIndex;
	HCONTAINER			 hContainer = NULL;
	ECCPUBLICKEYBLOB	 pECCPubKeyBlob = { 0 }, pEccPubKey1 = { 0 };
	ECCCIPHERBLOB		*pECCCipherBlob = NULL;
	ECCPRIVATEKEYBLOB	 pECCPriKeyBlob = { 0 };
	ECCSIGNATUREBLOB	 pSignature = { 0 };
	ULONG				 ulLen;
	BYTE				 bPlaintext[1024], bCiphertext[1024], bData[512];
	BYTE*				 pBDataTmp = NULL;
	ULONG				 ulPlaintextLen;
	ULONG				 ulContainerType, ulRemainRetryNum;

	ulSize = sizeof(szNameList);
	ulRet = SKF_EnumDev(TRUE, szNameList, &ulSize);
	if (ulRet != SAR_OK)
	{
		printf("SKF_EnumDev error, ret=0x%x\n", ulRet);
		goto err;
	}

	ulRet = SKF_ConnectDev(szNameList, &hDev);
	if (ulRet != SAR_OK)
	{
		printf("SKF_ConnectDev error, ret=0x%x\n", ulRet);
		goto err;
	}

	ulSize = sizeof(szNameList);
	memset(szNameList, 0x00, ulSize);
	ulRet = SKF_EnumApplication(hDev, szNameList, &ulSize);
	if (ulRet != SAR_OK)
	{
		printf("SKF_CreateApplication error, ret=0x%x\n", ulRet);
		goto err;
	}

	printf("应用列表: \n");
	index = 1;
	pszTmp = szNameList;
	while (*pszTmp != 0x00)
	{
		printf("    %d. %s\n", index++, pszTmp);
		pszTmp += strlen(pszTmp) + 1;
	}
	printf("选择应用：");
	scanf("%d", &appIndex);
	if (appIndex<0 || appIndex >= index)
	{
		printf("选择错误，操作被取消。\n");
		goto err;
	}
	pszTmp = szNameList;
	for (index = 1; index<appIndex; index++)
		pszTmp += strlen(pszTmp) + 1;
	strcpy(szAppName, pszTmp);

	ulRet = SKF_OpenApplication(hDev, szAppName, &hApplication);
	if (ulRet != SAR_OK)
	{
		printf("SKF_CreateApplication error, ret=0x%x\n", ulRet);
		goto err;
	}

	ulContainerNameListLen = sizeof(szContainerNameList);
	ulRet = SKF_EnumContainer(hApplication,szContainerNameList,&ulContainerNameListLen);
	if (ulRet != SAR_OK)
	{
		printf("SKF_EnumContainer is error,ret=%x\n", ulRet);
		goto err;
	}

	pszContainerName = szContainerNameList;
	index = 1;
	while (*pszContainerName != 0x00)
	{
		printf("%d. %s\n", index, pszContainerName);
		pszContainerName += strlen(pszContainerName) + 1;
		index++;
	}

	printf("请选择容器:\n");
	scanf("%d", &conIndex);

	if (conIndex<0 || conIndex >= index)
	{
		printf("选择错误，操作被取消。\n");
		goto err;
	}

	pszContainerName = szContainerNameList;
	for (int i = 1; i < conIndex; ++i)
		pszContainerName += strlen(pszContainerName) + 1;
	strcpy(szConName,pszContainerName);

	ulRet = SKF_OpenContainer(hApplication,szConName,&hContainer);
	if (ulRet != SAR_OK)
	{
		printf("SKF_OpenContainer is error,ret=%x\n", ulRet);
		goto err;
	}

	ulSize = sizeof(pEccPubKey1);
	memset(&pEccPubKey1, 0x00, sizeof(pEccPubKey1));
	ulRet = SKF_ExportPublicKey(hContainer, TRUE, (BYTE*)&pEccPubKey1, &ulSize);
	if (ulRet != SAR_OK)
	{
		printf("SKF_ExportPublicKey error, ret=0x%x\n", ulRet);
		goto err;
	}

	printf("签名:");
	for (int i = 0; i < 32; ++i)
		printf("%02x", *(pEccPubKey1.XCoordinate + 32 + i));
	for (int i = 0; i < 32; ++i)
		printf("%02x", *(pEccPubKey1.YCoordinate + 32 + i));
	printf("\n");

	ulSize = sizeof(pECCPubKeyBlob);
	memset(&pECCPubKeyBlob, 0x00, ulSize);
	ulRet = SKF_ExportPublicKey(hContainer, FALSE, (BYTE*)&pECCPubKeyBlob, &ulSize);
	if (ulRet != SAR_OK)
	{
		printf("SKF_ExportPublicKey error, ret=0x%x\n", ulRet);
		goto err;
	}

	printf("加密:");
	for (int i = 0; i < 32; ++i)
		printf("%02x", *(pECCPubKeyBlob.XCoordinate + 32 + i));
	for (int i = 0; i < 32; ++i)
		printf("%02x", *(pECCPubKeyBlob.YCoordinate + 32 + i));
	printf("\n");

err:
	if (hContainer != NULL)
	{
		SKF_CloseContainer(hContainer);
	}
	if (hApplication != NULL)
		SKF_CloseApplication(hApplication);
	if (hDev != NULL)
		SKF_DisConnectDev(hDev);
	return;

}

//SM4加解密
void SM4EncryptionAndDecryption()
{
	ULONG 				ulRet;
	CHAR				szNameList[512] = { 0 };
	ULONG				ulSize, ulDataLen, pulEncryptedLen, pulDecryptedLen, pulEncryFinalLen, pulDecryptFinalLen;
	HANDLE				hKey = NULL;
	BLOCKCIPHERPARAM	EncryptParam, DecryptParam;
	BYTE                pbData[128] = { 0 }, pbEncryptedData[128] = { 0 }, pbDecryptData[128] = { 0 }, *pbKey = NULL;
	DEVHANDLE			hDev = NULL;
	BYTE*               pbDefEnDataECB = (BYTE*)"\xBB\x1E\xD5\x18\x2F\x62\x17\x35\xCC\x31\xDA\x70\x08\x11\xB4\x4D";  //默认ECB加密数据 0x31
	BYTE*               pbDefEnDataCBC = (BYTE*)"\x69\x44\x7C\x0E\xF0\x6F\xD0\xA6\x5F\x87\x3A\xE0\xBB\x3E\x80\x0E";  //默认CBC加密数据 0x31

	ulSize = sizeof(szNameList);
	memset(szNameList, 0x00, ulSize);
	ulRet = SKF_EnumDev(TRUE, szNameList, &ulSize); //设备
	if (ulRet != SAR_OK)
	{
		printf("SKF_EnumDev error, ret=0x%x\n", ulRet);
		goto EndOP;
	}

	if (szNameList[0] == 0x00)
	{
		printf("no device\n");
		goto EndOP;
	}

	ulRet = SKF_ConnectDev(szNameList, &hDev);
	if (ulRet != SAR_OK)
	{
		printf("SKF_ConnectDev error, ret=0x%x\n", ulRet);
		goto EndOP;
	}

	pbKey = (BYTE*)"\x31\x32\x33\x34\x35\x36\x37\x38\x31\x32\x33\x34\x35\x36\x37\x38";
	//ECB 加解密测试

	//设置对称密钥
	ulRet = SKF_SetSymmKey(hDev, pbKey, SGD_SMS4_ECB, &hKey);
	if (ulRet != SAR_OK)
	{
		printf("SKF_SetSymmkey error ret=0x%x\n", ulRet);
		goto EndOP;
	}

	memset(&EncryptParam, 0x00, sizeof(BLOCKCIPHERPARAM));
	EncryptParam.PaddingType = 1; //内部填充

								  //加密初始化
	ulRet = SKF_EncryptInit(hKey, EncryptParam);
	if (ulRet != SAR_OK)
	{
		printf("SKF_EncryptInit error ret=0x%x\n", ulRet);
		goto EndOP;
	}

	ulDataLen = 8;
	pulEncryptedLen = sizeof(pbEncryptedData);
	memset(pbData, 0x00, sizeof(pbData));
	memset(pbEncryptedData, 0x00, sizeof(pbEncryptedData));
	memset(pbData, 0x31, ulDataLen);
	ulRet = SKF_EncryptUpdate(hKey, pbData, ulDataLen, pbEncryptedData, &pulEncryptedLen);
	if (ulRet != SAR_OK)
	{
		printf("SKF_EncryptUpdate error ret=0x%x\n", ulRet);
		goto EndOP;
	}

	//多组加密结束
	pulEncryFinalLen = sizeof(pbEncryptedData);
	ulRet = SKF_EncryptFinal(hKey, pbEncryptedData + pulEncryptedLen, &pulEncryFinalLen);
	if (ulRet != SAR_OK)
	{
		printf("SKF_EncryptFinal error ret=0x%x\n", ulRet);
		goto EndOP;
	}

	//加密数据长度
	pulEncryptedLen += pulEncryFinalLen;
	//数据对比
	if (0 != memcmp(pbEncryptedData, pbDefEnDataECB, pulEncryptedLen))
	{
		printf("SM4-ECB加密数据错误: 加密数据与预置加密数据比对不一致\n");
		goto EndOP;
	}

	printf("SM4 - ECB加密数据成功!\n");

	//DecryptParam 初始化
	ulRet = SKF_DecryptInit(hKey, EncryptParam);
	if (ulRet != SAR_OK)
	{
		printf("SKF_DecryptInit error ret=0x%x\n", ulRet);
		goto EndOP;
	}

	pulDecryptedLen = sizeof(pbDecryptData);
	memset(pbDecryptData, 0x00, pulDecryptedLen);
	ulRet = SKF_DecryptUpdate(hKey, pbEncryptedData, pulEncryptedLen, pbDecryptData, &pulDecryptedLen);
	if (ulRet != SAR_OK)
	{
		printf("SKF_Decrypt error ret=0x%x\n", ulRet);
		goto EndOP;
	}

	pulDecryptFinalLen = sizeof(pbDecryptData) - pulDecryptedLen;
	ulRet = SKF_DecryptFinal(hKey, pbDecryptData + pulDecryptedLen, &pulDecryptFinalLen);
	if (ulRet != SAR_OK)
	{
		printf("SKF_DecryptFinal  error ret=0x%x\n", ulRet);
		goto EndOP;
	}

	pulDecryptedLen += pulDecryptFinalLen;
	if (0 != memcmp(pbData, pbDecryptData, pulDecryptedLen))
	{
		printf("SM4-ECB解密错误： 解密数据与原数据不匹配\n");
		goto EndOP;
	}
	printf("SM4-ECB 加密/解密 测试成功\n");

	//SM4-CBC 加解密测试
	//设置对称密钥
	ulRet = SKF_SetSymmKey(hDev, pbKey, SGD_SMS4_CBC, &hKey);
	if (ulRet != SAR_OK)
	{
		printf("SKF_SetSymmkey error ret=0x%x\n", ulRet);
		goto EndOP;
	}

	memset(EncryptParam.IV, 0x32, sizeof(EncryptParam.IV));
	EncryptParam.IVLen = 16;
	EncryptParam.PaddingType = 1;

	//加密初始化
	ulRet = SKF_EncryptInit(hKey, EncryptParam);
	if (ulRet != SAR_OK)
	{
		printf("SKF_EncryptInit error ret=0x%x\n", ulRet);
		goto EndOP;
	}

	ulDataLen = 8;
	pulEncryptedLen = sizeof(pbEncryptedData);
	memset(pbData, 0x00, sizeof(pbData));
	memset(pbEncryptedData, 0x00, sizeof(pbEncryptedData));
	memset(pbData, 0x31, ulDataLen);
	ulRet = SKF_EncryptUpdate(hKey, pbData, ulDataLen, pbEncryptedData, &pulEncryptedLen);
	if (ulRet != SAR_OK)
	{
		printf("SKF_EncryptUpdate error ret=0x%x\n", ulRet);
		goto EndOP;
	}

	//多组加密结束
	pulEncryFinalLen = sizeof(pbEncryptedData);
	ulRet = SKF_EncryptFinal(hKey, pbEncryptedData + pulEncryptedLen, &pulEncryFinalLen);
	if (ulRet != SAR_OK)
	{
		printf("SKF_EncryptFinal error ret=0x%x\n", ulRet);
		goto EndOP;
	}

	//加密数据长度
	pulEncryptedLen += pulEncryFinalLen;

	//数据对比
	if (0 != memcmp(pbEncryptedData, pbDefEnDataCBC, pulEncryptedLen))
	{
		printf("SM4-CBC加密数据错误: 加密数据与预置加密数据比对不一致\n");
		goto EndOP;
	}
	printf("SM4 - CBC加密数据成功!\n");


	//DecryptParam 初始化
	ulRet = SKF_DecryptInit(hKey, EncryptParam);
	if (ulRet != SAR_OK)
	{
		printf("SKF_DecryptInit error ret=0x%x\n", ulRet);
		goto EndOP;
	}

	pulDecryptedLen = sizeof(pbDecryptData);
	memset(pbDecryptData, 0x00, pulDecryptedLen);
	ulRet = SKF_DecryptUpdate(hKey, pbEncryptedData, pulEncryptedLen, pbDecryptData, &pulDecryptedLen);
	if (ulRet != SAR_OK)
	{
		printf("SKF_Decrypt error ret=0x%x\n", ulRet);
		goto EndOP;
	}

	pulDecryptFinalLen = sizeof(pbDecryptData) - pulDecryptedLen;
	ulRet = SKF_DecryptFinal(hKey, pbDecryptData + pulDecryptedLen, &pulDecryptFinalLen);
	if (ulRet != SAR_OK)
	{
		printf("SKF_DecryptFinal  error ret=0x%x\n", ulRet);
		goto EndOP;
	}

	pulDecryptedLen += pulDecryptFinalLen;
	if (0 != memcmp(pbData, pbDecryptData, pulDecryptedLen))
	{
		printf("SM4-CBC解密错误： 解密数据与原数据不匹配\n");
		goto EndOP;
	}

	printf("SM4-CBC 加密/解密 测试成功\n");

	if (hKey != NULL)
	{
		SKF_CloseHandle(hKey);
		hKey = NULL;
	}

EndOP:
	if (hKey != NULL)
		SKF_CloseHandle(hKey);
	if (hDev != NULL)
		SKF_DisConnectDev(hDev);
	return;
}


void SM3Hash()
{
	unsigned long	  ulRet;
	char			  szNameList[512] = { 0 }, szContainerNameList[512] = { 0 }, *pszTmp = NULL, *pszContainerName = NULL;
	unsigned long	  ulSize;

	DEVHANDLE		  hDev = NULL;

	unsigned char	  bHashValue[64];
	unsigned long	  ulHashValueLen;

	HAPPLICATION	  hApplication = NULL;

	HANDLE			  hHash = NULL;
	ECCPUBLICKEYBLOB  pubSM2;

	ulSize = sizeof(szNameList);
	memset(szNameList, 0x00, ulSize);
	ulRet = SKF_EnumDev(TRUE, szNameList, &ulSize); //设备
	if (ulRet != SAR_OK)
	{
		printf("SKF_EnumDev error, ret=0x%x\n", ulRet);
		goto err;
	}
	if (szNameList[0] == 0x00)
	{
		printf("no device\n");
		goto err;
	}

	ulRet = SKF_ConnectDev(szNameList, &hDev);
	if (ulRet != SAR_OK)
	{
		printf("SKF_ConnectDev error, ret=0x%x\n", ulRet);
		goto err;
	}

	//--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// SM3_Test1     
	// PubKey: 04325C66897CF477969A794D88131978A44BDD32995CC95FFDDA7B0F83A2326B3B2A10D577FDF925ED954DD6209656EAFC050259204A09817B89F14D1ABAEF86B8
	// PriKey: 44C04B76BAA1DD4351EA396DAC68A27FD281B2D4C97EE18E5B2A5DB4C70E6CA8
	// Plaintext: 000A0A0A0A0A0A0A0A0A0A0A0A0A0A0A0A0A0A0A0A0A0A0A0A0A0A0A0A0A0A0A
	// Z值： 36B69C0BA2969E7D504C1ECE8B1B923D810EF70395B1793566AB40C8C526B492
	// ZM值： 32BA6F3CEA7F59123B5350C0DE80B860329663567C8C83E4972AF22F274E9E04    
	memset(&pubSM2, 0x00, sizeof(ECCPUBLICKEYBLOB));
	pubSM2.BitLen = 256; 
	memcpy(pubSM2.XCoordinate + 32, (BYTE*)"\x32\x5C\x66\x89\x7C\xF4\x77\x96\x9A\x79\x4D\x88\x13\x19\x78\xA4\x4B\xDD\x32\x99\x5C\xC9\x5F\xFD\xDA\x7B\x0F\x83\xA2\x32\x6B\x3B", 32); //0-7位的算法标识 8 - 31全为0   后面标识实际的编码值 
	memcpy(pubSM2.YCoordinate + 32, (BYTE*)"\x2A\x10\xD5\x77\xFD\xF9\x25\xED\x95\x4D\xD6\x20\x96\x56\xEA\xFC\x05\x02\x59\x20\x4A\x09\x81\x7B\x89\xF1\x4D\x1A\xBA\xEF\x86\xB8", 32); 
  	ulRet = SKF_DigestInit(hDev, SGD_SM3, &pubSM2, (BYTE*)"\x31\x32\x33\x34\x35\x36\x37\x38\x31\x32\x33\x34\x35\x36\x37\x38", 16, &hHash);
	if (ulRet != SAR_OK)
	{
		printf("SKF_DigestInit error, ret=0x%x\n", ulRet);
		goto err;
	}

	ulHashValueLen = sizeof(bHashValue);
	memset(bHashValue, 0x00, ulHashValueLen);
	ulRet = SKF_Digest(hHash, (BYTE*)"\x00\x0A\x0A\x0A\x0A\x0A\x0A\x0A\x0A\x0A\x0A\x0A\x0A\x0A\x0A\x0A\x0A\x0A\x0A\x0A\x0A\x0A\x0A\x0A\x0A\x0A\x0A\x0A\x0A\x0A\x0A\x0A", 32, bHashValue, &ulHashValueLen);
	if (ulRet != SAR_OK)
	{
		printf("SKF_Digest error, ret=0x%x\n", ulRet);
		goto err;
	}

	if (0 != memcmp(bHashValue, (BYTE*)"\x32\xBA\x6F\x3C\xEA\x7F\x59\x12\x3B\x53\x50\xC0\xDE\x80\xB8\x60\x32\x96\x63\x56\x7C\x8C\x83\xE4\x97\x2A\xF2\x2F\x27\x4E\x9E\x04", ulHashValueLen))
	{
		printf("SKF_Digest SM3 ZM Value1 error\n");
		goto err;
	}
	printf("SM3 ZM Value1 ok\n");

err:
	if (hHash != NULL)
		SKF_CloseHandle(hHash);
	if (hDev != NULL)
		SKF_DisConnectDev(hDev);
	return;
}

//文件操作
void FileTest()
{
	unsigned long	ulRet;
	char			szNameList[2048] = { 0 }, *pszTmp = NULL;
	unsigned long	ulSize;
	DEVHANDLE		hDev = NULL;

	HAPPLICATION	hApplication = NULL;

	char			szAppName[128] = { 0 };
	char			szUserPIN[33] = { 0 };
	int index = 0, appIndex;
	BYTE bWriteData[1024], bReadData[1024];
	ULONG ulRemainRetryNum, ulReadLen;
	FILEATTRIBUTE FileInfo;
	char           szFileName[128] = { 0 };

	ulSize = sizeof(szNameList);
	ulRet = SKF_EnumDev(TRUE, szNameList, &ulSize);
	if (ulRet != SAR_OK)
	{
		printf("SKF_EnumDev error, ret=0x%x\n", ulRet);
		goto err;
	}

	ulRet = SKF_ConnectDev(szNameList, &hDev);
	if (ulRet != SAR_OK)
	{
		printf("SKF_ConnectDev error, ret=0x%x\n", ulRet);
		goto err;
	}

	ulSize = sizeof(szNameList);
	memset(szNameList, 0x00, ulSize);
	ulRet = SKF_EnumApplication(hDev, szNameList, &ulSize);
	if (ulRet != SAR_OK)
	{
		printf("SKF_EnumApplication error, ret=0x%x\n", ulRet);
		goto err;
	}

	printf("应用列表: \n");
	index = 1;
	pszTmp = szNameList;
	while (*pszTmp != 0x00)
	{
		printf("    %d. %s\n", index++, pszTmp);
		pszTmp += strlen(pszTmp) + 1;
	}
	printf("选择应用：");
	scanf("%d", &appIndex);
	if (appIndex < 0 || appIndex >= index)
	{
		printf("选择错误，操作被取消。\n");
		goto err;
	}
	pszTmp = szNameList;
	for (index = 1; index < appIndex; index++)
		pszTmp += strlen(pszTmp) + 1;
	strcpy(szAppName, pszTmp);

	ulRet = SKF_OpenApplication(hDev, szAppName, &hApplication);
	if (ulRet != SAR_OK)
	{
		printf("SKF_OpenApplication error, ret=0x%x\n", ulRet);
		goto err;
	}

	printf("请输入用户PIN:");
	scanf("%s", szUserPIN);
	ulRet = SKF_VerifyPIN(hApplication, USER_TYPE, szUserPIN, &ulRemainRetryNum);
	if (ulRet != SAR_OK)
	{
		printf("SKF_VerifyPIN is error,ret=%x\n", ulRet);
		goto err;
	}

	memset(szNameList, 0x00, sizeof(szNameList));
	ulSize = sizeof(szNameList);
	ulRet = SKF_EnumFiles(hApplication,szNameList,&ulSize);
	if (ulRet != SAR_OK)
	{
		printf("SKF_EnumFiles is error,re=%x\n", ulRet);
		goto err;
	}

	if (*szNameList == 0x00 || strlen(szNameList) == 0)
	{
		// 创建文件，文件名称：B112-1F12A05AEAER
		// 文件大小：1024字节
		strcpy(szFileName, "B112 - 1F12A05AEAED");
		ulRet = SKF_CreateFile(hApplication, szFileName, 1024, SECURE_ANYONE_ACCOUNT, SECURE_ANYONE_ACCOUNT);
		if (ulRet != SAR_OK)
		{
			printf("SKF_CreateFile error, ret=0x%x\n", ulRet);
			goto err;
		}
		printf("创建文件成功。\n");
	}
	else
	{
		pszTmp = szNameList;
		index = 1;
		while (*pszTmp != 0x00)
		{
			printf("%d. %s\n", index, pszTmp);
			pszTmp += strlen(pszTmp) + 1;
			index++;
		}

		printf("请选择文件：\n");
		scanf("%d", &appIndex);

		if (appIndex < 0 || appIndex > index)
		{
			printf("选择错误\n");
			goto err;
		}

		pszTmp = szNameList;
		for (index = 1; index < appIndex; ++index)
			pszTmp += strlen(pszTmp) + 1;
		strcpy(szFileName, pszTmp);
	}

	memset(bWriteData, 0x31, sizeof(bWriteData));
	ulRet = SKF_WriteFile(hApplication, szFileName, 0, bWriteData, 1024);
	if (ulRet != SAR_OK)
	{
		printf("SKF_WriteFile error, ret=0x%x\n", ulRet);
		goto err;
	}
	printf("给文件写数据成功。\n");

	memset(&FileInfo, 0x00, sizeof(FileInfo));
	ulRet = SKF_GetFileInfo(hApplication, szFileName, &FileInfo);
	if (ulRet != SAR_OK)
	{
		printf("SKF_GetFileInfo error, ret=0x%x\n", ulRet);
		goto err;
	}
	printf("获取文件大小成功， FileSize = %d。\n", FileInfo.FileSize);

	memset(bReadData, 0x00, sizeof(bReadData));
	ulRet = SKF_ReadFile(hApplication, szFileName, 0, FileInfo.FileSize, bReadData, &ulReadLen);
	if (ulRet != SAR_OK)
	{
		printf("SKF_ReadFile error, ret=0x%x\n", ulRet);
		goto err;
	}

	if (ulReadLen != FileInfo.FileSize)
	{
		printf("SKF_ReadFile error, length error.\n");
		goto err;
	}
	printf("读文件成功。\n");

	if (0 != memcmp(bReadData, bWriteData, ulReadLen))
	{
		printf("SKF_ReadFile error, data error.\n");
		goto err;
	}
	printf("文件读写成功，数据一致。\n");

err:  
	if (hApplication != NULL)
		SKF_CloseApplication(hApplication);
	if (hDev != NULL)
		SKF_DisConnectDev(hDev);
	return;
}

void DevVerify()
{ 
	ULONG			 ulSize, ulRet,ulRandomLen,ulDataLen,ulEncryptedDataLen,ulKeyLen;
	CHAR			 szNameList[128] = { 0 }, szAppName[128] = { 0 }, szAdminPIN[128] = { 0 }, szUserPIN[128] = {0};
	BYTE			 pbRandom[128] = { 0 }, pbEncryptData[128] = { 0 }, pbDecryptData[128] = { 0 };
	DWORD			 dwAdminPINCount = 10, dwUserPINCount = 10;
	DEVHANDLE		 hDev = NULL;
	HAPPLICATION	 hApplication = NULL,hApplicationAdd = NULL;
	BYTE*			 pbKey = NULL;
	HANDLE			 hKey = NULL;
	BLOCKCIPHERPARAM EncryptParam;
	CHAR*            pszTmp = NULL;
	INT              nIndex = 0,nSelAppIndex = 0;
	BYTE             bszKey[32] = { 0 };


	ulSize = sizeof(szNameList);
	memset(szNameList, 0x00, ulSize);
	ulRet = SKF_EnumDev(TRUE, szNameList, &ulSize); //设备
	if (ulRet != SAR_OK)
	{
		printf("SKF_EnumDev error, ret=0x%x\n", ulRet);
		goto err;
	}
	if (szNameList[0] == 0x00)
	{
		printf("no device\n");
		goto err;
	}

	ulRet = SKF_ConnectDev(szNameList, &hDev);
	if (ulRet != SAR_OK)
	{
		printf("SKF_ConnectDev error, ret=0x%x\n", ulRet);
		goto err;
	}

	//设备认证
	ulRandomLen = 8;
	memset(pbRandom, 0x00, sizeof(pbRandom));
	ulRet = SKF_GenRandom(hDev, pbRandom, ulRandomLen);
	if (ulRet != NULL)
	{
		printf("SKF_GenRandom error,ret=%x", ulRet);
		goto err;
	}

	//分组算法加密
	pbKey = (BYTE*)"\x31\x32\x33\x34\x35\x36\x37\x38\x31\x32\x33\x34\x35\x36\x37\x38";
	ulRet = SKF_SetSymmKey(hDev,pbKey, SGD_SMS4_ECB, &hKey);
	if (ulRet != SAR_OK)
	{
		printf("SKF_SetSymmkey error ret=0x%x\n", ulRet);
		goto err;
	}

	//初始化
	memset(&EncryptParam, 0x00, sizeof(EncryptParam));
	ulRet = SKF_EncryptInit(hKey, EncryptParam);
	if (ulRet != SAR_OK)
	{
		printf("SKF_EncryptInit, error,ret=%x\n", ulRet);
		goto err;
	}

	ulDataLen = 16;
	ulEncryptedDataLen = sizeof(pbEncryptData);
	ulRet = SKF_Encrypt(hKey, pbRandom, ulDataLen, pbEncryptData, &ulEncryptedDataLen);
	if (ulRet != SAR_OK)
	{
		printf("SKF_Encrypt error,ret=%x", ulRet);
		goto err;
	}

	ulRet = SKF_DevAuth(hDev, pbEncryptData, ulEncryptedDataLen);
	if (ulRet != SAR_OK)
	{
		printf("SKF_DevAuth,ret=%x", ulRet);
		goto err;
	}

	printf("设备认证成功\n");
	
	printf("************修改设备认证密钥************\n");
	
	pbKey = (BYTE*)"\x38\x37\x36\x35\x34\x33\x32\x31\x38\x37\x36\x35\x34\x33\x32\x31";
	ulKeyLen = strlen((LPSTR)pbKey);
	ulRet = SKF_ChangeDevAuthKey(hDev, pbKey, ulKeyLen);
	if (ulRet != SAR_OK)
	{
		printf("SKF_ChangeDevAuthKey error,ret=%x\n", ulRet);
		goto err;
	}

	printf("设备认证密钥修改成功!\n");

	pbKey = (BYTE*)"\x31\x32\x33\x34\x35\x36\x37\x38\x31\x32\x33\x34\x35\x36\x37\x38";
	ulKeyLen = strlen((LPSTR)pbKey);
	ulRet = SKF_ChangeDevAuthKey(hDev, pbKey, ulKeyLen);
	if (ulRet != SAR_OK)
	{
		printf("SKF_ChangeDevAuthKey error,ret=%x\n", ulRet);
		goto err;
	}

	printf("设备认证密钥修改为默认密钥!\n");

err:
	if (hKey != NULL)
		SKF_CloseHandle(hKey);
	if (hDev != NULL)
		SKF_DisConnectDev(hDev);
	return;
}

void ChangeUserPIN()
{ 
	ULONG	      ulSize,ulRet;
	CHAR	      szNameList[256] = {0};
	DEVHANDLE     hDev;
	CHAR		  szAdminPIN[65] = { 0 }, szAppName[65] = { 0 }, szOldPIN[65] = { 0 }, szNewPIN[65] = { 0 };
	HAPPLICATION  hApplication;
	INT           nSelAppIndex,nIndex;
	CHAR*         pszTmp;
	ULONG         ulRetryCount;
	ULONG		  ulMaxRetryCount, ulRemainRetryCount;
	BOOL		  pbDefaultPin;

	ulSize = sizeof(szNameList);
	memset(szNameList, 0x00, ulSize);
	ulRet = SKF_EnumDev(TRUE, szNameList, &ulSize); //设备
	if (ulRet != SAR_OK)
	{
		printf("SKF_EnumDev error, ret=0x%x\n", ulRet);
		goto err;
	}
	if (szNameList[0] == 0x00)
	{
		printf("no device\n");
		goto err;
	}

	ulRet = SKF_ConnectDev(szNameList, &hDev);
	if (ulRet != SAR_OK)
	{
		printf("SKF_ConnectDev error, ret=0x%x\n", ulRet);
		goto err;
	}

	ulSize = sizeof(szNameList);
	ulRet = SKF_EnumApplication(hDev, szNameList, &ulSize);
	if (ulRet != SAR_OK)
	{
		printf("SKF_EnumApplication error,ret=%x", ulRet);
		goto err;
	}

	//打印应用列表
	printf("应用列表:\n");
	pszTmp = szNameList;
	nIndex = 1;
	while (*pszTmp != 0x00)
	{
		printf(" %d.%s\n", nIndex++, pszTmp);
		pszTmp += strlen(pszTmp) + 1;
	}

	//选择应用
	printf("选择应用：\n");
	scanf("%d", &nSelAppIndex);

	if (nSelAppIndex <  1 || nSelAppIndex > nIndex)
	{
		printf("选择错误\n");
		goto err;
	}

	pszTmp = szNameList;
	for (nIndex = 1; nIndex < nSelAppIndex; ++nIndex)
	{
		pszTmp += strlen(pszTmp) + 1;
	}

	strcpy(szAppName, pszTmp);

	ulRet = SKF_OpenApplication(hDev, szAppName, &hApplication);
	if (ulRet != SAR_OK)
	{
		printf("SKF_OpenApplication error,ret=%x", ulRet);
		goto err;
	}

	//用户PIN锁定、解锁PIN测试
	ulRemainRetryCount = 10;
	while (true)
	{
		printf("请输入用户PIN:");
		scanf("%s", szOldPIN);
		if (strlen(szOldPIN) < 0x06)
		{
			printf("输入的用户PIN不规范，需要大于6字节\n");
			continue;
		}

		ulRet = SKF_VerifyPIN(hApplication, USER_TYPE, szOldPIN, &ulRetryCount);
		if (ulRet == SAR_OK)
		{
			printf("用户登录成功!\n");
			break;
		}

		ulRet = SKF_GetPINInfo(hApplication, USER_TYPE, &ulMaxRetryCount, &ulRemainRetryCount, &pbDefaultPin);
		if (ulRet != SAR_OK)
		{
			printf("SKF_GetPINInfo error,ret=%x\n", ulRet);
			goto err;
		}

		printf("当前用户PIN最大重试次数为：%x,当前最大重试次数：%x,是否为默认PIN:%s\n", ulMaxRetryCount, ulRemainRetryCount, pbDefaultPin ? "是" : "否");
		if (ulRemainRetryCount == 0)
		{
			printf("用户PIN锁定\n");
			break;
		} 
	}

	//用户PIN锁定
	if (ulRemainRetryCount == 0) 
	{
		printf("*******解锁用户PIN********\n");
		printf("请输入管理员PIN：\n");
		scanf("%s", &szAdminPIN);

		ulSize = sizeof(szAdminPIN);
		ulRet = SKF_VerifyPIN(hApplication, ADMIN_TYPE, szAdminPIN, &ulSize);
		if (ulRet != SAR_OK)
		{
			printf("SKF_VerifyPIN error,ret=%x\n", ulRet);
			goto err;
		}

		//解锁用户PIN
		printf("请输入新的用户PIN:");
		scanf("%s", szNewPIN);
		ulRetryCount = 10;
		ulRet = SKF_UnblockPIN(hApplication, szAdminPIN, szNewPIN, &ulRetryCount);
		if (ulRet != SAR_OK)
		{
			printf("SKF_UnblockPIN error,ret1=%x\n", ulRet);
			goto err;
		}
		printf("用户PIN解锁成功,PIN码已更新!\n");
	}

	//用户PIN修改
	printf("********修改用户PIN*******\n");
	printf("请输入旧的用户PIN:\n");
	scanf("%s", szOldPIN);
	printf("请输入新的用户PIN:\n");
	scanf("%s", szNewPIN);

	ulRetryCount = 10;
	ulRet = SKF_ChangePIN(hApplication, USER_TYPE, szOldPIN, szNewPIN, &ulRetryCount);
	if (ulRet != SAR_OK)
	{
		printf("SKF_ChangePIN error,ret=%x\n", ulRet);
		goto err;
	}

	printf("用户PIN修改成功!\n");

	//修改管理员PIN
	printf("********修改管理员PIN*******\n");
	printf("请输入旧的管理员PIN:\n");
	scanf("%s", szOldPIN);
	printf("请输入新的管理员PIN:\n");
	scanf("%s", szNewPIN);

	ulRetryCount = 10;
	ulRet = SKF_ChangePIN(hApplication, ADMIN_TYPE, szOldPIN, szNewPIN, &ulRetryCount);
	if (ulRet != SAR_OK)
	{
		printf("SKF_ChangePIN error,ret=%x\n", ulRet);
		goto err;
	}

	printf("管理员PIN修改成功!\n");
	
err:
	if (hApplication != NULL)
		SKF_CloseApplication(hApplication);
	if (hDev != NULL)
		SKF_DisConnectDev(hDev);

	return;
}


//数字证书导入导出
void CertificateImportAndExport()
{
	FILE	     *pSignFile = NULL,*pEncFile = NULL;
	char	     *pszTmp = NULL;
	char	     *pszSignCertFileName = "./Certificate/SignCert.cer", *pszEncCertFileName = "./Certificate/EncCert.cer";
	ULONG		  ulFileSize = 0, ulRet = 0, ulSize = 0, ulContainerNameListLen = 0;
	DEVHANDLE 	  hDev = NULL; 
	INT			  nIndex = 0,nSelIndex = 0;
	char		  szNameList[128] = { 0 }, szAppName[65] = { 0 }, szContainerNameList[128] = { 0 }, szConName[65] = { 0 };
	HAPPLICATION  hApplication = NULL;
	HCONTAINER    hContainer = NULL;
	char          szUserPIN[65] = { 0 };
	ULONG         ulRetryCount = 0,ulExportDataSize = 0;
	BYTE          bszCertData[1024] = { 0 };

	//枚举设备
	ulSize = sizeof(szNameList);
	ulRet = SKF_EnumDev(TRUE, szNameList, &ulSize);
	if (ulRet != SAR_OK)
	{
		printf("SKF_EnumDev error, ret=0x%x\n", ulRet);
		goto err;
	}

	//连接设备
	ulRet = SKF_ConnectDev(szNameList, &hDev);
	if (ulRet != SAR_OK)
	{
		printf("SKF_ConnectDev error, ret=0x%x\n", ulRet);
		goto err;
	}

	//枚举应用
	ulSize = sizeof(szNameList);
	memset(szNameList, 0x00, ulSize);
	ulRet = SKF_EnumApplication(hDev, szNameList, &ulSize);
	if (ulRet != SAR_OK)
	{
		printf("SKF_EnumApplication error, ret=0x%x\n", ulRet);
		goto err;
	}

	printf("应用列表: \n");
	nIndex = 1;
	pszTmp = szNameList;
	while (*pszTmp != 0x00)
	{
		printf("    %d. %s\n", nIndex++, pszTmp);
		pszTmp += strlen(pszTmp) + 1;
	}
	printf("选择应用：");
	scanf("%d", &nSelIndex);
	if (nSelIndex < 0 || nSelIndex >= nIndex)
	{
		printf("选择错误，操作被取消。\n");
		goto err;
	}

	pszTmp = szNameList;
	for (nIndex = 1; nIndex < nSelIndex; nIndex++)
		pszTmp += strlen(pszTmp) + 1;
	strcpy(szAppName, pszTmp);

	ulRet = SKF_OpenApplication(hDev, szAppName, &hApplication);
	if (ulRet != SAR_OK)
	{
		printf("SKF_OpenApplication error, ret=0x%x\n", ulRet);
		goto err;
	}

	printf("输入用户PIN:\n");
	scanf("%s", szUserPIN);
	ulRet = SKF_VerifyPIN(hApplication, USER_TYPE, szUserPIN, &ulRetryCount);
	if (ulRet != SAR_OK)
	{
		printf("SKF_VerifyPIN error,ret=%x\n", ulRet);
		goto err;
	}

	memset(szNameList, 0x00, sizeof(szNameList));
	ulSize = sizeof(szNameList);
	ulRet = SKF_EnumContainer(hApplication, szNameList, &ulSize);
	if (ulRet != SAR_OK)
	{
		printf("SKF_EnumContainer is error,ret=%x\n", ulRet);
		goto err;
	}

	strcpy(szConName, "CERTTEST_CON");
	pszTmp = szNameList;
	while (*pszTmp != 0x00)
	{
		if (0 == strcmp(pszTmp, szConName))
		{
			SKF_DeleteContainer(hApplication, szConName);
			break;
		}
		pszTmp += strlen(pszTmp) + 1;
	}

	ulRet = SKF_CreateContainer(hApplication,szConName,&hContainer);
	if (ulRet != SAR_OK)
	{
		printf("SKF_CreateContainer is error,ret = %x\n", ulRet);
		goto err;
	}
	printf("创建测试证书容器%s成功\n", szConName);


	StrToHex(pszSignCertData,strlen(pszSignCertData),bszCertData);
	ulSize = strlen(pszSignCertData) / 2;
	ulRet = SKF_ImportCertificate(hContainer, TRUE, bszCertData, ulSize);
	if (ulRet != SAR_OK)
	{
		printf("SKF_ImportCertificate is error,ret=%x\n", ulRet);
		goto err;
	}
	printf("成功导入签名证书\n");

	memset(bszCertData, 0x00, sizeof(bszCertData));
	StrToHex(pszEncCertData, strlen(pszEncCertData), bszCertData);
	ulSize = strlen(pszEncCertData) / 2;
	ulRet = SKF_ImportCertificate(hContainer,FALSE,bszCertData, ulSize);
	if (ulRet != SAR_OK)
	{
		printf("SKF_ImportCertificate is error,ret=%x\n", ulRet);
		goto err;
	}
	printf("成功导入加密证书\n");


	//导出签名证书
	memset(bszCertData, 0x00, sizeof(bszCertData));
	ulSize = sizeof(bszCertData);
	ulRet = SKF_ExportCertificate(hContainer, TRUE, bszCertData,&ulSize);
	if (ulRet != SAR_OK)
	{
		printf("SKF_ExportCertificate error,ret=%x\n", ulRet);
		goto err;
	}

	printf("导出签名证书成功！\n");


	pSignFile = fopen(pszSignCertFileName, "wb+");
	if (pSignFile == NULL)
	{
		printf("签名证书文件创建失败!\n");
		goto err;
	}

	fseek(pSignFile, 0, SEEK_END);
	ulRet = fwrite(bszCertData, sizeof(char), ulSize, pSignFile);
	if (ulRet != ulSize)
	{
		printf("签名证书文件写入失败！\n");
		goto err;
	}

	printf("签名证书文件写入成功！\n");

	//导出加密证书
	memset(bszCertData, 0x00, sizeof(bszCertData));
	ulSize = sizeof(bszCertData);
	ulRet = SKF_ExportCertificate(hContainer, FALSE, bszCertData, &ulSize);
	if (ulRet != SAR_OK)
	{
		printf("SKF_ExportCertificate error,ret=%x\n", ulRet);
		goto err;
	}

	printf("导出加密证书成功！\n");


	pEncFile = fopen(pszEncCertFileName, "wb+");
	if (pEncFile == NULL)
	{
		printf("加密证书文件创建失败!\n");
		goto err;
	}

	fseek(pEncFile, 0, SEEK_END);
	ulRet = fwrite(bszCertData, sizeof(char), ulSize, pEncFile);
	if (ulRet != ulSize)
	{
		printf("加密证书文件写入失败！\n");
		goto err;
	}

	printf("加密证书文件写入成功！\n");

err:
	if (pSignFile != NULL)
		fclose(pSignFile);
	if (pEncFile != NULL)
		fclose(pEncFile);
	if (hContainer != NULL)
		SKF_CloseContainer(hContainer);
	if (hApplication != NULL)
		SKF_CloseApplication(hApplication);
	if (hDev != NULL)
		SKF_DisConnectDev(hDev);

	return;
}

int main()
{  
	bool bRet = loadDll();
	if (!bRet)
	    printf("Load dll failed\n");

	int nSelect;

	while (true)
	{
		printf("*************************\n");
		printf("1.设备信息\n");
		printf("2.应用操作\n");
		printf("3.SM2签名/验签\n");
		printf("4.SM3摘要\n");
		printf("5.文件读写\n");
		printf("6.SM4加密/解密\n");
		printf("7.RSA签名/验签\n");
		printf("8.设备认证\n");
		printf("9.修改用户PIN\n");
		printf("10.数字证书导入导出\n");
		printf("11.导出SM2公钥\n");
		printf("0.退出\n");
		printf("*************************\n");
		printf("请输入：\n");
		scanf("%d", &nSelect);

		switch (nSelect)
		{
		case 0:
			if (hDll)
				FreeLibrary(hDll);
			return 0;
		case 1:
			DevInfo();  //设备信息
			break;
		case 2:   
			AppOpt(); //创建应用
			break;
		case 3:
			SM2SignatureVerification();  //验签
			break;
		case 4:
			SM3Hash();  //SM3 Hash处理
			break;
		case 5:
			FileTest(); //文件测试
			break;
		case 6:
			SM4EncryptionAndDecryption(); //SM4加解密
			break;
		case 7:
			RSASignatureVerification();  //RSA签名、验签
			break;
		case 8:
			DevVerify(); //设备认证
			break;
		case 9:
			ChangeUserPIN(); //修改用户PIN
			break;
		case 10:
			CertificateImportAndExport(); //数字证书导入导出
			break;
		case 11:
			ExportPublikKey();
			break;

		default:
			break;
		}
	}
	return 0;
}

