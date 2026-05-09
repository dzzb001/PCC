#pragma once
#include <Poco/Util/ServerApplication.h>
#include "Poco/Util/Option.h"
#include "Poco/Util/OptionSet.h"

class PCCApp : public Poco::Util::ServerApplication
{
public:
	PCCApp();
	~PCCApp();
	void initialize(Application& self);
public:
	int InitLog();
	int main(const std::vector<std::string>& args);
};

