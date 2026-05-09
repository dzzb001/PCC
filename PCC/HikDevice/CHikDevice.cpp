#include "CHikDevice.h"
#include "Hikvison_dev_Interface.h"

#include "Poco/Logger.h"

CHikDevice::CHikDevice()
{
}

CHikDevice::~CHikDevice()
{
	if (m_hLogin >= 0)
		Logout(m_hLogin);
}

static void HikGPSRcvCallback_s(long long lLoginID, double lon, double lat, double height, void* pContext, const char* cFactoryName)
{
	//Log("%i64d lon:%f lat:%f height:%f, name:%s", lLoginID, lon, lat, height, cFactoryName);
}
long long CHikDevice::Login(char* ip, int port, char* sUser, char* sPassword)
{
	std::lock_guard<std::mutex> lock(m_mutexLogin);
	if (HIKVISION_DEVICE_SDK::DevSdk_SetNetworkParam)
	{
		stuDEV_NET_PARAM param = { 0 };
		HIKVISION_DEVICE_SDK::DevSdk_SetNetworkParam(&param);
	}

	if (HIKVISION_DEVICE_SDK::DevSdk_Login)
	{
		m_hLogin = HIKVISION_DEVICE_SDK::DevSdk_Login(ip, port, sUser, sPassword);
		if (m_hLogin >= 0)
		{
			Poco::Logger::get("BallCenter").information("登录设备成功%s, port %d", std::string(ip), port);
			return m_hLogin;
		}
		else
			return m_hLogin;
	}
	else {
		Poco::Logger::get("BallCenter").information("登录设备失败%s, port %d", std::string(ip), port);
		return -1;
	}
}

int CHikDevice::Logout(long long lHandle)
{
	std::lock_guard<std::mutex> lock(m_mutexLogin);
	if (HIKVISION_DEVICE_SDK::DevSdk_Logout) {
		if (!HIKVISION_DEVICE_SDK::DevSdk_Logout(lHandle))
		{
			m_hLogin = -1;
			//Log(Tool::Info, "登出海康设备成功 login handle[%lld]", lHandle);
			return 0;
		}
	}
	//Log(Tool::Info, "登出海康设备失败 login handle[%lld]", lHandle);
	return -1;
}

int	CHikDevice::SetPSRecvCallback(long long lHandle, fGPSRcvCallback fuc, void* pContext)
{
	if (HIKVISION_DEVICE_SDK::DevSdk_SetGPSRecvCallback)
	{
		if (!HIKVISION_DEVICE_SDK::DevSdk_SetGPSRecvCallback(lHandle, /*fuc*/HikGPSRcvCallback_s, /*pContext*/nullptr))
		{
			return 0;
		}
	}
	return -1;
}

int	CHikDevice::GetCameraParamInfo(int nCh, CameraOriginParam OriginInfo, PCameraParam pInfo)
{
#if 0
	stuPtz_position info = { 0 };
	if (HIKVISION_DEVICE_SDK::DevSdk_GetPtz && HIKVISION_DEVICE_SDK::DevSdk_GetPtz(m_hLogin, nCh, &info))
	{
		pInfo->PitchAngle = info.fPTZPan;
		pInfo->Orientation = info.fPTZTilt;

		pInfo->Orientation += OriginInfo.originOrientation;
		if (pInfo->Orientation > 360)
			pInfo->Orientation = pInfo->Orientation - 360;

		pInfo->PitchAngle += OriginInfo.originPitchAngle;
		if (pInfo->PitchAngle > 360)
			pInfo->PitchAngle = pInfo->PitchAngle - 360;

		pInfo->zoom = info.fPTZZoom;

		//Log(Tool::Info, "p %f t %f z %d", pInfo->Orientation, pInfo->PitchAngle, pInfo->zoom);

		if (pInfo->zoom <= 0)
			pInfo->zoom = 1;
		//获取视场角
		float fAspect = 1920.0 / 1080.0;
		//if (m_nWidth > 0 && m_nHeight > 0)
		//fAspect = (float)m_nWidth / (float)m_nHeight;
		CCoordRotateAngle::GetCameraViewRange(OriginInfo, fAspect, pInfo->zoom, pInfo->HorizontalAngle, pInfo->VerticalAngle);

		return 0;
	}
	else
		return -1;
#else
	return -1;
#endif
}

int	CHikDevice::SetCameraPtz(int nCh, CameraParam Info)
{
	Poco::Logger::get("BallCenter").information("hik start SetCameraPtz");
	stuPtz_position infoTemp = { 0 };
	infoTemp.fPTZPan = Info.PitchAngle;
	infoTemp.fPTZTilt = Info.Orientation;
	infoTemp.fPTZZoom = Info.zoom;
	if (HIKVISION_DEVICE_SDK::DevSdk_SetPtz)
	{
		Poco::Logger::get("BallCenter").information("hik start SetCameraPtz 1");
		if (HIKVISION_DEVICE_SDK::DevSdk_SetPtz(m_hLogin, nCh, infoTemp))
		{
			Poco::Logger::get("BallCenter").information("hik start SetCameraPtz 2");
			return 0;
		}
	}
	return -1;
}

int CHikDevice::PtzControlEx(int nCh, _3rd_PTZControlType dwPTZCommand, long lParam1, long lParam2, long lParam3, bool bStop)
{
	if (HIKVISION_DEVICE_SDK::DevSdk_PtzControlEx)
	{
		if (HIKVISION_DEVICE_SDK::DevSdk_PtzControlEx(m_hLogin, nCh+1, dwPTZCommand, lParam1, lParam2, 0, bStop))
		{
			return 0;
		}
	}
	return -1;
}