#pragma once
#include "DeviceInterface.h"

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

