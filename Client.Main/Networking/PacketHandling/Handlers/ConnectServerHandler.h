#pragma once

#include "IGamePacketHandler.h"
#include <string>
#include <vector>
#include <stdexcept>

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Networking { class NetworkManager; }

using namespace Microsoft::Extensions::Logging;
using namespace MUnique::OpenMU::Network::Packets::ConnectServer;
using namespace Client::Main::Core::Models; // For ServerInfo

namespace Client::Main::Networking::PacketHandling::Handlers
{
	/// <summary>
	/// Processes packets from the connect server, including handshake, server list, and connection info.
	/// </summary>
	class ConnectServerHandler : public IGamePacketHandler
	{
		// ──────────────────────────── Fields ────────────────────────────
	private:
		ILogger<ConnectServerHandler*> *const _logger;
		NetworkManager *const _networkManager;

		// ───────────────────────── Constructors ─────────────────────────
	public:
		virtual ~ConnectServerHandler()
		{
			delete _logger;
			delete _networkManager;
		}

		ConnectServerHandler(ILoggerFactory *loggerFactory, NetworkManager *networkManager);

		// ───────────────────────── Packet Handlers ─────────────────────────

		/// <summary>
		/// Handles the initial Hello packet from the connect server.
		/// </summary>
		Task *HandleHelloAsync(Memory<unsigned char> *packet);

		/// <summary>
		/// Handles the response containing the list of available game servers.
		/// </summary>
		Task *HandleServerListResponseAsync(Memory<unsigned char> *packet);

		/// <summary>
		/// Handles the response containing connection details for the selected game server.
		/// </summary>
		Task *HandleConnectionInfoResponseAsync(Memory<unsigned char> *packet);
	};
}
