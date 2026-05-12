#pragma once 
#include "DeviceInterface.h"
#include <Poco/Net/Context.h>

#include <thread>
#include <mutex>
#include <condition_variable>
#include <atomic>

#define _LOGIN_URL_			"/loginInfo/login"
#define _LOGOUT_URL_		"/users/logout"
#define _KEEP_ALIVE_URL		"/common/keepAlive"
#define _PTZ_CONTROL_URL	"/device/ptzcontrol"

// 心跳间隔：25分钟（30分钟超时，提前发送）
#define KEEPALIVE_INTERVAL_SECONDS  (25 * 60)

// 云台控制码（华为IVS3800平台）
enum class IVS3800_PTZ_Command : int
{
    PTZ_STOP = 1,                    // 云台停止转动
    PTZ_UP = 2,                      // 云台向上转动
    PTZ_DOWN = 3,                    // 云台向下转动
    PTZ_LEFT = 4,                    // 云台向左转动
    PTZ_UP_LEFT = 5,                 // 云台左上转动
    PTZ_DOWN_LEFT = 6,               // 云台左下转动
    PTZ_RIGHT = 7,                   // 云台向右转动
    PTZ_UP_RIGHT = 8,                // 云台右上转动
    PTZ_DOWN_RIGHT = 9,              // 云台右下转动
    PTZ_AUTO = 10,                   // 云台自动控制
    PTZ_PREFAB_BIT_RUN = 11,         // 云台转动到指定预置位
    PTZ_CRUISE_RUN = 12,             // 启动巡航动向
    PTZ_CRUISE_STOP = 13,            // 停止巡航动向
    PTZ_MODE_CRUISE_RUN = 14,        // 启动模式动向
    PTZ_MODE_CRUISE_STOP = 15,       // 停止模式动向
    PTZ_MENU_OPEN = 16,              // 打开镜头菜单
    PTZ_MENU_EXIT = 17,              // 关闭镜头菜单
    PTZ_MENU_ENTER = 18,             // 进入镜头菜单
    PTZ_FLIP = 19,                   // 云台翻转180度
    PTZ_START = 20,                  // 云台转至起始位
    PTZ_LENS_APERTURE_OPEN = 21,     // 光圈放大
    PTZ_LENS_APERTURE_CLOSE = 22,    // 光圈缩小
    PTZ_LENS_ZOOM_IN = 23,           // 范围放大
    PTZ_LENS_ZOOM_OUT = 24,          // 范围缩小
    PTZ_LENS_FOCAL_NEAR = 25,        // 聚焦近
    PTZ_LENS_FOCAL_FAR = 26,         // 聚焦远
    PTZ_AUX_OPEN = 27,               // 打开辅助设备
    PTZ_AUX_STOP = 28,               // 关闭辅助设备
    MODE_SET_START = 29,             // 模式设置开始
    MODE_SET_STOP = 30,              // 模式设置停止
    PTZ_FAST_LOCATE = 31,            // 快速定位对焦
    PTZ_HORIZONTAL_SCAN = 32,        // 开始水平扫描
    PTZ_VERTICAL_SCAN = 33,          // 开始垂直扫描
    PTZ_LOCK = 34,                   // 云台加锁
    PTZ_UNLOCK = 35,                 // 云台解锁
    PTZ_ABSOLUTE_MOVE = 36,          // 转动到指定位置
    PTZ_DIRECTION_MOVE = 37,         // 定向转动
    PTZ_INIT_POS_CTRL = 38           // 零方位角设置
};

// 云台控制模式
enum class IVS3800_PTZ_Mode : int
{
	UNDEFINE_MODE = 0,   // 未定义模式，json中传空
    CLICK_MODE = 1,      // 点动模式
    CONTINUOUS_MODE = 2  // 连续模式
};

// 辅助设备类型
enum class IVS3800_AUX_Device : int
{
    WIPER = 1,   // 雨刷
    LIGHT = 2    // 灯光
};

// 零方位角操作类型
enum class IVS3800_POS_CtrlType : int
{
    SET = 0,    // 设置
    CALL = 1,   // 调用
    CLEAR = 2   // 清除
};

class IVS3800_PLAT :
	public CDeviceInterface
{
public:
	IVS3800_PLAT();
	~IVS3800_PLAT();

	virtual long long Login(char* ip, int port, char* sUser, char* sPassword);
	virtual int		  Logout(long long lHandle);
	virtual int		  SetPSRecvCallback(long long lHandle, fGPSRcvCallback fuc, void* pContext);
	virtual int		  GetCameraParamInfo(int nCh, CameraOriginParam OriginInfo, PCameraParam pInfo) ;
	virtual int		  SetCameraPtz(int nCh, CameraParam Info);
	virtual int		  SetCameraPtz(std::string strCh, CameraParam Info);
	virtual int       DevSdk_PtzRelease(stuPanEx Info);

	virtual int		  PtzControlEx(int nCh, _3rd_PTZControlType dwPTZCommand, long lParam1, long lParam2, long lParam3, bool bStop);
	virtual int		  PtzControlEx(std::string strCh, _3rd_PTZControlType dwPTZCommand, long lParam1, long lParam2, long lParam3, bool bStop);

private:
	//发送登录平台请求
	int SendLogin();

	//发送登出平台
	int SendLogout();


	void Keepalive_thread();

	//接口发送心跳
	int SendKeepalive();

	//发送云台控制
	int SendPtzcontrol(std::string strReqBody);

	//断线重连
	bool DoReconnect();
private:
	std::string m_strCookie; 
	Poco::Net::Context::Ptr m_httpContext = nullptr;

	std::thread			m_hKeepAliveThread;
	std::atomic<bool>	m_bWork{false};
	
	// 条件变量用于优雅退出
	std::mutex			m_mtxKeepAlive;
	std::condition_variable m_cvKeepAlive;
	
	// 服务器信息
	std::string			m_strServerIp;
	int					m_nServerPort = 0;

	// 登录凭证（用于重连）
	std::string			m_strUser;
	std::string			m_strPassword;

	// 重连相关
	std::atomic<bool>	m_bConnected{false};		// 连接状态
	std::atomic<int>	m_nReconnectCount{0};		// 重连次数
	std::mutex			m_mtxReconnect;				// 重连锁

	// 重连配置
	static constexpr int MAX_RECONNECT_COUNT = 5;			// 最大重连次数
	static constexpr int RECONNECT_BASE_INTERVAL = 5;		// 基础重连间隔(秒)
	static constexpr int RECONNECT_MAX_INTERVAL = 300;		// 最大重连间隔(秒)
};