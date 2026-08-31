#pragma once
#include <Poco/Net/SocketAddress.h>
#include <map>
#include <condition_variable>
#include <list>

#include "Poco/Thread.h"

#include "DeviceInterface.h"
#include "DevNode.h"

class CDeviceManager : public Poco::Runnable
{
public:
	CDeviceManager();
	~CDeviceManager();

	void LoginAllDev();
	void run();

	void pushMessage(std::string message);
	bool getPtz(std::string strCh, std::string& strRet, std::string& strDesc);

	static void MessageCallback(const std::string& msg, const Poco::Net::SocketAddress& client, void* pUser);
	static CDeviceManager& GetInstance() { return s_DeviceManager; }
	//静态实例
	static CDeviceManager		s_DeviceManager;
private:
	void ExecCommand(std::string message);
	//设备相关接口
	bool IsLoadSdk(const char* cPlatType);
	bool LoadSdk(const char* cPlatType);
	int  InitDecodeByName(const char* cPlatType);

	bool LoadDecodeLibray(const char* cTag, fDisConn cbDisConnect, __int64 dwUser);

	std::shared_ptr<CDeviceInterface>  CreateDevice(DevNode dev);

private:

	bool	m_bLoginAllDev = false; //是否提前登录所有设备。

	Poco::Thread				m_thread;
	std::atomic<bool>			m_bRunning;

	std::list<std::string>		m_listCommand;
	std::mutex					m_mutexCommand;
	std::condition_variable		m_cv;


	/*<设备key,设备类>*/
	std::map<std::string, std::shared_ptr<CDeviceInterface>> m_mapDevs;

	std::vector<std::string>								 m_vecPlats;	//已加载的设备sdk
	std::mutex												 m_mutexPlats;
};