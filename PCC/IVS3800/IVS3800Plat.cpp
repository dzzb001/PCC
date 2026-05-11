#include "IVS3800Plat.h"
#include "Poco/Logger.h"

//#include <Poco/Net/HTTPSClientSession.h>
//#include <Poco/Net/HTTPRequest.h>
//#include <Poco/Net/HTTPResponse.h>
//#include <Poco/Net/Context.h>
//#include <Poco/Net/SSLManager.h>
//#include <Poco/Net/PrivateKeyPassphraseHandler.h>
//#include <Poco/Net/RejectCertificateHandler.h>
//#include <Poco/Net/AcceptCertificateHandler.h>
//#include <Poco/Net/ConsoleCertificateHandler.h>
//#include <Poco/StreamCopier.h>
//#include <iostream>

IVS3800_PLAT::IVS3800_PLAT()
{
}

IVS3800_PLAT::~IVS3800_PLAT()
{
	if (m_hLogin >= 0)
		Logout(m_hLogin);
}

long long IVS3800_PLAT::Login(char* ip, int port, char* sUser, char* sPassword)
{
	return -1;
}

int		  IVS3800_PLAT::Logout(long long lHandle)
{
	return -1;
}

int		  IVS3800_PLAT::SetPSRecvCallback(long long lHandle, fGPSRcvCallback fuc, void* pContext)
{
	Poco::Logger::get("PCC").warning("ivs3800 not support [%s].", std::string(__FUNCTION__));
	return -1;
}

int		  IVS3800_PLAT::GetCameraParamInfo(int nCh, CameraOriginParam OriginInfo, PCameraParam pInfo)
{
	Poco::Logger::get("PCC").warning("ivs3800 not support [%s].", std::string(__FUNCTION__));
	return -1;
}

int		  IVS3800_PLAT::SetCameraPtz(int nCh, CameraParam Info)
{
	Poco::Logger::get("PCC").warning("ivs3800 not support [%s].", std::string(__FUNCTION__));
	return -1;
}

int		  IVS3800_PLAT::SetCameraPtz(std::string strCh, CameraParam Info)
{
	return 0;
}

int       IVS3800_PLAT::DevSdk_PtzRelease(stuPanEx Info)
{
	Poco::Logger::get("PCC").warning("ivs3800 not support [%s].", std::string(__FUNCTION__));
	return -1;
}

int	  IVS3800_PLAT::PtzControlEx(int nCh, _3rd_PTZControlType dwPTZCommand, long lParam1, long lParam2, long lParam3, bool bStop)
{
	return -1;
}