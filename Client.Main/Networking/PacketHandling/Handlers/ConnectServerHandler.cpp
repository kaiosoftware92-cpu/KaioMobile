#include "ConnectServerHandler.h"
#include "../../NetworkManager.h"

using namespace Microsoft::Extensions::Logging;
using namespace MUnique::OpenMU::Network::Packets::ConnectServer;
using namespace Client::Main::Core::Models;

namespace Client::Main::Networking::PacketHandling::Handlers
{

	ConnectServerHandler::ConnectServerHandler(ILoggerFactory *loggerFactory, NetworkManager *networkManager) : _logger(loggerFactory->CreateLogger<ConnectServerHandler*>()), _networkManager(networkManager)
	{
	}

	Task *ConnectServerHandler::HandleHelloAsync(Memory<unsigned char> *packet)
	{
		_logger->LogInformation(L"👋 Received Hello from Connect Server.");
		_networkManager->ProcessHelloPacket();
		return Task::CompletedTask;
	}

	Task *ConnectServerHandler::HandleServerListResponseAsync(Memory<unsigned char> *packet)
	{
		_logger->LogInformation(L"📊 Received Server List Response.");
		try
		{
			auto response = new ServerListResponse(packet);
			auto servers = std::vector<ServerInfo*>();
			unsigned short count = response->ServerCount;
			_logger->LogInformation(L"Server count: {Count}", count);

			for (int i = 0; i < count; i++)
			{
				auto info = response[i];
				ServerInfo *tempVar = new ServerInfo();
				tempVar->setServerId(info->ServerId);
				tempVar->setLoadPercentage(info->LoadPercentage);
				servers.push_back(tempVar);
				_logger->LogDebug(L"-> Server ID: {Id}, Load: {Load}%", info->ServerId, info->LoadPercentage);

//C# TO C++ CONVERTER TODO TASK: A 'delete tempVar' statement was not added since tempVar was passed to a method or constructor. Handle memory management manually.
			}

			_networkManager->StoreServerList(servers);

			delete response;
		}
		catch (const std::runtime_error &ex)
		{
			_logger->LogError(ex, L"Error parsing ServerListResponse packet.");
		}
		return Task::CompletedTask;
	}

	Task *ConnectServerHandler::HandleConnectionInfoResponseAsync(Memory<unsigned char> *packet)
	{
		_logger->LogInformation(L"🔗 Received Connection Info Response.");
		try
		{
			auto info = new ConnectionInfo(packet);
			std::wstring ip = info->IpAddress;
			unsigned short port = info->Port;
			_logger->LogInformation(L"Game server address: {IP}:{Port}", ip, port);
			_networkManager->SwitchToGameServer(ip, port);

			delete info;
		}
		catch (const std::runtime_error &ex)
		{
			_logger->LogError(ex, L"Error parsing ConnectionInfoResponse packet.");
		}
		return Task::CompletedTask;
	}
}
