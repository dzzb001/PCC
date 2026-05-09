#include "DaHuaDevice.h"
#include "Dahua_dev_Interface.h"
#include <Poco/Logger.h>

//#include "osgTool.h"

CDaHuaDevice::CDaHuaDevice()
{
}

CDaHuaDevice::~CDaHuaDevice()
{
	if (m_hLogin >= 0)
		Logout(m_hLogin);
}

long long CDaHuaDevice::Login(char* ip, int port, char* sUser, char* sPassword)
{
	std::lock_guard<std::mutex> lock(m_mutexLogin);
	if (DAHUA_DEVICE_SDK::DevSdk_SetNetworkParam)
	{
		stuDEV_NET_PARAM param = { 0 };
		param.nConnectTryNum = 3;
		DAHUA_DEVICE_SDK::DevSdk_SetNetworkParam(&param);
	}

	if (DAHUA_DEVICE_SDK::DevSdk_Login)
	{
		Poco::Logger::get("BallCenter").information("start login");
		m_hLogin = DAHUA_DEVICE_SDK::DevSdk_Login(ip, port, sUser, sPassword);
		if (m_hLogin >= 0)
		{
			Poco::Logger::get("BallCenter").information("登录设备成功%s, port %d", std::string(ip), port);
		}
		else
			return m_hLogin;
	}
	else {
		Poco::Logger::get("BallCenter").information("登录设备失败%s, port %d", std::string(ip), port);
		return -1;
	}
	return m_hLogin;
}

int CDaHuaDevice::Logout(long long lHandle)
{
	std::lock_guard<std::mutex> lock(m_mutexLogin);
	if (!DAHUA_DEVICE_SDK::DevSdk_Logout(lHandle))
	{
		//Log(Tool::Info, "大华登出设备成功Logout handle[%lld]", lHandle);
		lHandle = -1;
		return 0;
	}
	else {
		//Log(Tool::Info, "大华登出设备失败Logout handle[%lld]", lHandle);
		return -1;
	}
}
int CDaHuaDevice::GetCameraParamInfo(int nCh, CameraOriginParam OriginInfo, PCameraParam pInfo)
{
#if 0
	if (m_hLogin < 0)
	{
		//Log(Tool::Warning, "dahua device is't login");
		return -1;
	}
	stuPtz_position info = { 0 };
	if (DAHUA_DEVICE_SDK::DevSdk_GetPtz && DAHUA_DEVICE_SDK::DevSdk_GetPtz(m_hLogin, nCh, &info))
	{
		pInfo->Orientation = info.fPTZTilt + OriginInfo.originOrientation;
		if (pInfo->Orientation > 360)
			pInfo->Orientation = pInfo->Orientation - 360;

		pInfo->PitchAngle = info.fPTZPan + OriginInfo.originPitchAngle;
		if (pInfo->PitchAngle > 360)
			pInfo->PitchAngle = pInfo->PitchAngle - 360;

		pInfo->zoom = info.fPTZZoom;

		if (pInfo->zoom <= 0)
			pInfo->zoom = 1;

		//获取视场角
		float fAspect = 1920.0 / 1080.0;
		CCoordRotateAngle::GetCameraViewRange(OriginInfo, fAspect, pInfo->zoom, pInfo->HorizontalAngle, pInfo->VerticalAngle);
		return 0;
	}
	else
		return -1;
#else
	return 0;
#endif
}

int CDaHuaDevice::SetCameraPtz(int nCh, CameraParam Info)
{
	Poco::Logger::get("BallCenter").information("start SetCameraPtz");
	stuPtz_position infoTemp = { 0 };
	infoTemp.fPTZPan = Info.PitchAngle;
	infoTemp.fPTZTilt = Info.Orientation;
	infoTemp.fPTZZoom = Info.zoom;
	if (DAHUA_DEVICE_SDK::DevSdk_SetPtz)
	{
		Poco::Logger::get("BallCenter").information("start SetCameraPtz1");
		if (DAHUA_DEVICE_SDK::DevSdk_SetPtz(m_hLogin, nCh, infoTemp))
		{
			return 0;
		}
	}
	return -1;
}

int CDaHuaDevice::PtzControlEx(int nCh, _3rd_PTZControlType dwPTZCommand, long lParam1, long lParam2, long lParam3, bool bStop)
{
	if (DAHUA_DEVICE_SDK::DevSdk_PtzControlEx)
	{
		if (DAHUA_DEVICE_SDK::DevSdk_PtzControlEx(m_hLogin, nCh, dwPTZCommand, lParam1, lParam2, lParam3, bStop))
		{
			return 0;
		}
	}
	return -1;
}