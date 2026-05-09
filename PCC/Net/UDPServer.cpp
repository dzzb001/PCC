#include "UDPServer.h"

#include "Poco/Net/SocketAddress.h"
#include "Poco/Timespan.h"
#include <iostream>


using Poco::Net::Socket;
using Poco::Net::DatagramSocket;
using Poco::Net::SocketAddress;
using Poco::Net::IPAddress;


UDPServer::UDPServer():
_thread("UDPServer"),
	_stop(false)
{
	_socket.bind(SocketAddress(), true);
	_thread.start(*this);
}

UDPServer::UDPServer( long lPort ):
	_stop(false)
{
	_socket.bind(SocketAddress(lPort), true);
	_thread.start(*this);
}

UDPServer::UDPServer(const SocketAddress& sa):
	_stop(false)
{
	_socket.bind(sa, true);
	_thread.start(*this);
}

UDPServer::~UDPServer()
{
	_stop = true;
	_thread.join();
}

Poco::UInt16 UDPServer::port() const
{
	return _socket.address().port();
}

void UDPServer::run()
{
	Poco::Timespan span(200*1000);
	while (!_stop)
	{
		if (_socket.poll(span, Socket::SELECT_READ))
		{
			try
			{
				char buffer[256] = { 0 };
				SocketAddress client;
				int n = _socket.receiveFrom(buffer, sizeof(buffer), client);

				std::string strMessage(reinterpret_cast<const char*>(buffer), n);
				if (_onMessage)
					_onMessage(strMessage, client, m_pUser);
				n = _socket.sendTo(buffer, n, client);
			}
			catch (Poco::Exception& exc)
			{
				if (_onError)
					_onError(exc.displayText());
				std::cerr << "UDPServer: " << exc.displayText() << std::endl;
			}
		}
	}
}

SocketAddress UDPServer::address() const
{
	return _socket.address();
}
