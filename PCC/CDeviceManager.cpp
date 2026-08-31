#include "CDeviceManager.h"
#include <Poco/Path.h>
#include <iostream>
#include <Poco/Logger.h>

#include "HikDevice/Hikvison_dev_Interface.h"
#include "HikDevice/CHikDevice.h"
#include "DahuaDev/Dahua_dev_Interface.h"
#include "DahuaDev/DaHuaDevice.h"
#include "IVS3800/IVS3800Plat.h"
#include "GB_Plat/GBPlat.h"

#include "Config.h"
#include "cJSON.h"

CDeviceManager CDeviceManager::s_DeviceManager;

void CALLBACK HaveReconnFunc(long long lLoginID, char* pchDVRIP, /*LONG*/long nDVRPort, __int64 dwUser)
{
	if (0 == dwUser)
	{
		return;
	}
}

void CALLBACK DisConn(__int64 lLoginID, char* sFactory, char* pchDVRIP, long nDVRPort, __int64 dwUser)
{
	Poco::Logger::get("pcc").error("disconnect %s, %s, %d", std::string(sFactory), std::string(pchDVRIP), (int)nDVRPort);
}


CDeviceManager::CDeviceManager() : m_bRunning(true)
{
	m_thread.start(*this);
}

CDeviceManager::~CDeviceManager()
{
	m_bRunning = false;
	m_cv.notify_all();
	m_thread.join();
}

void CDeviceManager::LoginAllDev()
{

}

void CDeviceManager::MessageCallback(const std::string& msg, const Poco::Net::SocketAddress& client, void* pUser)
{
	CDeviceManager* pThis = (CDeviceManager *)pUser;
	if (pThis)
	{
		pThis->pushMessage(msg);
	}
}
void CDeviceManager::run()
{
	while (m_bRunning)
	{
		std::string message;
		bool bGotMessage = false;
		{
			//获取udp message
			std::lock_guard lock(m_mutexCommand);
			if (m_listCommand.size() > 0)
			{
				message = std::move(m_listCommand.front());
				m_listCommand.pop_front();
				bGotMessage = true;
			}
		}
		//执行球机控制
		if(bGotMessage)
			ExecCommand(message);

		std::unique_lock<std::mutex> lock(m_mutexCommand);
		m_cv.wait_for(lock, std::chrono::milliseconds(100));
	}
}

void CDeviceManager::pushMessage(std::string message)
{
	std::lock_guard lock(m_mutexCommand);
	m_listCommand.push_back(message);
	m_cv.notify_one();
}

void CDeviceManager::ExecCommand(std::string message)
{
	if (message.size() < sizeof(PanCommand))
	{
		Poco::Logger::get("PCC").warning("invalid data");
		return;
	}

	unsigned char* pDest = (unsigned char *)message.c_str();
	if (pDest[0] != 0x95)
	{
		Poco::Logger::get("PCC").warning("invalid flags");
		return;
	}
	
	PanCommand* pCommand = (PanCommand*)pDest;
	std::string strCh;
	switch (pCommand->dwType)
	{
	case 1:
		{
			//处理pan命令
			std::string strTemp(reinterpret_cast<const char*>(pCommand->dwCh), /*20*/CH_SIZE);
			size_t pos = strTemp.find_first_of('\0');
			if (pos != std::string::npos) {
				strTemp.resize(pos);
			}
			strCh = std::move(strTemp);
		}
		break;
	case 2:
		{
			//处理PTZ命令
			PTZCommand* ptzCommand = (PTZCommand*)pDest;
			std::string strTemp(reinterpret_cast<const char*>(ptzCommand->dwCh), /*20*/CH_SIZE);
			
			//去除'\0',如果有
			size_t pos = strTemp.find_first_of('\0');
			if (pos != std::string::npos) {
				strTemp.resize(pos);
			}
			strCh = std::move(strTemp);
		}
		break;
	default:
		break;
	}

	Poco::Logger::get("PCC").debug("channel [%s]", strCh);
	std::cout << "channel:" << strCh << std::endl;
	std::cout << "dwType:" << pCommand->dwType << std::endl;
	//  step1 解析ptz结构体
	//	step2 根据解析id查找对应的设备是否创建，未创建创建
	// 初始化对应sdk
	// 创建device封装类对象
	// 调用函数

	std::map<std::string, std::string>& map_gb = Config::CConfig::GetInstance().m_mapGBID;
	std::map<std::string, std::string>::iterator itor = map_gb.find(strCh);
	if (itor != map_gb.end())
	{
		std::string key = itor->second;
		int nCh = -1;
		//查询设备信息
		auto itorDev = Config::CConfig::GetInstance().m_mapDevs.find(key);
		if (itorDev != Config::CConfig::GetInstance().m_mapDevs.end()) {
			auto itorCh = itorDev->second.m_mapChNode.find(strCh);
			if (itorCh != itorDev->second.m_mapChNode.end()) {
				bool bIvsPlat = false; //ivs 和国标平台ch使用的都是字符串
				if (!strcmp("IVS3800", itorDev->second.platType.c_str()))
				{
					bIvsPlat = true;
				}
				if (!strcmp("VideoGbPlat", itorDev->second.platType.c_str()))
				{
					bIvsPlat = true;
				}
				std::cout << itorDev->second.platType.c_str() << std::endl;

				nCh = itorCh->second.ChNo;
				//查看是否创建此设备
				auto itor = m_mapDevs.find(key);
				if (itor == m_mapDevs.end())
				{
					//创建设备类
					if (!InitDecodeByName(itorDev->second.platType.c_str()))
					{
						std::shared_ptr<CDeviceInterface>  pDevice = CreateDevice(itorDev->second);
						if (!pDevice)
							return;

						if (bIvsPlat)
						{
							if (pCommand->dwType == 1)
							{
								PanCommand* panCommand = (PanCommand*)pDest;
								pDevice->PtzControlEx(strCh, (_3rd_PTZControlType)panCommand->commandType, panCommand->fSpeed, panCommand->fSpeed, 0, panCommand->bStart);
								Poco::Logger::get("PCC").information("%s commandType: %d, speed: %d, start: %d"
									, itorDev->second.platType
									, (int)panCommand->commandType
									, (int)panCommand->fSpeed
									, (int)panCommand->bStart);
							}
							else if (pCommand->dwType == 2) {
								PTZCommand* ptzCommand = (PTZCommand*)pDest;
								CameraParam info = { 0 };
								info.PitchAngle = ptzCommand->fP;
								info.Orientation = ptzCommand->fT;
								info.zoom = ptzCommand->fZ;
								pDevice->SetCameraPtz(strCh, info);
								Poco::Logger::get("PCC").information("%s setptz p: %d, t: %d, z: %d", itorDev->second.platType, (int)info.PitchAngle, (int)info.Orientation, info.zoom);
							}
						}
						else {
							if (pCommand->dwType == 1)
							{
								PanCommand* panCommand = (PanCommand*)pDest;
								pDevice->PtzControlEx(nCh, (_3rd_PTZControlType)panCommand->commandType, panCommand->fSpeed, panCommand->fSpeed, 0, panCommand->bStart);
								Poco::Logger::get("PCC").information("%s commandType: %d, speed: %d, start: %d"
									, itorDev->second.platType
									, (int)panCommand->commandType
									, (int)panCommand->fSpeed
									, (int)panCommand->bStart);
							}
							else if (pCommand->dwType == 2) {
								PTZCommand* ptzCommand = (PTZCommand*)pDest;
								CameraParam info = { 0 };
								info.PitchAngle = ptzCommand->fP;
								info.Orientation = ptzCommand->fT;
								info.zoom = ptzCommand->fZ;
								pDevice->SetCameraPtz(nCh, info);
								Poco::Logger::get("PCC").information("%s setptz p: %d, t: %d, z: %d", itorDev->second.platType, (int)info.PitchAngle, (int)info.Orientation, info.zoom);
							}
						}
					}
				}
				else {
					if (!bIvsPlat) {
						if (pCommand->dwType == 1)
						{
							PanCommand* panCommand = (PanCommand*)pDest;
							itor->second->PtzControlEx(nCh, (_3rd_PTZControlType)panCommand->commandType, panCommand->fSpeed, panCommand->fSpeed, panCommand->fSpeed, panCommand->bStart);
							Poco::Logger::get("PCC").information("%s commandType: %d, speed: %d, start: %d"
								, itorDev->second.platType
								, (int)panCommand->commandType
								, (int)panCommand->fSpeed
								, (int)panCommand->bStart);
						}
						else if (pCommand->dwType == 2) {
							PTZCommand* ptzCommand = (PTZCommand*)pDest;
							CameraParam info = { 0 };
							info.PitchAngle = ptzCommand->fP;
							info.Orientation = ptzCommand->fT;
							info.zoom = ptzCommand->fZ;
							itor->second->SetCameraPtz(nCh, info);
							Poco::Logger::get("PCC").information("%s setptz p: %d, t: %d, z: %d", itorDev->second.platType, (int)info.PitchAngle, (int)info.Orientation, info.zoom);
						}
					}
					else {
						if (pCommand->dwType == 1)
						{
							PanCommand* panCommand = (PanCommand*)pDest;
							itor->second->PtzControlEx(strCh, (_3rd_PTZControlType)panCommand->commandType, panCommand->fSpeed, panCommand->fSpeed, panCommand->fSpeed, panCommand->bStart);
							Poco::Logger::get("PCC").information("%s commandType: %d, speed: %d, start: %d"
								, itorDev->second.platType
								, (int)panCommand->commandType
								, (int)panCommand->fSpeed
								, (int)panCommand->bStart);
						}
						else if (pCommand->dwType == 2) {
							PTZCommand* ptzCommand = (PTZCommand*)pDest;
							CameraParam info = { 0 };
							info.PitchAngle = ptzCommand->fP;
							info.Orientation = ptzCommand->fT;
							info.zoom = ptzCommand->fZ;
							itor->second->SetCameraPtz(strCh, info);
							Poco::Logger::get("PCC").information("%s setptz p: %d, t: %d, z: %d", itorDev->second.platType, (int)info.PitchAngle, (int)info.Orientation, info.zoom);
						}
					}
				}
			}
			else {
				Poco::Logger::get("PCC").warning("ChNode not find this channel [%s]", strCh);
			}
		}
		else {
			Poco::Logger::get("PCC").warning("ChDev not find this dev [%s]", key);
		}
	}
	else {
		Poco::Logger::get("PCC").warning("devmap not find this channel [%s]", strCh);
	}
}


bool CDeviceManager::IsLoadSdk(const char* cPlatType)
{
	std::lock_guard<std::mutex> lock(m_mutexPlats);
	std::vector<std::string>::iterator itor = m_vecPlats.begin();
	for (size_t i = 0; i < m_vecPlats.size(); i++)
	{
		if (!m_vecPlats[i].compare(cPlatType))
			return true;
	}

	return false;
}

bool CDeviceManager::LoadSdk(const char* cPlatType)
{
	if (IsLoadSdk(cPlatType))
		return true;

	std::lock_guard<std::mutex> lock(m_mutexPlats);
	bool ret = LoadDecodeLibray(cPlatType, DisConn, (long long)this);
	if (ret)
		m_vecPlats.push_back(cPlatType);

	return ret;
}

int CDeviceManager::InitDecodeByName(const char* cPlatType)
{
	//step1 首先判断依赖库是否加载
	bool ret = false;
	if (!IsLoadSdk(cPlatType))
	{
		ret = LoadSdk(cPlatType);
		if (!ret)
			return -1;
		else
			return 0;
	}
	else
		return 0;
}


bool CDeviceManager::LoadDecodeLibray(const char* cTag, fDisConn cbDisConnect, __int64 dwUser)
{
	if (!strcmp("Syz", cTag)) {
		Poco::Logger::get("PCC").information(std::string("Syz init ok"));
		return true;
	}

	if (!strcmp("GB", cTag)) {
		Poco::Logger::get("PCC").information(std::string("GB init ok"));
		return true;
	}

	if (!strcmp("SmarHTC", cTag)) {
		Poco::Logger::get("PCC").information(std::string("SmarHTC init ok"));
		return true;
	}

	if (!strcmp("Hikvison", cTag))
	{
		/*if (HIK_VIDEO_DECODE::LoadDecodeSDK())
		{
			int ret = HIK_VIDEO_DECODE::Video_Init();
			Log(Tool::Debug, "hik init ret %d", ret);
			return true;
		}
		else {
			return false;
		}*/
		return false;
	}
	else if (!strcmp("DaHua", cTag))
	{
		/*if (DAHUA_ICC_VIDEO_DECODE::LoadDecodeSDK())
		{
			char szLogName[512] = { 0 };
			snprintf(szLogName, sizeof(szLogName), "log\\");
			DAHUA_ICC_VIDEO_DECODE::DPSDK_SetLogInfo(szLogName, LOG_LEVEL_ERR);

			if (DAHUA_ICC_VIDEO_DECODE::DPSDK_Init() == DPSDK_SUCCESS)
			{
				Log(Tool::Debug, "dahua icc init success");
			}
			else
			{
				Log(Tool::Debug, "dahua icc init failed");
				return false;
			}
			return true;
		}
		else {
			Log(Tool::Debug, "dahua icc load failed");
			return false;
		}*/
		return false;
	}
	else if (!strcmp("Uniview", cTag))
	{
		/*if (UNIVIEW_IMOS_SDK::LoadDecodeSDK())
		{
			int ret = UNIVIEW_IMOS_SDK::DevSdk_Init(cbDisConnect, dwUser);
			Log(Tool::Debug, "uniview imos sdk init ret %d", ret);
			UNIVIEW_IMOS_SDK::DevSdk_SetAutoReconnect(HaveReconnFunc, dwUser);
			return true;
		}
		else {
			Log(Tool::Debug, "uniview imos sdk init failed");
			return false;
		}*/
		return false;
	}
	else if (!strcmp("DaHua_dev", cTag))
	{
		if (DAHUA_DEVICE_SDK::LoadDecodeSDK())
		{
			Poco::Logger::get("PCC").information(std::string("call dahua dev sdk init ret"));
			int ret = DAHUA_DEVICE_SDK::DevSdk_Init(cbDisConnect, dwUser);
			Poco::Logger::get("PCC").information(std::string("dahua dev sdk init ret %d", ret));
			DAHUA_DEVICE_SDK::DevSdk_SetAutoReconnect(HaveReconnFunc, dwUser);
			return true;
		}
		else {
			Poco::Logger::get("PCC").error(std::string("dahua dev sdk init failed"));
			return false;
		}
	}
	else if (!strcmp("Hikvison_dev", cTag))
	{
		if (HIKVISION_DEVICE_SDK::LoadDecodeSDK())
		{
			int ret = HIKVISION_DEVICE_SDK::DevSdk_Init(cbDisConnect, dwUser);
			Poco::Logger::get("PCC").information(std::string("hik dev sdk init ret %d", ret));
			return true;
		}
		else {
			Poco::Logger::get("PCC").error(std::string("hik dev sdk init failed"));
			return false;
		}
	}
	else if (!strcmp("Uniview_dev", cTag))
	{
		/*if (UNIVIEW_DEVICE_SDK::LoadDecodeSDK())
		{
			int ret = UNIVIEW_DEVICE_SDK::DevSdk_Init(cbDisConnect, dwUser);
			Log(Tool::Debug, "uniview dev sdk init ret %d", ret);
			return true;
		}
		else {
			Log(Tool::Debug, "uniview dev sdk init failed");
			return false;
		}*/
	}
	else if (!strcmp("IVS3800", cTag))
	{
		Poco::Logger::get("PCC").information(std::string("ivs3800 init ok"));
		return true;
	}
	else if (!strcmp("VideoGbPlat", cTag))
	{
		Poco::Logger::get("PCC").information(std::string("VideoGbPlat init ok"));
		return true;
	}
	else
		return false;

	return false;
}

std::shared_ptr<CDeviceInterface>  CDeviceManager::CreateDevice(DevNode dev)
{
	long long lRet = -1;
	std::shared_ptr<CDeviceInterface> pDevice = nullptr;
	if (!strcmp("Hikvison_dev", dev.platType.c_str()))
	{
		pDevice = std::make_shared<CHikDevice>();
	}
	else if (!strcmp("DaHua_dev", dev.platType.c_str()))
	{
		pDevice = std::make_shared<CDaHuaDevice>();
	}
	else if (!strcmp("IVS3800", dev.platType.c_str()))
	{
		pDevice = std::make_shared<IVS3800_PLAT>();
	}
	else if (!strcmp("VideoGbPlat", dev.platType.c_str()))
	{
		pDevice = std::make_shared<GB_PLAT>();
	}

	if (pDevice)
	{
		lRet = pDevice->Login((char*)dev.ip.c_str(), dev.port, (char*)dev.user.c_str(), (char*)dev.password.c_str());
		if (0 > lRet)
		{
			Poco::Logger::get("pcc").error("login %s, %s failed", dev.platType, dev.ip);
			return nullptr;
		}
		Poco::Logger::get("pcc").information("login %s, %s sucess", dev.platType, dev.ip);
	}
	else
		return nullptr;

	m_mapDevs[dev.Url] = pDevice;
	return pDevice;
}

bool CDeviceManager::getPtz(std::string strCh, std::string& strRet,std::string& strDesc)
{
	std::map<std::string, std::string>& map_gb = Config::CConfig::GetInstance().m_mapGBID;
	std::map<std::string, std::string>::iterator itor = map_gb.find(strCh);
	if (itor != map_gb.end())
	{
		std::string key = itor->second;
		int nCh = -1;
		//查询设备信息
		auto itorDev = Config::CConfig::GetInstance().m_mapDevs.find(key);
		if (itorDev != Config::CConfig::GetInstance().m_mapDevs.end()) {
			auto itorCh = itorDev->second.m_mapChNode.find(strCh);
			if (itorCh != itorDev->second.m_mapChNode.end()) {
				bool bIvsPlat = false; //ivs 和国标平台ch使用的都是字符串
				if (!strcmp("IVS3800", itorDev->second.platType.c_str()))
				{
					bIvsPlat = true;
				}
				if (!strcmp("VideoGbPlat", itorDev->second.platType.c_str()))
				{
					bIvsPlat = true;
				}
				std::cout << itorDev->second.platType.c_str() << std::endl;

				nCh = itorCh->second.ChNo;
				//查看是否创建此设备
				auto itor = m_mapDevs.find(key);
				if (itor == m_mapDevs.end())
				{
					//创建设备类
					if (!InitDecodeByName(itorDev->second.platType.c_str()))
					{
						std::shared_ptr<CDeviceInterface>  pDevice = CreateDevice(itorDev->second);
						if (!pDevice)
							return false;

						if (bIvsPlat)
						{
							//平台查询ptz
						}
						else {
							CameraOriginParam OriginInfo = { 0 };
							CameraParam Info = { 0 };
							pDevice->GetCameraParamInfo(nCh, OriginInfo, &Info);

							cJSON* pJson = cJSON_CreateObject();
							cJSON_AddStringToObject(pJson, "description", "sucess");
							cJSON_AddStringToObject(pJson, "devId", strCh.c_str());
							cJSON_AddNumberToObject(pJson, "P", Info.PitchAngle);
							cJSON_AddNumberToObject(pJson, "T", Info.Orientation);
							cJSON_AddNumberToObject(pJson, "Z", Info.zoom);
							char* pOut = cJSON_Print(pJson);

							if (pOut) {
								strRet = pOut;
								free(pOut);
							}

							cJSON_Delete(pJson);
						}
					}
				}
				else {
					if (bIvsPlat) {
						
					}
					else {
						CameraOriginParam OriginInfo = { 0 };
						CameraParam Info = { 0 };
						itor->second->GetCameraParamInfo(nCh, OriginInfo, &Info);

						cJSON* pJson = cJSON_CreateObject();
						cJSON_AddStringToObject(pJson, "description", "sucess");
						cJSON_AddStringToObject(pJson, "devId", strCh.c_str());
						cJSON_AddNumberToObject(pJson, "P", Info.PitchAngle);
						cJSON_AddNumberToObject(pJson, "T", Info.Orientation);
						cJSON_AddNumberToObject(pJson, "Z", Info.zoom);
						char* pOut = cJSON_Print(pJson);

						if (pOut) {
							strRet = pOut;
							free(pOut);
						}

						cJSON_Delete(pJson);
					}
				}
			}
			else {
				Poco::Logger::get("PCC").warning("ChNode not find this channel [%s]", strCh);
				strDesc = "ChNode not find this channel";
				return false;
			}
		}
		else {
			Poco::Logger::get("PCC").warning("ChDev not find this dev [%s]", key);
			strDesc = "ChDev not find this dev";
			return false;
		}
	}
	else {
		Poco::Logger::get("PCC").warning("devmap not find this channel [%s]", strCh);
		strDesc = "devmap not find this channel";
		return false;
	}
	return true;
}

