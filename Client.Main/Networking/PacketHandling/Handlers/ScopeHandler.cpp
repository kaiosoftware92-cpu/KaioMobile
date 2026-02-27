//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "ScopeHandler.h"
#include "../../NetworkManager.h"
#include "../../../MuGame.h"
#include "../../../Controllers/TaskScheduler.h"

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

const std::vector<std::wstring> ScopeHandler::_recentHitPackets = std::vector<std::wstring>(12);
int ScopeHandler::_recentHitPacketIndex = -1;

	std::vector<std::wstring> ScopeHandler::getRecentHitPackets()
	{
		return _recentHitPackets;
	}

	int ScopeHandler::getRecentHitPacketIndex()
	{
		return System::Threading::Volatile::Read(_recentHitPacketIndex);
	}

std::vector<NpcScopeObject*> ScopeHandler::_pendingNpcsMonsters;
std::vector<PlayerScopeObject*> ScopeHandler::_pendingPlayers;
ConcurrentQueue<NpcSpawnRequest> *const ScopeHandler::_npcSpawnQueue = new ConcurrentQueue<NpcSpawnRequest>();
int ScopeHandler::_npcSpawnsInFlight = 0;
ScopeHandler *ScopeHandler::_activeInstance;

	ScopeHandler::ScopeHandler(ILoggerFactory *loggerFactory, ScopeManager *scopeManager, CharacterState *characterState, NetworkManager *networkManager, PartyManager *partyManager, TargetProtocolVersion targetVersion, MuOnlineSettings *settings) : _logger(loggerFactory->CreateLogger<ScopeHandler*>()), _scopeManager(scopeManager), _characterState(characterState), _networkManager(networkManager), _partyManager(partyManager), _targetVersion(targetVersion), _loggerFactory(loggerFactory), _useExtendedWalkFormat(targetVersion >= TargetProtocolVersion::Season6 && ParseClientVersionMajorMinor(settings->getClientVersion()) >= 107), _serverToClientDirMap(std::unordered_map<unsigned char, unsigned char>())
	{
		_activeInstance = this;

		// Determine if server sends ObjectWalkedExtended based on client version.
		// OpenMU uses [MinimumClient(106, 3)] for Extended format (version >= 1.06.3).

		// Build server→client direction map (inverse of the client→server DirectionMap).
		auto clientToServer = networkManager->GetDirectionMap();
		if (clientToServer != nullptr)
		{
			for (auto kvp : *clientToServer)
			{
				_serverToClientDirMap[kvp.Value] = kvp.Key;
			}
		}

		_logger->LogInformation(L"ScopeHandler: UseExtendedWalkFormat={Extended}, ServerToClientDirMap entries={Count}", _useExtendedWalkFormat, _serverToClientDirMap.size());
	}

	int ScopeHandler::ParseClientVersionMajorMinor(const std::wstring &clientVersion)
	{
		if (clientVersion.empty() || clientVersion.length() < 4)
		{
			return 0;
		}

		// Format: "X.YYz" where X=season, YY=episode, z=patch letter
		int season;
		int episode;
		if (int::TryParse(clientVersion.AsSpan(0, 1), season) && int::TryParse(clientVersion.AsSpan(2, 2), episode))
		{
			return season * 100 + episode;
		}

		return 0;
	}

	Client::Main::Models::Direction ScopeHandler::MapServerDirection(unsigned char serverDirection)
	{
		if (serverDirection > 7)
		{
			return Client::Main::Models::Direction::South;
		}

		byte clientDir;
		std::unordered_map<unsigned char, unsigned char>::const_iterator _serverToClientDirMap_iterator = _serverToClientDirMap.find(serverDirection);
		if (_serverToClientDirMap_iterator != _serverToClientDirMap.end())
		{
			clientDir = _serverToClientDirMap_iterator->second;
			return static_cast<Client::Main::Models::Direction>(clientDir);
		}
		else
		{
			clientDir = _serverToClientDirMap_iterator->second;
		}

		return static_cast<Client::Main::Models::Direction>(serverDirection);
	}

	void ScopeHandler::RecordHitPacket(ReadOnlySpan<unsigned char> *packetSpan)
	{
		try
		{
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to 'ToString':
			auto hex = BitConverter::ToString(packetSpan->ToArray())->Replace(L"-", L" ");
			auto entry = StringHelper::formatSimple(L"Len={0} Data={1}", packetSpan->Length, hex);
			auto index = Interlocked::Increment(_recentHitPacketIndex);
			_recentHitPackets[index % _recentHitPackets.size()] = entry;
		}
		catch (...)
		{
			// Diagnostic helper should never throw into caller.
		}
	}

	std::vector<PlayerScopeObject*> ScopeHandler::TakePendingPlayers()
	{
		{
			std::scoped_lock<std::mutex> lock(_pendingPlayers);
			auto copy = _pendingPlayers.ToList();
			_pendingPlayers.clear();
			return copy;
		}
	}

	std::vector<NpcScopeObject*> ScopeHandler::TakePendingNpcsMonsters()
	{
		{
			std::scoped_lock<std::mutex> lock(_pendingNpcsMonsters);
			auto copy = _pendingNpcsMonsters.ToList();
			_pendingNpcsMonsters.clear();
			return copy;
		}
	}

	Task *ScopeHandler::HandleAddCharacterToScopeAsync(Memory<unsigned char> *packet)
	{
		try
		{
			ParseAndAddCharactersToScope(packet);
		}
		catch (const std::runtime_error &ex)
		{
			_logger->LogError(ex, L"Error processing AddCharactersToScope (0x12).");
		}
		return Task::CompletedTask;
	}

	void ScopeHandler::ParseAndAddCharactersToScope(Memory<unsigned char> *packet)
	{
		auto scope = new AddCharactersToScopeRef(packet->Span);

		for (int i = 0; i < scope->CharacterCount; i++)
		{
			auto c = scope[i];
			unsigned short raw = c->Id;
			unsigned short masked = static_cast<unsigned short>(raw & 0x7FFF);
			auto cls = ClassFromAppearance(c->Appearance);

			// Capture any active effects from the packet
			if (c->EffectCount > 0)
			{
				for (int e = 0; e < c->EffectCount; e++)
				{
					unsigned char effectId = c[e].Id;
					_characterState->ActivateBuff(effectId, raw);
					ElfBuffEffectManager::getInstance() == nullptr ? nullptr : ElfBuffEffectManager::getInstance()->HandleBuff(effectId, raw, true);
				}
			}

			// Always update the manager, even for the local player
			_scopeManager->AddOrUpdatePlayerInScope(masked, raw, c->CurrentPositionX, c->CurrentPositionY, c->Name);

			// Spawn remote players immediately if the world is ready,
			// otherwise buffer for later
			WalkableWorldControl *w = dynamic_cast<WalkableWorldControl*>(MuGame::getInstance()->getActiveScene()->World);
			if (MuGame::getInstance()->getActiveScene() == nullptr ? nullptr : w != nullptr && w->Status == GameControlStatus::Ready)
			{
				if (masked != _characterState->getId()) // Don't spawn self as a remote player
				{
					SpawnRemotePlayerIntoWorld(w, masked, raw, c->CurrentPositionX, c->CurrentPositionY, c->Name, cls, c->Appearance->ToArray());
				}
			}
			else if (masked != _characterState->getId())
			{
				{
					std::scoped_lock<std::mutex> lock(_pendingPlayers);
					if (!_pendingPlayers.Any([&] (std::any p)
					{
					delete scope;
						return p->Id == masked;
					}))
					{

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
