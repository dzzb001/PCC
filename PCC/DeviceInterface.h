#pragma once
#include <map>
#include <thread>
#include <mutex>
#include <string>

#include "ThrdSdk/3rd_decodelib.h"

//获取到的相机参数
typedef struct stuCameraParam {
	float PitchAngle;		//(p)相机朝向     朝北 为 0°，向西递增，范围 0°~360°
	float Orientation;		//(t)相机俯仰角   垂直向上 为0°（大华需要 + 90°）， 向前向下角度递增，水平向上为正值， 0°~360°
	int   zoom;				//(z)变倍倍数
	float HorizontalAngle;	//水平视场角
	float VerticalAngle;	//垂直视场角
	int   focal;			//焦距
}CameraParam, * PCameraParam;

//相机初始参数
typedef struct stuCameraOriginParam {
	float originOrientation;	//相机安装朝向     相对于正北的偏移角度 范围（0°~360°）
	float originPitchAngle;		//相机安装俯仰角   相对于水平的偏移角度 范围（0°~360°）  
	int	  nInitZ;				//初始Z值
	float HorizontalAngle;		//初始z值时水平视场角
	float VerticalAngle;		//初始z值时垂直视场角
}CameraOriginParam, * PCameraOriginParam;

//云台图像区域位置信息。
/*
* 我们规定原点为预览显示框左上角的顶点,x,y为图像的像素位置
*/
typedef struct _stucPointFrame {
	int    xTop;
	int    yTop;
	int    xBottom;
	int    yBottom;
}stucPointFrame;


class CDeviceInterface
{
	 enum class eDviceType
	{
		Syz = 0,
		Hikvison,
		Dahua,
		uniview,
		Dahua_dev,
		Hikvison_dev,
		uniview_dev,
		unknow
	};
public:
	CDeviceInterface() :
		nType(eDviceType::Hikvison_dev),
		m_hLogin(-1),
		m_nRefCount(0)
	{
	};
	~CDeviceInterface() {};
	virtual long long Login(char* ip, int port, char* sUser, char* sPassword) = 0;
	virtual int		  Logout(long long lHandle) = 0;
	virtual int		  SetPSRecvCallback(long long lHandle, fGPSRcvCallback fuc, void* pContext) { return -1; }

	///****************************************************************************                 
	/// @brief   :  登录成功后才能使用                                                               
	///****************************************************************************
	virtual int		  GetCameraParamInfo(int nCh, CameraOriginParam OriginInfo, PCameraParam pInfo) = 0;
	virtual int		  SetCameraPtz(int nCh, CameraParam Info) = 0;
	virtual int		  SetCameraPtz(std::string strCh, CameraParam Info) = 0;
	virtual int       DevSdk_PtzRelease(stuPanEx Info) = 0;

	virtual int	  PtzControlEx(int nCh, _3rd_PTZControlType dwPTZCommand, long lParam1, long lParam2, long lParam3, bool bStop) = 0;
	/*****************************************************************************/

	void    Ref() { 
		std::lock_guard<std::mutex> lock(m_mutexRef);
		m_nRefCount++; 
	}
	void	UnRef() { 
		std::lock_guard<std::mutex> lock(m_mutexRef);
		m_nRefCount--;
	}
	int     GetRef() { return m_nRefCount; }

public:
	//std::map<int, std::shared_ptr<CDecodeInterface>> m_mapChannels;
	eDviceType nType;

	//std::thread       m_pThread;
	//bool			  m_bWork;

	long long	      m_hLogin; //登录返回句柄
	std::mutex		  m_mutexRef;
	int				  m_nRefCount;			 //引用计数

	//bool			  m_bActiveLogin;		 //是否调用控制登录
	std::mutex		  m_mutexLogin;
};

