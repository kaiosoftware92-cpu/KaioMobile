#pragma once

//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "IGamePacketHandler.h"
#include "../../../Models/Direction.h"
#include <string>
#include <unordered_map>
#include <vector>
#include <cmath>
#include <limits>
#include <stdexcept>
#include <functional>
#include <optional>
#include <mutex>
#include "stringhelper.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Networking { class NetworkManager; }
namespace Client::Main::Networking::PacketHandling::Handlers { class NpcSpawnRequest; }

using namespace Microsoft::Extensions::Logging;
using namespace MUnique::OpenMU::Network::Packets::ServerToClient;
using namespace Client::Main::Core::Utilities;
using namespace Client::Main::Core::Models;
using namespace MUnique::OpenMU::Network::Packets;
using namespace Client::Main::Controls;
using namespace Microsoft::Xna::Framework;
using namespace Client::Main::Models;
using namespace Client::Main::Objects;
using namespace Client::Main::Objects::Player;
using namespace Client::Main::Objects::Effects;
using namespace Client::Main::Core::Client;
using namespace Client::Main::Configuration;
using namespace Client::Main::Scenes;
using namespace Client::Main::Controllers;
using namespace Client::Data::ATT;

namespace Client::Main::Networking::PacketHandling::Handlers
{
	/// <summary>
	/// Handles packets related to objects entering or leaving scope, moving, and dying.
	/// </summary>
	class ScopeHandler : public IGamePacketHandler
	{
	private:
		static const std::vector<std::wstring> _recentHitPackets;
		static int _recentHitPacketIndex;

	public:
		virtual ~ScopeHandler()
		{
			delete _logger;
			delete _scopeManager;
			delete _characterState;
			delete _networkManager;
			delete _partyManager;
			delete _loggerFactory;
		}

		static std::vector<std::wstring> getRecentHitPackets();
		static int getRecentHitPacketIndex();

		// ─────────────────────────── Fields ───────────────────────────
	private:
		ILogger<ScopeHandler*> *const _logger;
		ScopeManager *const _scopeManager;
		CharacterState *const _characterState;
		NetworkManager *const _networkManager;
		PartyManager *const _partyManager;
		const TargetProtocolVersion _targetVersion;
		ILoggerFactory *const _loggerFactory;
		const bool _useExtendedWalkFormat;
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private readonly Dictionary<byte, byte> _serverToClientDirMap;
		std::unordered_map<unsigned char, unsigned char> _serverToClientDirMap;

//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private static readonly List<NpcScopeObject> _pendingNpcsMonsters = new List<NpcScopeObject>();
		static std::vector<NpcScopeObject*> _pendingNpcsMonsters;
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private static readonly List<PlayerScopeObject> _pendingPlayers = new List<PlayerScopeObject>();
		static std::vector<PlayerScopeObject*> _pendingPlayers;
		static ConcurrentQueue<NpcSpawnRequest> *const _npcSpawnQueue;
		static int _npcSpawnsInFlight;
		static constexpr int MaxNpcSpawnsPerFrame = 8;
		static constexpr int MaxConcurrentNpcSpawns = 8;
		static ScopeHandler *_activeInstance;

		// ─────────────────────── Constructors ────────────────────────
	public:
		ScopeHandler(ILoggerFactory *loggerFactory, ScopeManager *scopeManager, CharacterState *characterState, NetworkManager *networkManager, PartyManager *partyManager, TargetProtocolVersion targetVersion, MuOnlineSettings *settings);

		/// <summary>
		/// Parses "X.YYz" client version string to major*100+minor (e.g. "2.04d" → 204, "1.04d" → 104).
		/// </summary>
	private:
		static int ParseClientVersionMajorMinor(const std::wstring &clientVersion);

		/// <summary>
		/// Maps a server direction byte (0-7) to the client Direction enum using the inverse direction map.
		/// </summary>
		Client::Main::Models::Direction MapServerDirection(unsigned char serverDirection);

		static void RecordHitPacket(ReadOnlySpan<unsigned char> *packetSpan);

		// ───────────────────── Internal API ────────────────────────
		/// <summary>
		/// Retrieves and clears pending player spawns.
		/// </summary>
	public:
		static std::vector<PlayerScopeObject*> TakePendingPlayers();

		/// <summary>
		/// Retrieves and clears pending NPC and monster spawns.
		/// </summary>
		static std::vector<NpcScopeObject*> TakePendingNpcsMonsters();

		// ───────────────────── Packet Handlers ──────────────────────

//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [PacketHandler(0x12, PacketRouter.NoSubCode)] public Task HandleAddCharacterToScopeAsync(Memory<byte> packet)
		Task *HandleAddCharacterToScopeAsync(Memory<unsigned char> *packet);

	private:
		void ParseAndAddCharactersToScope(Memory<unsigned char> *packet);

		static CharacterClassNumber *ClassFromAppearance(ReadOnlySpan<unsigned char> *app);

		void SpawnRemotePlayerIntoWorld(WalkableWorldControl *world, unsigned short maskedId, unsigned short rawId, unsigned char x, unsigned char y, const std::wstring &name, CharacterClassNumber *cls, ReadOnlyMemory<unsigned char> *appearanceData);

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: private async Task ProcessPlayerSpawnAsync(WalkableWorldControl world, ushort maskedId, ushort rawId, byte x, byte y, string name, CharacterClassNumber cls, ReadOnlyMemory<byte> appearanceData)
		Task *ProcessPlayerSpawnAsync(WalkableWorldControl *world, unsigned short maskedId, unsigned short rawId, unsigned char x, unsigned char y, const std::wstring &name, CharacterClassNumber *cls, ReadOnlyMemory<unsigned char> *appearanceData);

	public:
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [PacketHandler(0x13, PacketRouter.NoSubCode)] public Task HandleAddNpcToScopeAsync(Memory<byte> packet)
		Task *HandleAddNpcToScopeAsync(Memory<unsigned char> *packet);

//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [PacketHandler(0x16, PacketRouter.NoSubCode)] public Task HandleAddMonstersToScopeAsync(Memory<byte> packet)
		Task *HandleAddMonstersToScopeAsync(Memory<unsigned char> *packet);

	private:
		void ParseAndQueueNpcSpawns(std::vector<unsigned char> &packetData);

	public:
		static void PumpNpcSpawnQueue(WalkableWorldControl *world, int maxPerFrame = MaxNpcSpawnsPerFrame);

	private:
		void StartNpcSpawn(NpcSpawnRequest request);

		Task *ProcessNpcSpawnAsync(NpcSpawnRequest request);

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: private async Task ProcessNpcSpawnAsync(ushort maskedId, ushort rawId, byte x, byte y, byte direction, ushort type, string name)
		Task *ProcessNpcSpawnAsync(unsigned short maskedId, unsigned short rawId, unsigned char x, unsigned char y, unsigned char direction, unsigned short type, const std::wstring &name);

	private:
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to the C# readonly struct:
//ORIGINAL LINE: private readonly struct NpcSpawnRequest
		class NpcSpawnRequest
		{
		private:
			unsigned short MaskedId = 0;
			unsigned short RawId = 0;
			unsigned char X = 0;
			unsigned char Y = 0;
			unsigned char Direction = 0;
			unsigned short Type = 0;
			std::wstring Name;
			unsigned short MapId = 0;

		public:
			NpcSpawnRequest(unsigned short maskedId, unsigned short rawId, unsigned char x, unsigned char y, unsigned char direction, unsigned short type, const std::wstring &name, unsigned short mapId);

			unsigned short getMaskedId() const;
			unsigned short getRawId() const;
			unsigned char getX() const;
			unsigned char getY() const;

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
