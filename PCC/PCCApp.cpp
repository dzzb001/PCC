#include "PCCApp.h"

#include <Poco/Logger.h>
#include <Poco/FileChannel.h>
#include <Poco/Net/RemoteSyslogChannel.h>
#include "Poco/PatternFormatter.h"
#include "Poco/FormattingChannel.h"
#include "Poco/ConsoleChannel.h"
#include "Poco/AutoPtr.h"
#include <Poco/SplitterChannel.h>

#include <Poco/LoggingFactory.h>
#include <Poco/LoggingFactory.h>

#include <Poco/DateTimeFormat.h>
#include <Poco/DateTimeFormatter.h>

#include <Poco/DateTime.h>
#include <Poco/DateTimeFormatter.h>
#include "Poco/Timezone.h"
#include "Poco/Timestamp.h"

#include "UDPServer.h"
#include "CWebServer.h"
#include <iostream>
#include "CDeviceManager.h"

#include "Config.h"

#include <Poco/File.h>
#include <Poco/Path.h>

using namespace Poco;
using namespace Poco::Util;
using namespace Poco::Net;


PCCApp::PCCApp()
{

}

PCCApp::~PCCApp()
{

}

void PCCApp::initialize(Application& self)
{
    // 调用基类的 initialize() 函数
    ServerApplication::initialize(self);
}

int PCCApp::InitLog()
{
    Poco::Path path;
    std::string curPath = path.current();
    curPath += "log";
    Poco::File file(curPath);

    if (!file.exists())
    {
        file.createDirectory();
    }

    // 创建一个Logger
    Poco::Logger& logger = Poco::Logger::get("BallCenter");

    // 创建一个文件通道
    Poco::AutoPtr<Poco::FileChannel> pFileChannel(new Poco::FileChannel);
    pFileChannel->setProperty("rotation", "5M");
    pFileChannel->setProperty("archive", "timestamp");
    pFileChannel->setProperty("path", "./log/ball.log");

    int nKeepDays = 10;// Config::CConfig::GetInstance().GetKeepDays();
    if (nKeepDays <= 0)
        nKeepDays = 1;
    std::string strDays = std::to_string(nKeepDays) + " days";
    pFileChannel->setProperty("purgeAge", /*"10 days"*/strDays);


    // 创建一个PatternFormatter，并设置时间戳格式
    Poco::AutoPtr<Poco::PatternFormatter> pFormatter(new Poco::PatternFormatter);
    pFormatter->setProperty("pattern", "%Y-%m-%d %H:%M:%S.%i [%p] %t");
    pFormatter->setProperty("times", "local");

    // 创建一个FormattingChannel，并将PatternFormatter和FileChannel关联起来
    Poco::AutoPtr<Poco::FormattingChannel> pFormattingChannel(new Poco::FormattingChannel(pFormatter, pFileChannel));

    // 创建一个ConsoleChannel作为控制台输出通道
    Poco::AutoPtr<Poco::ConsoleChannel> pConsoleChannel(new Poco::ConsoleChannel);
    Poco::AutoPtr<Poco::FormattingChannel> pFormattingChannel2(new Poco::FormattingChannel(pFormatter, pConsoleChannel));

    // 将FormattingChannel和ConsoleChannel添加到SplitterChannel中
    Poco::AutoPtr<Poco::SplitterChannel> pSplitterChannel(new Poco::SplitterChannel);
    pSplitterChannel->addChannel(pFormattingChannel);
    pSplitterChannel->addChannel(pFormattingChannel2);

    // 创建一个远程syslog通道
    //Poco::AutoPtr<Poco::Net::RemoteSyslogChannel> pSyslogChannel(new Poco::Net::RemoteSyslogChannel);
    // 将SplitterChannel和SyslogChannel添加到Logger中

    logger.setChannel(pSplitterChannel);

    // 设置日志等级
    switch (Config::CConfig::GetInstance().GetLevel())
    {
    case 0:
        logger.setLevel(Poco::Message::PRIO_ERROR);
        break;
    case 1:
        logger.setLevel(Poco::Message::PRIO_WARNING);
        break;
    case 2:
        logger.setLevel(Poco::Message::PRIO_INFORMATION);
        break;
    case 3:
        logger.setLevel(Poco::Message::PRIO_DEBUG);
        break;
    default:
        logger.setLevel(Poco::Message::PRIO_ERROR);
        break;
    }    
    return 0;
}

/*
    poco 日志输出非常耗时，所以为了不影响性能尽量不要使用debug等级，减少日志输出
*/

int PCCApp::main(const std::vector<std::string>& args)
{
    //加载配置文件
    Config::CConfig::GetInstance().Load();

    //初始化日志
    InitLog();

    Poco::Util::Application& app = Poco::Util::Application::instance();

    //CDeviceManager manager;
    CDeviceManager& manager = CDeviceManager::GetInstance();

    int nPort = Config::CConfig::GetInstance().GetPort();
    UDPServer _server(nPort);

    _server.setOnMessage(CDeviceManager::MessageCallback, &manager);

    // 定义错误回调
    _server.setOnError([](const std::string& err) {
        std::cerr << "Error: " << err << std::endl;
        });

    std::cout << "udp server start sucess. bind port " << nPort << std::endl;
    int nWebPort = Config::CConfig::GetInstance().GetWebPort();
    CWebServer _webServer(nWebPort);
    _webServer.StartServer();
    //_webServer.setOnMessage(CDeviceManager::MessageCallback, &manager);

    std::cout << "web server start sucess." << std::endl; 

    waitForTerminationRequest();

    _server.stop();
    _webServer.StopServer();
    std::cout << "udp server stop sucess" << std::endl;
    return 0;
}