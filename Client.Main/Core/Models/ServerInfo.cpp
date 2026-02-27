#include "ServerInfo.h"

namespace Client::Main::Core::Models
{

	unsigned short ServerInfo::getServerId() const
	{
		return ServerId;
	}

	void ServerInfo::setServerId(unsigned short value)
	{
		ServerId = value;
	}

	unsigned char ServerInfo::getLoadPercentage() const
	{
		return LoadPercentage;
	}

	void ServerInfo::setLoadPercentage(unsigned char value)
	{
		LoadPercentage = value;
	}

	std::wstring ServerInfo::getServerName() const
	{
		return ServerName;
	}

	void ServerInfo::setServerName(const std::wstring &value)
	{
		ServerName = value;
	}

	std::wstring ServerInfo::getIpAddress() const
	{
		return IpAddress;
	}

	void ServerInfo::setIpAddress(const std::wstring &value)
	{
		IpAddress = value;
	}

	unsigned short ServerInfo::getPort() const
	{
		return Port;
	}

	void ServerInfo::setPort(unsigned short value)
	{
		Port = value;
	}

	std::wstring ServerInfo::ToString()
	{
		// Build a string representation of the ServerInfo object, including Server ID, Name (if available), and Load Percentage.
		std::wstring namePart = getServerName().empty() ? L"" : StringHelper::formatSimple(L" ({0})", getServerName());
		return StringHelper::formatSimple(L"Server ID: {0}{1}, Load: {2}%", getServerId(), namePart, getLoadPercentage());
	}
}
