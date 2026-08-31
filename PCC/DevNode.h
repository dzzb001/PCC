#pragma once

#include <string>
#include <map>

#define CH_SIZE	128

#pragma pack(1)
struct PTZCommand
{
	unsigned char byFlag;		//标识，0x95
	unsigned int dwNo;			//命令序号
	unsigned int dwType;		//命令类型
	unsigned char dwCh[CH_SIZE];		//通道号
	float fP;			//水平角
	float fT;			//垂直角
	float fZ;			//放大倍数
};

struct PanCommand
{
	unsigned char byFlag;		//标识，0x95
	unsigned int dwNo;			//命令序号
	unsigned int dwType;		//命令类型
	unsigned char dwCh[CH_SIZE];//通道号
	unsigned char commandType;	//控制类型
	unsigned char bStart;		//0 停止， 1开始
	float fSpeed;		//速度
};
#pragma pack()

typedef struct _ChNode {
	std::string ChId;	//gb id（扩展支持ivs3800设备）
	int			ChNo;	//设备通道号
}ChNode;

//设备节点
typedef struct _DevNode {
	std::string Url;//ip：port：user：paasword 组合的字符串,ivs3800稍有区别
	std::string platType; // "Hikvison_dev"/ "Dahua_dev"/"IVS3800"
	std::string ip;
	unsigned int port;
	std::string user;
	std::string password;
	std::map<std::string, ChNode> m_mapChNode;

	//ivs3800 http接口信息
	std::string httpIp;
	unsigned int httpPort;
	std::string strCn;//ivs https 证书
}DevNode;