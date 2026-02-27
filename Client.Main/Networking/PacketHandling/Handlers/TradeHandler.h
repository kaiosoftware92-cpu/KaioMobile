#pragma once

#include "IGamePacketHandler.h"
#include <string>
#include <vector>
#include <stdexcept>
#include "stringhelper.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Networking { class NetworkManager; }

using namespace Microsoft::Extensions::Logging;
using namespace MUnique::OpenMU::Network::Packets::ServerToClient;
using namespace Client::Main::Core::Client;
using namespace Client::Main::Core::Utilities;
using namespace Client::Main::Networking;
using namespace Client::Main::Controls::UI;
using namespace Client::Main::Controls::UI::Game::Inventory;
using namespace Client::Main::Controls::UI::Game::Trade;
using namespace Client::Main::Scenes;

namespace Client::Main::Networking::PacketHandling::Handlers
{
	/// <summary>
	/// Handles packets related to player-to-player trading.
	/// </summary>
	class TradeHandler : public IGamePacketHandler
	{
	private:
		ILogger<TradeHandler*> *const _logger;
		CharacterState *const _characterState;
		NetworkManager *const _networkManager;
		const TargetProtocolVersion _targetVersion;

	public:
		virtual ~TradeHandler()
		{
			delete _logger;
			delete _characterState;
			delete _networkManager;
		}

		TradeHandler(ILoggerFactory *loggerFactory, CharacterState *characterState, NetworkManager *networkManager, TargetProtocolVersion targetVersion);

		/// <summary>
		/// TradeRequestAnswer (0x37): Server response when trade request is accepted.
		/// Opens trade window for both players.
		/// </summary>
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [PacketHandler(0x37, PacketRouter.NoSubCode)] public Task HandleTradeRequestAnswerAsync(Memory<byte> packet)
		Task *HandleTradeRequestAnswerAsync(Memory<unsigned char> *packet);

		/// <summary>
		/// TradeItemAdded (0x39): Partner added an item to the trade.
		/// </summary>
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [PacketHandler(0x39, PacketRouter.NoSubCode)] public Task HandleTradeItemAddedAsync(Memory<byte> packet)
		Task *HandleTradeItemAddedAsync(Memory<unsigned char> *packet);

		/// <summary>
		/// TradeItemRemoved (0x38): Partner removed an item from the trade.
		/// </summary>
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [PacketHandler(0x38, PacketRouter.NoSubCode)] public Task HandleTradeItemRemovedAsync(Memory<byte> packet)
		Task *HandleTradeItemRemovedAsync(Memory<unsigned char> *packet);

		/// <summary>
		/// TradeMoneySetResponse (0x3A, 0x01): Confirmation when we set money in trade.
		/// </summary>
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [PacketHandler(0x3A, 0x01)] public Task HandleTradeMoneySetResponseAsync(Memory<byte> packet)
		Task *HandleTradeMoneySetResponseAsync(Memory<unsigned char> *packet);

		/// <summary>
		/// TradeMoneyUpdate (0x3B): Partner updated money amount in trade.
		/// </summary>
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [PacketHandler(0x3B, PacketRouter.NoSubCode)] public Task HandleTradeMoneyUpdateAsync(Memory<byte> packet)
		Task *HandleTradeMoneyUpdateAsync(Memory<unsigned char> *packet);

		/// <summary>
		/// TradeButtonStateChanged (0x3C): Trade confirmation button state changed.
		/// </summary>
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [PacketHandler(0x3C, PacketRouter.NoSubCode)] public Task HandleTradeButtonStateChangedAsync(Memory<byte> packet)
		Task *HandleTradeButtonStateChangedAsync(Memory<unsigned char> *packet);

		/// <summary>
		/// TradeFinished (0x3D): Trade completed or cancelled.
		/// </summary>
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [PacketHandler(0x3D, PacketRouter.NoSubCode)] public Task HandleTradeFinishedAsync(Memory<byte> packet)
		Task *HandleTradeFinishedAsync(Memory<unsigned char> *packet);
	};
}
