#pragma once
#include <functional>
#include "Poco/Net/Net.h"
#include "Poco/Net/DatagramSocket.h"
#include "Poco/Net/SocketAddress.h"
#include "Poco/Thread.h"
#include "Message.h"

class UDPServer : public Poco::Runnable
{
public:
	UDPServer(void);
	UDPServer( long lPort );
	UDPServer(const Poco::Net::SocketAddress& sa);
	~UDPServer(void);

	Poco::UInt16 port() const;
	Poco::Net::SocketAddress address() const;
	void run();
	void stop(){_stop = true;}

	// 设置消息回调
	void setOnMessage(callbackMessage::MessageCallback cb,void *pUser)
	{
		_onMessage = cb;
		m_pUser = pUser;
	}

	// 设置错误回调
	void setOnError(callbackMessage::ErrorCallback cb)
	{
		_onError = cb;
	}

private:
	Poco::Net::DatagramSocket _socket;
	Poco::Thread _thread;
	std::atomic<bool> _stop;
	callbackMessage::MessageCallback _onMessage;
	void* m_pUser;
	callbackMessage::ErrorCallback _onError;
};

