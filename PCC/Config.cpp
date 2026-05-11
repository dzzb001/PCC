#include "Config.h"
#include "MarkupSTL.h"

#include <Poco/Path.h>
#include <iostream>
#include <Poco/Logger.h>
#include <Poco/StringTokenizer.h>

using Poco::StringTokenizer;

namespace Config
{
	CConfig CConfig::s_Config;

	CConfig::CConfig()
	{
	}

	CConfig::~CConfig()
	{
	}

	bool CConfig::Load()
	{
		// 获取当前程序所在的路径
		Poco::Path currentPath = Poco::Path::current();

		// 获取路径的字符串表示
		std::string currentPathStr = currentPath.toString();

		currentPathStr += "config/config.xml";

		Poco::Logger::get("PCC").information("*******************************************************************************");
		Poco::Logger::get("PCC").information("config path:<%s>", currentPathStr);

		CMarkupSTL xml;
		if (!xml.Load(currentPathStr.c_str()) || !xml.FindElem("Root"))
		{
			return false;
		}
		xml.IntoElem();

		while (xml.FindElem("Device"))
		{
			DevNode dev_node;
			dev_node.Url = xml.GetAttrib("url");
			dev_node.platType = xml.GetAttrib("platType");
			if (m_mapDevs.end() != m_mapDevs.find(dev_node.Url))
			{
				Poco::Logger::get("PCC").warning("[%s]该设备已经存在，忽略！", dev_node.Url);
				continue;
			}

			// 使用 StringTokenizer 分割字符串
			StringTokenizer tokenizer(dev_node.Url, ":");
			if (tokenizer.count() < 4)
				continue;

			// 遍历结果
			std::vector<std::string> vecStr;
			for (auto it = tokenizer.begin(); it != tokenizer.end(); ++it) {
				vecStr.push_back(*it);
			}

			dev_node.ip = vecStr[0];
			dev_node.port = std::atoi((vecStr[1].c_str()));
			dev_node.user = vecStr[2];
			dev_node.password = vecStr[3];

			if (!strcmp(dev_node.platType.c_str(), "IVS3800"))
			{
				if (tokenizer.count() < 6)
				{
					Poco::Logger::get("PCC").warning("[%s]该设备已经存在，忽略！", dev_node.Url);
					continue;
				}
				dev_node.httpIp = vecStr[4];
				dev_node.httpPort = std::atoi((vecStr[5].c_str()));
				dev_node.strCn = xml.GetAttrib("CN");
			}

			while (xml.FindChildElem("Channel"))
			{
				ChNode nodeCh; 
				nodeCh.ChId = xml.GetChildAttrib("id");
				nodeCh.ChNo = atoi(xml.GetChildAttrib("chno").c_str());
				dev_node.m_mapChNode[nodeCh.ChId] = nodeCh;

				m_mapGBID[nodeCh.ChId] = dev_node.Url;
			}
			m_mapDevs[dev_node.Url] = dev_node;
		}

		if (xml.FindElem("Server"))
		{
			m_nPort = atoi(xml.GetAttrib("port").c_str());
			m_nWebPort = atoi(xml.GetAttrib("webPort").c_str());
		}

		if (xml.FindElem("Log"))
		{
			m_nKeepDays = atoi(xml.GetAttrib("KeepDays").c_str());
			std::string strLevel = xml.GetAttrib("Level");

			if (strLevel == "Error")
				m_nLevel = 0;
			else if (strLevel == "Warning")
				m_nLevel = 1;
			else if (strLevel == "Info")
				m_nLevel = 2;
			else if (strLevel == "Debug")
				m_nLevel = 3;
			else
				m_nLevel = 0;
		}

		xml.OutOfElem();
		Poco::Logger::get("PCC").information("*******************************************************************************");

		return true;
	}

	void CConfig::SetLevel(int level) {
		m_nLevel = level;
	}

	unsigned int CConfig::GetLevel()
	{
		return m_nLevel; 
	}
}