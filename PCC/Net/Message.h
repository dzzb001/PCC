#pragma once
#include <functional>
#include "Poco/Net/Net.h"
#include "Poco/Net/SocketAddress.h"

class callbackMessage
{
public:
	using MessageCallback = std::function<void(const std::string&,
		const Poco::Net::SocketAddress&, void* pUser)>;
	using ErrorCallback = std::function<void(const std::string&)>;
public:
	callbackMessage() {};
	~callbackMessage() {};
};