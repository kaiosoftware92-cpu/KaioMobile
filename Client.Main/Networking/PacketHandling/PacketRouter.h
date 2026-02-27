#pragma once

#include <string>
#include <unordered_map>
#include <vector>
#include <cmath>
#include <stdexcept>
#include <functional>
#include "stringhelper.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Networking { class NetworkManager; }

// File: Client/Main/Networking/PacketHandling/PacketRouter.cs
using namespace Microsoft::Extensions::Logging;
using namespace MUnique::OpenMU::Network::Packets::ServerToClient;
using namespace MUnique::OpenMU::Network::Packets::ConnectServer;
using namespace Client::Main::Configuration; // For MuOnlineSettings
using namespace Client::Main::Core::Utilities; // For PacketHandlerAttribute, SubCodeHolder
using namespace Client::Main::Networking::Services; // For CharacterService, LoginService
using namespace Client::Main::Networking::PacketHandling::Handlers;
using namespace Client::Main::Core::Client;

namespace Client::Main::Networking::PacketHandling
{
	/// <summary>
	/// Routes incoming network packets to the appropriate handlers
	/// for Connect Server or Game Server connections.
	/// </summary>
	class PacketRouter
	{
	private:
		TargetProtocolVersion TargetVersion = static_cast<TargetProtocolVersion>(0);

		// ──────────────────────────── Constants ────────────────────────────
	public:
		static constexpr unsigned char NoSubCode = 0xFF;

		// ──────────────────────────── Fields ────────────────────────────
	private:
		ILogger<PacketRouter*> *const _logger;
		NetworkManager *const _networkManager;
		MuOnlineSettings *const _settings;

		CharacterDataHandler *const _characterDataHandler;
		InventoryHandler *const _inventoryHandler;
		ScopeHandler *const _scopeHandler;
		ChatMessageHandler *const _chatMessageHandler;
		ConnectServerHandler *const _connectServerHandler;
		MiscGamePacketHandler *const _miscGamePacketHandler;
		LegacyQuestHandler *const _legacyQuestHandler;
		PartyHandler *const _partyHandler;
		ShopHandler *const _shopHandler;
		TradeHandler *const _tradeHandler;
		BloodCastleHandler *const _bloodCastleHandler;

//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private readonly Dictionary<(byte MainCode, byte SubCode), System.Func<Memory<byte>, Task>> _packetHandlers = new();
		std::unordered_map<(unsigned char MainCode, unsigned char SubCode)*, std::function<Task*(Memory<unsigned char>*)>*> _packetHandlers = std::unordered_map<(unsigned char MainCode, unsigned char SubCode)*, std::function<Task*(Memory<unsigned char>*)>*>();

		bool _isConnectServerRouting = false;

		// ───────────────────────── Properties ─────────────────────────
	public:
		virtual ~PacketRouter()
		{
			delete _logger;
			delete _networkManager;
			delete _settings;
			delete _characterDataHandler;
			delete _inventoryHandler;
			delete _scopeHandler;
			delete _chatMessageHandler;
			delete _connectServerHandler;
			delete _miscGamePacketHandler;
			delete _legacyQuestHandler;
			delete _partyHandler;
			delete _shopHandler;
			delete _tradeHandler;
			delete _bloodCastleHandler;
		}

		TargetProtocolVersion getTargetVersion() const;

		// ───────────────────────── Constructors ─────────────────────────
		PacketRouter(ILoggerFactory *loggerFactory, CharacterService *characterService, LoginService *loginService, TargetProtocolVersion targetVersion, NetworkManager *networkManager, CharacterState *characterState, ScopeManager *scopeManager, PartyManager *partyManager, MuOnlineSettings *settings);

		// ─────────────────────── Routing Mode ────────────────────────

		/// <summary>
		/// Switches between Connect Server and Game Server packet routing.
		/// </summary>
		void SetRoutingMode(bool isConnectServer);

		// ─────────────────────── Public API ─────────────────────────

		/// <summary>
		/// Routes an incoming packet based on current routing mode.
		/// </summary>
		Task *RoutePacketAsync(ReadOnlySequence<unsigned char> *sequence);

		/// <summary>
		/// Handles disconnection events.
		/// </summary>
		Task *OnDisconnected();

		// ───────────────────────── Routing ────────────────────────────

	private:
		Task *RouteGameServerPacketAsync(Memory<unsigned char> *packet);

		Task *RouteConnectServerPacketAsync(Memory<unsigned char> *packet);

		// ───────────────────────── Dispatch ───────────────────────────

		Task *DispatchPacketInternalAsync(Memory<unsigned char> *packet, unsigned char code, unsigned char subCode, unsigned char headerType);

		bool ShouldSkipPacket(unsigned char code);

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: private async Task ExecuteHandlerAsync(System.Func<Memory<byte>, Task> handler, Memory<byte> packet, byte code, byte subCode)
		Task *ExecuteHandlerAsync(std::function<Task*(Memory<unsigned char>*)> handler, Memory<unsigned char> *packet, unsigned char code, unsigned char subCode);

		// ─────────────────── Registration ───────────────────────────

		void RegisterAttributeBasedHandlers();

		void RegisterConnectServerHandlers();

		// ───────────────────────── Header Parsing ───────────────────────

		bool TryParseGameServerHeader(ReadOnlySpan<unsigned char> *span, unsigned char &headerType, unsigned char &code, unsigned char &subCode);

		bool TryParseConnectServerHeader(ReadOnlySpan<unsigned char> *span, unsigned char &headerType, unsigned char &code, unsigned char &subCode);

		// ────────────────────────── Logging ────────────────────────────

		void LogUnhandled(unsigned char code, unsigned char subCode);
	};
}
