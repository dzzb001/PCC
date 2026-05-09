
//加载海康dev sdk
#pragma once

#ifdef _WIN32
#ifndef CALLBACK
#define CALLBACK __stdcall
#endif
#else
#define CALLBACK 
#define HINSTANCE void* 
#endif // _WIN32

#include "ThrdSdk/3rd_decodelib.h"

namespace HIKVISION_DEVICE_SDK
{
	extern	HINSTANCE hDecodeSDK;
	extern	bool LoadDecodeSDK();
	extern	bool FreeDecodeSDK();

	typedef int(CALLBACK *pDevSdk_Init)(fDisConn cbDisConnect, __int64 dwUser);
	typedef int(CALLBACK *pDevSdk_DeInit)();
	typedef void(CALLBACK* pDevSdk_SetAutoReconnect)(fHaveReconn cbAutoConnect, __int64 dwUser);
	typedef void(CALLBACK* pDevSdk_SetNetworkParam)(stuDEV_NET_PARAM* pParam);
	typedef long long(CALLBACK* pDevSdk_Login)(const char* sIp, int port, const char* sUser, const char* sPassword);
	typedef int(CALLBACK* pDevSdk_Logout)(long long lHandle);
	typedef int(CALLBACK* pDevGetSdkFactoryName)(char(*pName)[64]);
	typedef bool(CALLBACK* pDevSdk_SubDescribe)(long long lHandle, bool bStart, long lKeepTime, long  lInterTime);
	typedef int(CALLBACK* pDevSdk_SetGPSRecvCallback)(long long lHandle, fGPSRcvCallback fuc, void* pContext);
	typedef bool(CALLBACK* pDevSdk_QueryChannalCount)(long long lHandle, stuNET_CHN_COUNT_INFO* info);
	typedef bool(CALLBACK* pDevSdk_QueryChannalState)(long long lHandle, int channalNo);
	typedef bool(CALLBACK* pDevSdk_QueryChannelName)(long long lHandle, char* pChannelName, int maxlen, int* nChannelCount);

	typedef bool(CALLBACK* pDevSdk_Net_QueryDvrConfig)(long long lHandle, BYTE(*States)[128]);

	typedef long long (CALLBACK* pDevSdk_Real_Play)(long long lHandle, int nChannel, void* hWnd, PDEV_PLAY_REQ_L pstPlayReq);
	typedef int(CALLBACK* pDevSdk_Stop_Real_Play)(long long lRealHandle);

	typedef long long(CALLBACK* pDevSdk_Playback)(long long lHandle, int nChannel, void* hWnd, __int64 i64StartTimeStamp, __int64 i64EndTimeStamp, PDEV_PLAY_REQ_L pstPlayReq);
	typedef int(CALLBACK* pDevSdk_StopPlayback)(long long lRealHandle);

	typedef bool(CALLBACK* pDevSdk_Net_PausePlayBack)(long long lHistoryHandle, bool bPause);
	typedef bool(CALLBACK* pDevSdk_Net_SetPlaySpeed)(long long lHistoryHandle, int nSpeed);
	typedef bool(CALLBACK* pDevSdk_Net_SeekPlayBack)(long long lHistoryHandle, unsigned int  offsettime);

	typedef bool(CALLBACK* pDevSdk_Net_QueryRecordFile)(long long lLoginID, int nChannelId, int nRecordType, __int64 tBegin, __int64 tEnd, LP_RECORDFILE_INFO pFileInfo, int maxlen, int* filecount, int waittime);

	typedef bool(CALLBACK* pDevSdk_GetPtz)(long long lHandle, int nChannelId, stuPtz_position* pPtzInfo);
	typedef bool(CALLBACK* pDevSdk_SetPtz)(long long lHandle, int nChannelId, stuPtz_position pPtzInfo);

	typedef bool(CALLBACK* pDevSdk_GetViewRange)(long long lHandle, int nChannelId, sutViewRange* pAngle);
	typedef bool(CALLBACK* pDevSdk_SetViewRange)(long long lHandle, int nChannelId, sutViewRange angle);

	typedef bool(CALLBACK* pDevSdk_PtzControlEx)(long long lHandle, int nChannelId, _3rd_PTZControlType dwPTZCommand, long lParam1, long lParam2, long lParam3, bool bStop);
	typedef bool(CALLBACK* pDevSdk_PtzControl)(long long lHandle, int nChannelId, _3rd_PTZControlType dwPTZCommand, stuPan params, bool bStop);

	typedef bool(CALLBACK* pDevSdk_CapturePicture)(long long lHandle, char* sFileName);

	extern pDevSdk_Init						DevSdk_Init;					//sdk 初始化，只需要调用一次
	extern pDevSdk_DeInit					DevSdk_DeInit;					//只需要调用一次
	extern pDevSdk_SetAutoReconnect			DevSdk_SetAutoReconnect;			//开始实时预览
	extern pDevSdk_SetNetworkParam			DevSdk_SetNetworkParam;
	extern pDevSdk_Login					DevSdk_Login;
	extern pDevSdk_Logout					DevSdk_Logout;
	extern pDevGetSdkFactoryName			DevGetSdkFactoryName;
	extern pDevSdk_SubDescribe				DevSdk_SubDescribe;
	extern pDevSdk_SetGPSRecvCallback		DevSdk_SetGPSRecvCallback;
	extern pDevSdk_QueryChannalCount		DevSdk_QueryChannalCount;
	extern pDevSdk_QueryChannalState		DevSdk_QueryChannalState;
	extern pDevSdk_QueryChannelName			DevSdk_QueryChannelName;
	extern pDevSdk_Net_QueryDvrConfig		DevSdk_Net_QueryDvrConfig;

	extern pDevSdk_Real_Play				DevSdk_Real_Play;
	extern pDevSdk_Stop_Real_Play			DevSdk_Stop_Real_Play;

	extern pDevSdk_Playback					DevSdk_Playback;
	extern pDevSdk_StopPlayback				DevSdk_StopPlayback;

	extern pDevSdk_Net_PausePlayBack		DevSdk_Net_PausePlayBack;
	extern pDevSdk_Net_SetPlaySpeed			DevSdk_Net_SetPlaySpeed;
	extern pDevSdk_Net_SeekPlayBack			DevSdk_Net_SeekPlayBack;

	extern pDevSdk_Net_QueryRecordFile      DevSdk_Net_QueryRecordFile;
	//查询系统能力集
	//CLIENT_QueryNewSystemInfoEx
	extern pDevSdk_GetPtz					DevSdk_GetPtz;
	extern pDevSdk_SetPtz					DevSdk_SetPtz;
	extern pDevSdk_PtzControlEx				DevSdk_PtzControlEx;
	extern pDevSdk_PtzControl				DevSdk_PtzControl;

	extern pDevSdk_GetViewRange				DevSdk_GetViewRange;
	extern pDevSdk_SetViewRange				DevSdk_SetViewRange;

	extern pDevSdk_CapturePicture			DevSdk_CapturePicture;
}