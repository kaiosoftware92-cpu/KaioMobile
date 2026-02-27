#pragma once

#include <string>
#include "stringhelper.h"

namespace Client::Main::Core::Models
{
	/// <summary>
	/// Represents information about a game server, as received from the Connect Server.
	/// This class holds details such as the server's ID, load percentage, and optionally its name, IP address, and port.
	/// </summary>
	class ServerInfo
	{
	private:
		unsigned short ServerId = 0;
		unsigned char LoadPercentage = 0;
		std::wstring ServerName;
		std::wstring IpAddress;
		unsigned short Port = 0;

		/// <summary>
		/// Gets or sets the unique identifier for the game server.
		/// This ID is used to reference the server in communication with the Connect Server.
		/// </summary>
	public:
		unsigned short getServerId() const;
		void setServerId(unsigned short value);

		/// <summary>
		/// Gets or sets the current load percentage of the game server.
		/// This value indicates how busy the server is, typically ranging from 0% to 100%.
		/// </summary>
		unsigned char getLoadPercentage() const;
		void setLoadPercentage(unsigned char value);

		/// <summary>
		/// Gets or sets the optional name of the game server.
		/// The server name might not always be provided by the protocol, so it can be null.
		/// </summary>
		std::wstring getServerName() const;
		void setServerName(const std::wstring &value);

		/// <summary>
		/// Gets or sets the optional IP address of the game server.
		/// This is typically populated after requesting connection information for a specific server.
		/// </summary>
		std::wstring getIpAddress() const;
		void setIpAddress(const std::wstring &value);

		/// <summary>
		/// Gets or sets the port number of the game server.
		/// This is typically populated after requesting connection information for a specific server.
		/// </summary>
		unsigned short getPort() const;
		void setPort(unsigned short value);

		/// <inheritdoc />
		std::wstring ToString();
	};
}
