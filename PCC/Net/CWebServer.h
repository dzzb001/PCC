#pragma once
/*
* rte2 http server,支持websocket
*/
#include <thread>
#include <Poco/Net/HTTPRequestHandlerFactory.h>
#include <Poco/Net/HTTPRequestHandler.h>
#include <Poco/Net/HTTPServer.h>
#include <Poco/Net/ServerSocket.h>
#include <Poco/ThreadPool.h>
#include <Poco/Runnable.h>
#include "Poco/AutoPtr.h"
#include <Poco/Stopwatch.h>
#include <Poco/NotificationQueue.h>
#include <Poco/RunnableAdapter.h>
#include <Poco/Thread.h>
#include <Poco/Logger.h>
#include <Poco/Event.h>
#include <fstream>
#include "Message.h"

#define REGIST_CONSUL_URL               "/v1/agent/service/register?replace-existing-checks-true"
#define SYZ_REQ_PTZ_URL                 "/syz/pcc/setptz/"
#define SYZ_REQ_PTZ_URL_                "/syz/pcc/setptz"
#define SYZ_REQ_PAN_URL                 "/syz/pcc/pan/"
#define SYZ_REQ_PAN_URL_                "/syz/pcc/pan"
#define SYZ_QUERY_PTZ_URL               "/syz/pcc/getptz/"
#define SYZ_QUERY_PTZ_URL_              "/syz/pcc/getptz"


using namespace Poco::Net;
using namespace Poco;

//漏桶算法实现限流
class TokenBucket : public Poco::Runnable
{
public:
    TokenBucket(int capacity, int rate) : _capacity(capacity), _rate(rate)
    {
        _thread.start(*this);
    }

    ~TokenBucket()
    {
        _thread.join();
    }
     
    void run()
    {
        while (!_stop)
        {
            // 每隔一定时间往漏桶中添加一个令牌
            if (_queue.size() < _capacity)
            {
                _queue.enqueueNotification(new Poco::Notification());
            }
            Poco::Thread::sleep(_rate);
        }
        _queue.clear();
    }

    void stop()
    {
        _stop = true;
        _queue.wakeUpAll();
    }

private:
    int _capacity;
    int _rate;
    bool _stop = false;
    Poco::Thread _thread;

public:
    //poco 消息队列是线程安全的
    Poco::NotificationQueue _queue; // 这个消息队列是控制流量的
};


class RteRequestHandlerFactory : public Poco::Net::HTTPRequestHandlerFactory
{
public:
    RteRequestHandlerFactory(TokenBucket& _token,Poco::NotificationQueue& queue) : _tokenBucket(_token),m_queueTask(queue), m_timeout(5)
    {
    }

    Poco::Net::HTTPRequestHandler* createRequestHandler(const Poco::Net::HTTPServerRequest& request);

    ~RteRequestHandlerFactory()
    {
    }

private:
    TokenBucket& _tokenBucket;  //令牌管理器

    Poco::NotificationQueue& m_queueTask;   //控制web请求的消息队列，这样达到在一个线程里串行处理每一个请求。外部创建
    int m_timeout;                          //请求超时处理
};

class CWebServer
{
public:
    explicit CWebServer(unsigned int nPort);
    explicit CWebServer();
	~CWebServer();

public:
	int StartServer();
	int StopServer();
	//向consul注册
    int RegistConsul(std::string strIp, unsigned short nPort, std::string strAppId);
    void monitor_thread();

    // 设置消息回调
    void setOnMessage(callbackMessage::MessageCallback cb, void* pUser)
    {
        _onMessage = cb;
        m_pUser = pUser;
    }

    // 设置错误回调
    void setOnError(callbackMessage::ErrorCallback cb)
    {
        _onError = cb;
    }

    std::thread m_hMonitorThread;
    callbackMessage::MessageCallback _onMessage = nullptr;
    void* m_pUser;
protected:
	//服务器线程池
    Poco::ThreadPool                m_threadPool;
	
	//http server
	Poco::SharedPtr<HTTPServer>		m_pHttpServer;


    Poco::Thread                    m_threadTask;
    Poco::NotificationQueue         m_queueTask; // 消息队列是控制web请求任务

    TokenBucket                     m_tokenBucket;//令牌管理器
    bool                            m_bMonitor = true;
    unsigned int                    m_nPort;

    callbackMessage::ErrorCallback _onError;
    //初始化web处理函数
    void RegistWebCallback() {};
private:
};

//处理consul服务器发送的心跳
class ConsulServerRequestHandler : public Poco::Net::HTTPRequestHandler
{
public:
    explicit ConsulServerRequestHandler(Poco::NotificationQueue& queue) : _queue(queue)    {}
    void handleRequest(Poco::Net::HTTPServerRequest& request, Poco::Net::HTTPServerResponse& response);
private:
    Poco::NotificationQueue& _queue;
};

class ApiRequestHandler : public Poco::Net::HTTPRequestHandler
{
public:
    ApiRequestHandler(Poco::NotificationQueue& queue, Poco::NotificationQueue& queueTask, int timeout) : _queue(queue), _queueTask(queueTask), m_timeout(timeout){}
    
    //放入队列，在线程中处理。
    void handleRequest(Poco::Net::HTTPServerRequest& request, Poco::Net::HTTPServerResponse& response);

    //直接处理web请求不放入队列，在线程中处理。
    void handleRequestImmediate(Poco::Net::HTTPServerRequest& request, Poco::Net::HTTPServerResponse& response);
private:
    Poco::NotificationQueue& _queue;        //令牌队列
    Poco::NotificationQueue& _queueTask;    //任务队列
    int m_timeout;
};

//处理云台上下左右等控制命令
class PanRequestHandler : public Poco::Net::HTTPRequestHandler
{
public:
    explicit PanRequestHandler() {}
    void handleRequest(Poco::Net::HTTPServerRequest& request, Poco::Net::HTTPServerResponse& response);
};

//处理查询PTZ请求
class QueryPtzRequestHandler : public Poco::Net::HTTPRequestHandler
{
public:
    explicit QueryPtzRequestHandler() {}
    void handleRequest(Poco::Net::HTTPServerRequest& request, Poco::Net::HTTPServerResponse& response);
};