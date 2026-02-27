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
using namespace Client::Main::Core::Utilities;
using namespace Client::Main::Core::Client;
using namespace Client::Main::Controllers;
using namespace Client::Main::Controls::UI;
using namespace Client::Main::Models;
using namespace Client::Main::Controls;
using namespace Client::Main::Controls::UI::Game;
using namespace Client::Main::Objects;
using namespace MUnique::OpenMU::Network::Packets;

namespace Client::Main::Networking::PacketHandling::Handlers
{
	/// <summary>
	/// Handles packets related to inventory, items, and money updates.
	/// </summary>
	class InventoryHandler : public IGamePacketHandler
	{
		// ──────────────────────────── Fields ────────────────────────────
	private:
		ILogger<InventoryHandler*> *const _logger;
		CharacterState *const _characterState;
		NetworkManager *const _networkManager;
		const TargetProtocolVersion _targetVersion;

		// ───────────────────────── Constructors ─────────────────────────
	public:
		virtual ~InventoryHandler()
		{
			delete _logger;
			delete _characterState;
			delete _networkManager;
		}

		InventoryHandler(ILoggerFactory *loggerFactory, CharacterState *characterState, NetworkManager *networkManager, TargetProtocolVersion targetVersion);

		// ─────────────────────── Packet Handlers ────────────────────────

//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [PacketHandler(0xF3, 0x10)] public Task HandleCharacterInventoryAsync(Memory<byte> packet)
		Task *HandleCharacterInventoryAsync(Memory<unsigned char> *packet);

//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [PacketHandler(0x22, 0xFE)] public Task HandleInventoryMoneyUpdateAsync(Memory<byte> packet)
		Task *HandleInventoryMoneyUpdateAsync(Memory<unsigned char> *packet);

//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [PacketHandler(0x81, PacketRouter.NoSubCode)] public Task HandleVaultMoneyUpdateAsync(Memory<byte> packet)
		Task *HandleVaultMoneyUpdateAsync(Memory<unsigned char> *packet);

//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [PacketHandler(0x22, 0x01)] public Task HandleItemAddedToInventoryAsync(Memory<byte> packet)
		Task *HandleItemAddedToInventoryAsync(Memory<unsigned char> *packet);

//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [PacketHandler(0x22, PacketRouter.NoSubCode)] public Task HandleItemPickupFailedAsync(Memory<byte> packet)
		Task *HandleItemPickupFailedAsync(Memory<unsigned char> *packet);

	private:
		void ShowPickupChatMessage(const std::wstring &message, MessageType messageType = MessageType::System);

		void ResetPendingPickupObject();

	public:
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [PacketHandler(0x28, PacketRouter.NoSubCode)] public Task HandleItemRemovedAsync(Memory<byte> packet)
		Task *HandleItemRemovedAsync(Memory<unsigned char> *packet);

//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [PacketHandler(0x24, PacketRouter.NoSubCode)] public Task HandleItemMovedOrFailedAsync(Memory<byte> packet)
		Task *HandleItemMovedOrFailedAsync(Memory<unsigned char> *packet);

//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [PacketHandler(0x23, PacketRouter.NoSubCode)] public Task HandleDropItemAckAsync(Memory<byte> packet)
		Task *HandleDropItemAckAsync(Memory<unsigned char> *packet);

//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [PacketHandler(0x2A, PacketRouter.NoSubCode)] public Task HandleItemDurabilityChangedAsync(Memory<byte> packet)
		Task *HandleItemDurabilityChangedAsync(Memory<unsigned char> *packet);

//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [PacketHandler(0x26, 0xFD)] public Task HandleItemConsumptionFailedAsync(Memory<byte> packet)
		Task *HandleItemConsumptionFailedAsync(Memory<unsigned char> *packet);

//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [PacketHandler(0xF3, 0x14)] public Task HandleInventoryItemUpgradedAsync(Memory<byte> packet)
		Task *HandleInventoryItemUpgradedAsync(Memory<unsigned char> *packet);

		// ────────────────────────── Helpers ────────────────────────────

		/// <summary>
		/// Parses the inventory packet and updates CharacterState accordingly.
		/// </summary>
	private:
		void UpdateInventoryFromPacket(ReadOnlySpan<unsigned char> *span);
	};
}
