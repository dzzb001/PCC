#pragma once
#include "DeviceInterface.h"

/*
* 功能：
* 1、登录设备，查询设备channel。
* 2、通过mqtt上报设备channel
* 3、通过mqtt上报设备心跳（只上报在线的channel)
*/
class CDaHuaDevice : public CDeviceInterface 
{
public:
	CDaHuaDevice();
	~CDaHuaDevice();
	virtual long long Login(char* ip, int port, char* sUser, char* sPassword);
	virtual int		  Logout(long long lHandle);

	virtual int		  GetCameraParamInfo(int nCh, CameraOriginParam OriginInfo, PCameraParam pInfo);
	virtual int		  SetCameraPtz(int nCh, CameraParam Info);
	virtual int		  SetCameraPtz(std::string strCh, CameraParam Info) { return 0; };
	virtual int       DevSdk_PtzRelease(stuPanEx Info) { return -1; };

	virtual int	  PtzControlEx(int nCh, _3rd_PTZControlType dwPTZCommand, long lParam1, long lParam2, long lParam3, bool bStop);

public:
};

