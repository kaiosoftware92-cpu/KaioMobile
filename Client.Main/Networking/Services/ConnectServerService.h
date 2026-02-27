#pragma once

#include <stdexcept>

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Networking { class ConnectionManager; }

using namespace Microsoft::Extensions::Logging;
using namespace MUnique::OpenMU::Network;
using namespace Client::Main::Networking::PacketHandling;
using namespace MUnique::OpenMU::Network::Packets::ConnectServer;

namespace Client::Main::Networking::Services
{
	/// <summary>
	/// Handles communication with the Connect Server:
	/// requesting server lists and game server connection info.
	/// </summary>
	class ConnectServerService
	{
		// ───────────────────────── Fields ─────────────────────────

	private:
		ConnectionManager *const _connectionManager;
		ILogger<ConnectServerService*> *const _logger;

		// ─────────────────────── Constructors ───────────────────────

	public:
		virtual ~ConnectServerService()
		{
			delete _connectionManager;
			delete _logger;
		}

		ConnectServerService(ConnectionManager *connectionManager, ILogger<ConnectServerService*> *logger);

		// ─────────────────────── Public Methods ───────────────────────

		/// <summary>
		/// Requests the list of available game servers from the Connect Server.
		/// </summary>
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task RequestServerListAsync()
		Task *RequestServerListAsync();

		/// <summary>
		/// Requests connection information (IP and port) for the specified game server.
		/// </summary>
		/// <param name="serverId">The ID of the target game server.</param>
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task RequestConnectionInfoAsync(ushort serverId)
		Task *RequestConnectionInfoAsync(unsigned short serverId);
	};
}
