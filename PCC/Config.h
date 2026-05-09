#pragma once
#include <string>
#include <map>
#include <DevNode.h>

namespace Config
{
	typedef struct _my_Rect {
		int    left;
		int    top;
		int    right;
		int    bottom;
	} mRECT, * mPRECT;

	class CConfig
	{
		public:
			CConfig();
			~CConfig();

			//加载配置
			bool Load();
			static CConfig& GetInstance() { return s_Config; }

			void SetKeepDays(int days) { m_nKeepDays = days; }
			void SetLevel(int level);
			unsigned int GetKeepDays() { return m_nKeepDays; }
			unsigned int GetLevel();

			unsigned int GetPort() { return m_nPort; };
			unsigned int GetWebPort() { return m_nWebPort; }

		public:
			//日志输出等级
			unsigned int m_nLevel;

			//日志保存期限
			unsigned int m_nKeepDays;
			//静态实例
			static CConfig s_Config;

			//server port
			unsigned int m_nPort = 5577;

			//webserver port
			unsigned int m_nWebPort = 7755;

			/*<设备url，devNode>*/
			std::map<std::string, DevNode> m_mapDevs;

			/*<国标id，设备url>（设备url 由（ip、port、user、password组成的唯一字符串）*/
			std::map<std::string, std::string> m_mapGBID;
	};
}
