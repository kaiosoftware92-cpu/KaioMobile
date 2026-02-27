#pragma once

#include "IGamePacketHandler.h"
#include <string>
#include <stdexcept>
#include <optional>
#include "stringhelper.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Networking { class NetworkManager; }

using namespace Microsoft::Extensions::Logging;
using namespace MUnique::OpenMU::Network::Packets::ServerToClient;
using namespace Client::Main::Core::Client;
using namespace Client::Main::Core::Utilities;
using namespace Client::Main::Networking;
using namespace Client::Main::Controls::UI::Game::Inventory;
using namespace Client::Main::Controls::UI;
using namespace Client::Main::Scenes;
using namespace Client::Main::Controls::UI::Game;

namespace Client::Main::Networking::PacketHandling::Handlers
{
	/// <summary>
	/// Handles packets related to NPC shops (StoreItemList etc.).
	/// </summary>
	class ShopHandler : public IGamePacketHandler
	{
	private:
		ILogger<ShopHandler*> *const _logger;
		CharacterState *const _characterState;
		NetworkManager *const _networkManager;
		const TargetProtocolVersion _targetVersion;
		std::optional<NpcWindowResponse::NpcWindow*> _lastWindow;

	public:
		virtual ~ShopHandler()
		{
			delete _logger;
			delete _characterState;
			delete _networkManager;
		}

		ShopHandler(ILoggerFactory *loggerFactory, CharacterState *characterState, NetworkManager *networkManager, TargetProtocolVersion targetVersion);

		/// <summary>
		/// NpcWindowResponse: Open shop window when server requests a merchant window.
		/// </summary>
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [PacketHandler(0x30, PacketRouter.NoSubCode)] public Task HandleNpcWindowResponseAsync(Memory<byte> packet)
		Task *HandleNpcWindowResponseAsync(Memory<unsigned char> *packet);

		/// <summary>
		/// StoreItemList: Sent when opening merchant NPC or vault. Displays items in the opened window.
		/// </summary>
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [PacketHandler(0x31, PacketRouter.NoSubCode)] public Task HandleStoreItemListAsync(Memory<byte> packet)
		Task *HandleStoreItemListAsync(Memory<unsigned char> *packet);

//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [PacketHandler(0x86, PacketRouter.NoSubCode)] public Task HandleItemCraftingResultAsync(Memory<byte> packet)
		Task *HandleItemCraftingResultAsync(Memory<unsigned char> *packet);

		/// <summary>
		/// Handle 0x32 (Buy) results. For this family, some packets have no subcode (ItemBought),
		/// and failure (NpcItemBuyFailed) is a short 4-byte packet which some servers send with subcode.
		/// We treat all 0x32 as 'no subcode' in the router and differentiate by length here.
		/// </summary>
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [PacketHandler(0x32, PacketRouter.NoSubCode)] public Task HandleNpcBuyResultsAsync(Memory<byte> packet)
		Task *HandleNpcBuyResultsAsync(Memory<unsigned char> *packet);

		/// <summary>
		/// Handles result of sell item to NPC (0x33). Updates money is handled elsewhere; here we cleanup inventory.
		/// </summary>
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [PacketHandler(0x33, PacketRouter.NoSubCode)] public Task HandleNpcItemSellResultAsync(Memory<byte> packet)
		Task *HandleNpcItemSellResultAsync(Memory<unsigned char> *packet);
	};
}
