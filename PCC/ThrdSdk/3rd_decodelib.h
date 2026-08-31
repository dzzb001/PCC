#ifndef _3rd_DECODELIB_H
#define _3rd_DECODELIB_H


#ifdef _WIN32
#define _3RD_DEV_DECODE_API __declspec(dllexport)
#include <Windows.h>
#ifndef CALLBACK
#define CALLBACK __stdcall
#endif
#else

#define _3RD_DEV_DECODE_API 
#define CALLBACK 

#ifndef HIKVISION_DEV_SDK  //海康定义的类型我们的冲突了
typedef unsigned char      BYTE;
typedef long long		   __int64;
typedef unsigned int       DWORD;
typedef __int64			   INT64;

typedef unsigned int	   HWND;
#endif

//typedef BOOL  bool;  //#define BOOL        int, 大华这样定义了，因此冲突了。

// 避免与大华SDK的BOOL定义冲突
#ifndef BOOL
#ifdef _WIN32
typedef int BOOL;
#define TRUE 1
#define FALSE 0
#else
typedef unsigned char BOOL;
#define TRUE 1
#define FALSE 0
#endif
#endif

#endif // _WIN32

typedef enum _3rd_PTZ_ControlType
{
	PTZ_UP_CONTROL = 0,                      // 上
	PTZ_DOWN_CONTROL,                        // 下
	PTZ_LEFT_CONTROL,                        // 左
	PTZ_RIGHT_CONTROL,                       // 右
	PTZ_LEFTTOP,							 // 左上
	PTZ_RIGHTTOP,                         // 右上
	PTZ_LEFTDOWN,                         // 左下
	PTZ_RIGHTDOWN,                        // 右下
	PTZ_ZOOM_ADD_CONTROL,			      //变倍+
	PTZ_ZOOM_DEC_CONTROL,				  //变倍- 
	PTZ_EXTPTZ_FASTGOTO					  //拉框定位，支持放大缩小
} _3rd_PTZControlType;

typedef enum _LoginError {
	PASSWORD_ERROR = -1000,				//密码错误
	USER_ERROR = -1001,					//用户名不存在
	NETWORK_FAIL_CONNECT = -1002		//设备连接失败，设备不在线或者连接超时
};

typedef struct
{
	int                 nWaittime;                              // 等待超时时间(毫秒为单位),为0默认5000ms
	int                 nConnectTime;                           // 连接超时时间(毫秒为单位),为0默认1500ms
	int                 nConnectTryNum;                         // 连接尝试次数,为0默认1次
	int                 nGetDevInfoTime;                        // 获取设备信息超时时间,为0默认1000ms
	BYTE                bReserved[4];                           // 保留字段字段
} stuDEV_NET_PARAM;

typedef struct 
{
	DWORD                                   dwSize;
	int                                     nMaxTotal;
	int                                     nCurTotal;
	int                                     nMaxLocal;							// 模拟通道个数（海康大华此值意义不一样）
	int										nStartChan;							// 模拟通道起始位置
	int										nStartDChan;						// 数字通道起始位置
	int                                     nCurLocal;
	int                                     nMaxRemote;							// 数字通道 个数
	int                                     nCurRemote;
	char									RemoteIps[16*128];				    // 远程通道ip //外部维护内存释放
	int										nSD[64];							// 球机通道号,存储球机对应的通道号
	int										nSDCount;							// 球机通道个数
}stuNET_CHN_COUNT_INFO;


// 录像文件信息
typedef struct _NET_RECORDFILE_INFO
{
	unsigned int        ch;                         // 通道号
	char                filename[124];              // 文件名
	unsigned int        framenum;                   // 文件总帧数
	unsigned int        size;                       // 文件长度, 单位为Kbyte
	__int64             starttime;                  // 开始时间
	__int64             endtime;                    // 结束时间
	BYTE                nRecordFileType;            // 录象文件类型  0：普通录象；1：报警录象；2：移动检测；3：卡号录象；4：图片, 5: 智能录像, 19: POS录像, 255:所有录像
	BYTE                bImportantRecID;            // 0:普通录像 1:重要录像
	BYTE                bRecType;                   // 0-主码流录像 1-辅码1流录像 2-辅码流2 3-辅码流3录像	
} _RECORDFILE_INFO, * LP_RECORDFILE_INFO;

//球机精确位置信息
typedef struct _stuPtz_position {
	float   fPTZPan;
	float   fPTZTilt;
	float   fPTZZoom;
	char    bReserved[128];                           // 保留字段字段, 这个字段目前只有宇视平台需要
}stuPtz_position;

//球机云台控制结构体
typedef struct _stuPan {
	long   lParam1;
	long   lParam2;
	long   lParam3;
	char    bReserved[128];                           // 保留字段字段, 这个字段目前只有宇视平台需要
}stuPan;

//球机云台控制结构体
typedef struct _stuPanEx {
	long   lParam1;
	long   lParam2;
	long   lParam3;
	int    nCh;
	char    strCh[128];                           // 保留字段字段, 这个字段目前只有宇视平台需要
	char    bReserved[128];                           // 保留字段字段, 这个字段目前只有宇视平台需要
}stuPanEx;

typedef struct _sutViewRange {
	float    fHorFieldAngle;
	float    fVerFieldAngle;
}sutViewRange;

//云台转动角度范围，单位：度
typedef struct stuCFG_PTZ_MOTION_RANGE_
{
	int                 nHorizontalAngleMin;       // 水平角度范围最小值,单位:度
	int                 nHorizontalAngleMax;       // 水平角度范围最大值,单位:度
	int                 nVerticalAngleMin;          // 垂直角度范围最小值,单位:度
	int                 nVerticalAngleMax;          // 垂直角度范围最大值,单位:度
}stuCFG_PTZ_MOTION_RANGE;

//云台能力集
typedef struct stuCFG_PTZ_PROTOCOL_CAPS_INFO_
{
	BOOL                bPan;                       // 是否支持云台水平摆动
	BOOL                bTile;                      // 是否支持云台垂直摆动
	BOOL                bZoom;                      // 是否支持云台变倍
	BOOL                bFocus;                     // 是否支持云台变焦
	stuCFG_PTZ_MOTION_RANGE stuPtzMotionRange;      // 云台转动角度范围，单位：度
	DWORD						dwZoomMax;					// 变倍最大值
	DWORD						dwZoomMin;					// 变倍最小值
}stuCFG_PTZ_PROTOCOL_CAPS_INFO;

typedef void (CALLBACK* fGPSRcvCallback)(long long lLoginID, double lon, double lat, double height, void *pContext,const char *cFactoryName);
typedef void (CALLBACK* fDisConn)(__int64 lLoginID, char* sFactory, char* pchDVRIP, long nDVRPort, __int64 dwUser);
typedef void (CALLBACK* fHaveReconn)(__int64 lLoginID, char* pchDVRIP, long nDVRPort, __int64 dwUser);

/*
* 目前支持ffmpeg 解码、海康平台解码、 海康、大华、宇视设备解码、以及SyzGb解码
*/

// 取流、播放消息回调
// i64PlayHandle：预览或回放接口返回的句柄，当回调的是语音对讲取流消息时，该值无效值（-1）
// iMsg：消息类型，1-播放开始 2-播放结束（视频预览无此消息） 3-播放异常 10-取流开始 11-取流结束 12-取流异常 50-异步时发起取流请求成功 51-异步时发起取流请求失败
typedef void(CALLBACK* pfnDev_MsgCallback)(INT64 i64PlayHandle, int iMsg, void* pUserData);

/************************************************
* 解码回调函数指针
* i64PlayHandle：预览或回放接口返回的句柄
* pDataArray：YUV数据数组（需当成二进制数据来解析）
* iDataLen：流数据长度
* iWidth：图像宽度
* iHeight：图像高度
* iFrameType：图像YUV类型（syz cpu类型为yuv420 (plane)，值为1，syz gpu为 ` (plane),值为2，syz cpu类型为yuv420 (paket),海康为YV12(paket ,pData[0]为array,LineSize[0]为array size)，值为3）/连续内存syz type 为4  syz uv 与海康相反
* iTimeStamp：时间戳
* pUserData：用户数据
* 注意：收到数据立即返回，否则会影响视频流畅
*************************************************/
typedef void (CALLBACK* pfnDev_DecodeDataCallback)(INT64 i64PlayHandle, unsigned char* pData, int nSize, int iWidth, int iHeight, int iFrameType, INT64 iTimeStamp, void* pUserData);

typedef struct dev_streaminfo2
{
	pfnDev_MsgCallback fnMsg;						// 播放、取流消息回调
	pfnDev_DecodeDataCallback fnDecodedStream;		// 解码后的YUV数据回调，注意开启了GPU硬解不支持回调解码后数据，即时指定了回调也不起效
	void* pUserData;								// 用户数据
	char szReserve[64];
}DEV_PLAY_REQ_L, * PDEV_PLAY_REQ_L;

#ifdef __cplusplus
extern "C"
{
#endif // _cplusplus
	/*********************
	* sdk初始化
	* 调用一次即可
	**********************/
	_3RD_DEV_DECODE_API int DevSdk_Init(fDisConn cbDisConnect, __int64 dwUser);

	/*********************
	* sdk反初始化
	* 调用一次即可
	**********************/
	_3RD_DEV_DECODE_API int DevSdk_DeInit();

	/**********************
	* 设置自动重连成功回调
	*
	**********************/
	_3RD_DEV_DECODE_API void DevSdk_SetAutoReconnect(fHaveReconn cbAutoConnect, __int64 dwUser);

	/**********************
	* 设置登录网络参数
	*  pParam：外部创建释放
	**********************/
	_3RD_DEV_DECODE_API void DevSdk_SetNetworkParam(stuDEV_NET_PARAM *pParam);

	/**********************
	* 设备登录
	**********************/
	_3RD_DEV_DECODE_API long long DevSdk_Login(const char* sIp, int port, const char* sUser, const char* sPassword);

	/**********************
	* 设备登出
	**********************/
	_3RD_DEV_DECODE_API int DevSdk_Logout(long long lHandle);

	/**********************
	* 获取sdk厂商名称
	**********************/
	_3RD_DEV_DECODE_API int DevGetSdkFactoryName(char(*pName)[64]);

	/**********************
	* 位置信息订阅
	**********************/
	_3RD_DEV_DECODE_API bool DevSdk_SubDescribe(long long lHandle, bool bStart, long lKeepTime, long  lInterTime);

	/**********************
	* 位置信息订阅回调
	**********************/
	_3RD_DEV_DECODE_API int DevSdk_SetGPSRecvCallback(long long lHandle, fGPSRcvCallback fuc, void* pContext);

	/**********************
	* 查询设备channal信息
	**********************/
	_3RD_DEV_DECODE_API bool DevSdk_QueryChannalCount(long long lHandle, stuNET_CHN_COUNT_INFO* info);

	/**********************
	* 查询chananel状态
	**********************/
	_3RD_DEV_DECODE_API bool DevSdk_QueryChannalState(long long lHandle, int channalNo);

	/**********************
	* 查询channal名称
	* 查询设备通道名称(pChannelName内存由用户申请释放)
	**********************/
	_3RD_DEV_DECODE_API bool DevSdk_QueryChannelName(long long lHandle, char* pChannelName, int maxlen, int* nChannelCount);

	/**********************
	* 播放实时视频
	* lHandle:设备登录句柄
	* nChannel:播放通道号
	* hWnd:播放窗口
	* Ret:返回播放句柄
	**********************/
	_3RD_DEV_DECODE_API long long DevSdk_Real_Play(long long lHandle, int nChannel, void* hWnd, PDEV_PLAY_REQ_L pstPlayReq);

	/**********************
	* 停止播放实时视频
	**********************/
	_3RD_DEV_DECODE_API int DevSdk_Stop_Real_Play(long long lRealHandle);

	/**********************
	*播放历史
	**********************/

	_3RD_DEV_DECODE_API long long DevSdk_Playback(long long lHandle, int nChannel, void* hWnd, __int64 i64StartTimeStamp, __int64 i64EndTimeStamp, PDEV_PLAY_REQ_L pstPlayReq);
	
	/**********************
	* 停止历史
	**********************/
	_3RD_DEV_DECODE_API int DevSdk_StopPlayback(long long lHistoryHandle);

	
	/**********************
	* 历史视频播放控制
	* nPause: 为TRUE 暂停，nPause为FLASE 恢复 
	* 暂停或者恢复播放
	* 成功返回TRUE，不成功返回FALSE
	**********************/
	_3RD_DEV_DECODE_API bool DevSdk_Net_PausePlayBack(long long lHistoryHandle, bool bPause);

	/**********************
	* 设置播放速度
	* nSpeed: 播放速度,控制参数为速度取值：16、8、4、2、1、-2、-4、-8、-16，依次由快放至慢放
	**********************/
	_3RD_DEV_DECODE_API bool DevSdk_Net_SetPlaySpeed(long long lHistoryHandle, int nSpeed);

	/**********************
	* seek
	**********************/
	_3RD_DEV_DECODE_API bool DevSdk_Net_SeekPlayBack(long long lHistoryHandle, unsigned int  offsettime);

	/**********************
	* 查询指定时间段内所有录像文件
	* nRecordType 0 指查询所有录像文件
	**********************/
	_3RD_DEV_DECODE_API bool DevSdk_Net_QueryRecordFile(long long lLoginID, int nChannelId, int nRecordType, __int64 tBegin, __int64 tEnd, LP_RECORDFILE_INFO pFileInfo, int maxlen, int *filecount, int waittime);

	/**********************
	* 查询指定CHNNALE状态
	* 
	**********************/
	_3RD_DEV_DECODE_API bool DevSdk_Net_QueryDvrConfig(long long lHandle, BYTE(*States)[128]);

	/*
	* 查询ptz精确位置
	*/
	_3RD_DEV_DECODE_API bool DevSdk_GetPtz(long long lHandle, int nChannelId, stuPtz_position *pPtzInfo);

	/*
	* 设置球机ptz位置 
	*/
	_3RD_DEV_DECODE_API bool DevSdk_SetPtz(long long lHandle, int nChannelId, stuPtz_position pPtzInfo);


	/*
	* 云台控制
	* lParam1 控制速度，海康、宇视、大华水平速度
	* lParam2 控制速度 大华垂直速度
	*/
	_3RD_DEV_DECODE_API bool DevSdk_PtzControlEx(long long lHandle, int nChannelId, _3rd_PTZControlType dwPTZCommand, long lParam1, long lParam2, long lParam3, bool bStop);

	/*
	*params
			bReserved  宇视平台摄像头id
	*/
	_3RD_DEV_DECODE_API bool DevSdk_PtzControl(long long lHandle, int nChannelId, _3rd_PTZControlType dwPTZCommand, stuPan params, bool bStop);
		
	///****************************************************************************                 
	/// @brief   : 获取视场域                                                                
	///****************************************************************************
	_3RD_DEV_DECODE_API bool DevSdk_GetViewRange(long long lHandle, int nChannelId, sutViewRange* pAngle);

	///****************************************************************************                 
	/// @brief   : 设置可视域                                                                 
	///****************************************************************************
	_3RD_DEV_DECODE_API bool DevSdk_SetViewRange(long long lHandle, int nChannelId, sutViewRange angle);


	///****************************************************************************                 
	/// @brief   : 获取云台能力集                                                                
	///****************************************************************************
	_3RD_DEV_DECODE_API bool DevSdk_GetPtzCapsInfo(long long lHandle, int nChannelId, stuCFG_PTZ_PROTOCOL_CAPS_INFO *pInfo);

	///****************************************************************************                 
	/// @brief   : 释放云台占用，目前只有宇视平台再用                                                             
	///****************************************************************************
	_3RD_DEV_DECODE_API int DevSdk_PtzRelease(long long lHandle, stuPanEx pInfo);

	///****************************************************************************                 
	/// @brief   : 抓图                                                         
	///****************************************************************************
	_3RD_DEV_DECODE_API bool DevSdk_CapturePicture(long long lHandle,char *sFileName);
#ifdef __cplusplus
}
#endif // 11/7/2023 
#endif