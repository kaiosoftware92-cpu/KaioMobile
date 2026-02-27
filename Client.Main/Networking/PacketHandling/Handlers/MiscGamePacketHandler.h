#pragma once

#include "IGamePacketHandler.h"
#include <string>
#include <vector>
#include <stdexcept>
#include "exceptionhelper.h"
#include "stringhelper.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Networking { class NetworkManager; }

using namespace Microsoft::Extensions::Logging;
using namespace MUnique::OpenMU::Network::Packets;
using namespace MUnique::OpenMU::Network::Packets::ServerToClient;
using namespace Client::Main::Core::Utilities;
using namespace Client::Main::Networking::Services;
using namespace Client::Main::Core::Client;
using namespace Client::Main::Controls::UI;
using namespace Client::Main::Controls::UI::Game;
using namespace Client::Main::Scenes;
using namespace Client::Main::Models;
using namespace Client::Main::Controls::UI::Game::Hud;

namespace Client::Main::Networking::PacketHandling::Handlers
{
	/// <summary>
	/// Handles miscellaneous game packets such as login, character listing, weather, quests, and messenger initialization.
	/// </summary>
	class MiscGamePacketHandler : public IGamePacketHandler
	{
		// ──────────────────────────── Fields ────────────────────────────
	private:
		ILogger<MiscGamePacketHandler*> *const _logger;
		NetworkManager *const _networkManager;
		CharacterService *const _characterService;
		CharacterState *const _characterState;
		const TargetProtocolVersion _targetVersion;
		ScopeManager *const _scopeManager;

		// ───────────────────────── Constructors ─────────────────────────
	public:
		virtual ~MiscGamePacketHandler()
		{
			delete _logger;
			delete _networkManager;
			delete _characterService;
			delete _characterState;
			delete _scopeManager;
		}

		MiscGamePacketHandler(ILoggerFactory *loggerFactory, NetworkManager *networkManager, CharacterService *characterService, CharacterState *characterState, ScopeManager *scopeManager, TargetProtocolVersion targetVersion);

		// ─────────────────────── Packet Handlers ────────────────────────

//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [PacketHandler(0x50, PacketRouter.NoSubCode)] public Task HandleGuildJoinRequestAsync(Memory<byte> packet)
		Task *HandleGuildJoinRequestAsync(Memory<unsigned char> *packet);

//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [PacketHandler(0x36, PacketRouter.NoSubCode)] public Task HandleTradeRequestAsync(Memory<byte> packet)
		Task *HandleTradeRequestAsync(Memory<unsigned char> *packet);

//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [PacketHandler(0xAA, 0x02)] public Task HandleDuelStartRequestAsync(Memory<byte> packet)
		Task *HandleDuelStartRequestAsync(Memory<unsigned char> *packet);

//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [PacketHandler(0xAA, 0x01)] public Task HandleDuelStartResultAsync(Memory<byte> packet)
		Task *HandleDuelStartResultAsync(Memory<unsigned char> *packet);

//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [PacketHandler(0xAA, 0x03)] public Task HandleDuelEndAsync(Memory<byte> packet)
		Task *HandleDuelEndAsync(Memory<unsigned char> *packet);

//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [PacketHandler(0x90, PacketRouter.NoSubCode)] public Task HandleDevilSquareEnterResultAsync(Memory<byte> packet)
		Task *HandleDevilSquareEnterResultAsync(Memory<unsigned char> *packet);

//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [PacketHandler(0x92, PacketRouter.NoSubCode)] public Task HandleUpdateMiniGameStateAsync(Memory<byte> packet)
		Task *HandleUpdateMiniGameStateAsync(Memory<unsigned char> *packet);

	private:
		bool IsDevilSquareState(UpdateMiniGameState::MiniGameTypeState *state);

		bool IsInDevilSquare();

	public:
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [PacketHandler(0xAA, 0x04)] public Task HandleDuelScoreAsync(Memory<byte> packet)
		Task *HandleDuelScoreAsync(Memory<unsigned char> *packet);

//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [PacketHandler(0xAA, 0x05)] public Task HandleDuelHealthUpdateAsync(Memory<byte> packet)
		Task *HandleDuelHealthUpdateAsync(Memory<unsigned char> *packet);

//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [PacketHandler(0xAA, 0x06)] public Task HandleDuelStatusAsync(Memory<byte> packet)
		Task *HandleDuelStatusAsync(Memory<unsigned char> *packet);

//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [PacketHandler(0xAA, 0x07)] public Task HandleDuelInitAsync(Memory<byte> packet)
		Task *HandleDuelInitAsync(Memory<unsigned char> *packet);

//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [PacketHandler(0xAA, 0x08)] public Task HandleDuelSpectatorAddedAsync(Memory<byte> packet)
		Task *HandleDuelSpectatorAddedAsync(Memory<unsigned char> *packet);

//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [PacketHandler(0xAA, 0x09)] public Task HandleDuelWatchEndAsync(Memory<byte> packet)
		Task *HandleDuelWatchEndAsync(Memory<unsigned char> *packet);

//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [PacketHandler(0xAA, 0x0A)] public Task HandleDuelSpectatorRemovedAsync(Memory<byte> packet)
		Task *HandleDuelSpectatorRemovedAsync(Memory<unsigned char> *packet);

//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [PacketHandler(0xAA, 0x0B)] public Task HandleDuelSpectatorListAsync(Memory<byte> packet)
		Task *HandleDuelSpectatorListAsync(Memory<unsigned char> *packet);

//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [PacketHandler(0xAA, 0x0C)] public Task HandleDuelFinishedAsync(Memory<byte> packet)
		Task *HandleDuelFinishedAsync(Memory<unsigned char> *packet);

//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [PacketHandler(0xAA, 0x0D)] public Task HandleDuelRoundStartAsync(Memory<byte> packet)
		Task *HandleDuelRoundStartAsync(Memory<unsigned char> *packet);

	private:
		void ShowSystemMessage(const std::wstring &message, MessageType type);

	public:
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [PacketHandler(0xF1, 0x00)] public Task HandleGameServerEnteredAsync(Memory<byte> packet)
		Task *HandleGameServerEnteredAsync(Memory<unsigned char> *packet);

//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [PacketHandler(0xF1, 0x01)] public Task HandleLoginResponseAsync(Memory<byte> packet)
		Task *HandleLoginResponseAsync(Memory<unsigned char> *packet);

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: [PacketHandler(0xF1, 0x02)] public async Task HandleLogoutResponseAsync(Memory<byte> packet)
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [PacketHandler(0xF1, 0x02)] public async Task HandleLogoutResponseAsync(Memory<byte> packet)
		Task *HandleLogoutResponseAsync(Memory<unsigned char> *packet);

//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [PacketHandler(0xF3, 0x00)] public Task HandleCharacterListAsync(Memory<byte> packet)
		Task *HandleCharacterListAsync(Memory<unsigned char> *packet);

//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [PacketHandler(0xF3, 0x01)] public Task HandleCreateCharacterResponseAsync(Memory<byte> packet)
		Task *HandleCreateCharacterResponseAsync(Memory<unsigned char> *packet);

//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [PacketHandler(0xF3, 0x02)] public Task HandleDeleteCharacterResponseAsync(Memory<byte> packet)
		Task *HandleDeleteCharacterResponseAsync(Memory<unsigned char> *packet);

//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [PacketHandler(0x0F, PacketRouter.NoSubCode)] public Task HandleWeatherStatusUpdateAsync(Memory<byte> packet)
		Task *HandleWeatherStatusUpdateAsync(Memory<unsigned char> *packet);

//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [PacketHandler(0x0B, PacketRouter.NoSubCode)] public Task HandleMapEventStateAsync(Memory<byte> packet)
		Task *HandleMapEventStateAsync(Memory<unsigned char> *packet);

//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [PacketHandler(0xC0, PacketRouter.NoSubCode)] public Task HandleMessengerInitializationAsync(Memory<byte> packet)
		Task *HandleMessengerInitializationAsync(Memory<unsigned char> *packet);

//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [PacketHandler(0xA0, PacketRouter.NoSubCode)] public Task HandleLegacyQuestStateListAsync(Memory<byte> packet)
		Task *HandleLegacyQuestStateListAsync(Memory<unsigned char> *packet);

//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [PacketHandler(0xF6, 0x1A)] public Task HandleQuestStateListAsync(Memory<byte> packet)
		Task *HandleQuestStateListAsync(Memory<unsigned char> *packet);

		// ────────────────────────── Helpers ────────────────────────────

		/// <summary>
		/// Maps a raw 5-bit class value to the CharacterClassNumber enum.
		/// Update mappings to match your server's definitions.
		/// </summary>
	private:
		CharacterClassNumber *MapClassValueToEnum(int value);

		CharacterClassNumber *DecodeClassFromSourceMainField(unsigned char rawClassValue, int &score, std::wstring &reason);

		CharacterClassNumber *DecodeClassFromAppearance(ReadOnlySpan<unsigned char> *appearance, int &score, std::wstring &reason);

		static bool TryMapRenderedClassToEnum(int renderedClass, CharacterClassNumber *&cls);

		static bool TryMapBaseClassToEnum(int baseClass, CharacterClassNumber *&cls);

		static bool IsLikelySourceMainEquipmentFlags(unsigned char flags);

		static bool IsKnownServerClassValue(int value);
	};
}
