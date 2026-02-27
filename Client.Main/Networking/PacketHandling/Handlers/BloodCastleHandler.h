#pragma once

#include "IGamePacketHandler.h"
#include <stdexcept>

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Networking { class NetworkManager; }

using namespace Microsoft::Extensions::Logging;
using namespace MUnique::OpenMU::Network::Packets::ServerToClient;
using namespace Client::Main::Core::Client;
using namespace Client::Main::Networking;
using namespace Client::Main::Controls::UI;
using namespace Client::Main::Controls::UI::Game;
using namespace Client::Main::Core::Utilities;

namespace Client::Main::Networking::PacketHandling::Handlers
{
	/// <summary>
	/// Handles packets related to Blood Castle event.
	/// </summary>
	class BloodCastleHandler : public IGamePacketHandler
	{
	private:
		ILogger<BloodCastleHandler*> *const _logger;
		CharacterState *const _characterState;
		NetworkManager *const _networkManager;

	public:
		virtual ~BloodCastleHandler()
		{
			delete _logger;
			delete _characterState;
			delete _networkManager;
		}

		BloodCastleHandler(ILoggerFactory *loggerFactory, CharacterState *characterState, NetworkManager *networkManager);

		/// <summary>
		/// Handles Blood Castle game state updates (0x9B).
		/// Updates timer, monster count, and quest item carrier.
		/// </summary>
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [PacketHandler(0x9B, PacketRouter.NoSubCode)] public Task HandleMatchGameStateAsync(Memory<byte> packet)
		Task *HandleMatchGameStateAsync(Memory<unsigned char> *packet);

		/// <summary>
		/// Handles Blood Castle enter response (0x9A).
		/// Server response after player attempts to enter Blood Castle.
		/// </summary>
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [PacketHandler(0x9A, PacketRouter.NoSubCode)] public Task HandleBloodCastleEnterResponseAsync(Memory<byte> packet)
		Task *HandleBloodCastleEnterResponseAsync(Memory<unsigned char> *packet);

		/// <summary>
		/// Handles Blood Castle result (0x9A sub ?).
		/// This might be sent via a different packet structure - placeholder for now.
		/// </summary>
		void HandleBloodCastleResult(bool success, unsigned long long experience, int zen, int score);
	};
}
