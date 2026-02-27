#include "ConnectServerService.h"
#include "../ConnectionManager.h"

using namespace Microsoft::Extensions::Logging;
using namespace MUnique::OpenMU::Network;
using namespace Client::Main::Networking::PacketHandling;
using namespace MUnique::OpenMU::Network::Packets::ConnectServer;

namespace Client::Main::Networking::Services
{

	ConnectServerService::ConnectServerService(ConnectionManager *connectionManager, ILogger<ConnectServerService*> *logger) : _connectionManager(connectionManager), _logger(logger)
	{
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task RequestServerListAsync()
	Task *ConnectServerService::RequestServerListAsync()
	{
		if (!_connectionManager->getIsConnected())
		{
			_logger->LogError(L"No connection to Connect Server; cannot request server list.");
			return;
		}

		_logger->LogInformation(L"Sending ServerListRequest packet...");
		try
		{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
			await _connectionManager->getConnection()->SendServerListRequestAsync();

			_logger->LogInformation(L"ServerListRequest packet sent.");
		}
		catch (const std::runtime_error &ex)
		{
			_logger->LogError(ex, L"Error sending ServerListRequest packet.");
		}
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task RequestConnectionInfoAsync(ushort serverId)
	Task *ConnectServerService::RequestConnectionInfoAsync(unsigned short serverId)
	{
		if (!_connectionManager->getIsConnected())
		{
			_logger->LogError(L"No connection to Connect Server; cannot request connection info.");
			return;
		}

		_logger->LogInformation(L"Requesting connection info for Server ID {ServerId}...", serverId);
		try
		{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
			await _connectionManager->getConnection()->SendConnectionInfoRequestAsync(serverId);

			_logger->LogInformation(L"ConnectionInfoRequest packet sent for Server ID {ServerId}.", serverId);
		}
		catch (const std::runtime_error &ex)
		{
			_logger->LogError(ex, L"Error sending ConnectionInfoRequest packet for Server ID {ServerId}.", serverId);
		}
	}
}
