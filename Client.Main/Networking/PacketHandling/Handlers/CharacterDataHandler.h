#pragma once

#include "IGamePacketHandler.h"
#include <string>
#include <iostream>
#include <cmath>
#include <stdexcept>
#include <functional>
#include <optional>
#include "stringhelper.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Networking { class NetworkManager; }

using namespace Microsoft::Extensions::Logging;
using namespace MUnique::OpenMU::Network::Packets;
using namespace MUnique::OpenMU::Network::Packets::ServerToClient;
using namespace Client::Main::Core::Utilities;
using namespace Client::Main::Core::Client;
using namespace Client::Main::Controllers;
using namespace Client::Main::Controls;
using namespace Client::Main::Models;
using namespace Client::Main::Objects;
using namespace Client::Main::Objects::Effects;
using namespace Client::Main::Scenes;
using namespace Client::Main;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Networking::PacketHandling::Handlers
{
	/// <summary>
	/// Handles packets related to character stats, level, status, and skills.
	/// </summary>
	class CharacterDataHandler : public IGamePacketHandler
	{
		// ──────────────────────────── Fields ────────────────────────────
	private:
		ILogger<CharacterDataHandler*> *const _logger;
		CharacterState *const _characterState;
		NetworkManager *const _networkManager;
		const TargetProtocolVersion _targetVersion;
		ElfBuffEffectManager *const _elfBuffEffectManager;

		// ───────────────────────── Constructors ─────────────────────────
	public:
		virtual ~CharacterDataHandler()
		{
			delete _logger;
			delete _characterState;
			delete _networkManager;
			delete _elfBuffEffectManager;
		}

		CharacterDataHandler(ILoggerFactory *loggerFactory, CharacterState *characterState, NetworkManager *networkManager, TargetProtocolVersion targetVersion);

		// ───────────────────────── Packet Handlers ─────────────────────────

//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [PacketHandler(0x07, PacketRouter.NoSubCode)] public Task HandleMagicEffectStatusAsync(Memory<byte> packet)
		Task *HandleMagicEffectStatusAsync(Memory<unsigned char> *packet);

//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [PacketHandler(0x1B, PacketRouter.NoSubCode)] public Task HandleMagicEffectCancelledAsync(Memory<byte> packet)
		Task *HandleMagicEffectCancelledAsync(Memory<unsigned char> *packet);

//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [PacketHandler(0xF3, 0x03)] public Task HandleCharacterInformationAsync(Memory<byte> packet)
		Task *HandleCharacterInformationAsync(Memory<unsigned char> *packet);

//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [PacketHandler(0xF3, 0x04)] public Task HandleRespawnAfterDeathAsync(Memory<byte> packet)
		Task *HandleRespawnAfterDeathAsync(Memory<unsigned char> *packet);

//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [PacketHandler(0x1C, 0x0F)] public Task HandleMapChangedAsync(Memory<byte> packet)
		Task *HandleMapChangedAsync(Memory<unsigned char> *packet);

//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [PacketHandler(0xF3, 0x05)] public Task HandleCharacterLevelUpdateAsync(Memory<byte> packet)
		Task *HandleCharacterLevelUpdateAsync(Memory<unsigned char> *packet);

//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [PacketHandler(0x26, 0xFF)] public Task HandleCurrentHealthShieldAsync(Memory<byte> packet)
		Task *HandleCurrentHealthShieldAsync(Memory<unsigned char> *packet);

//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [PacketHandler(0x26, 0xFE)] public Task HandleMaximumHealthShieldAsync(Memory<byte> packet)
		Task *HandleMaximumHealthShieldAsync(Memory<unsigned char> *packet);

//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [PacketHandler(0x27, 0xFF)] public Task HandleCurrentManaAbilityAsync(Memory<byte> packet)
		Task *HandleCurrentManaAbilityAsync(Memory<unsigned char> *packet);

//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [PacketHandler(0x27, 0xFE)] public Task HandleMaximumManaAbilityAsync(Memory<byte> packet)
		Task *HandleMaximumManaAbilityAsync(Memory<unsigned char> *packet);

	private:
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [PacketHandler(0x16, PacketRouter.NoSubCode)] private Task HandleExperienceGainedAsync(Memory<byte> packet)
		Task *HandleExperienceGainedAsync(Memory<unsigned char> *packet);

//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [PacketHandler(0xF3, 0x08)] private Task HandleHeroStateChangedAsync(Memory<byte> packet)
		Task *HandleHeroStateChangedAsync(Memory<unsigned char> *packet);

	public:
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [PacketHandler(0xF3, 0x06)] public Task HandleCharacterStatIncreaseResponseAsync(Memory<byte> packet)
		Task *HandleCharacterStatIncreaseResponseAsync(Memory<unsigned char> *packet);

//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [PacketHandler(0xF3, 0x11)] public Task HandleSkillListUpdateAsync(Memory<byte> packet)
		Task *HandleSkillListUpdateAsync(Memory<unsigned char> *packet);

	private:
		void ParseSkillAdded(Memory<unsigned char> *packet);

		void ParseSkillRemoved(Memory<unsigned char> *packet);

		void ParseFullSkillList(Memory<unsigned char> *packet, unsigned char count);

	public:
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [PacketHandler(0xF3, 0x32)] public Task HandleBaseStatsExtendedAsync(Memory<byte> packet)
		Task *HandleBaseStatsExtendedAsync(Memory<unsigned char> *packet);

//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [PacketHandler(0xF3, 0x50)] public Task HandleMasterStatsUpdateAsync(Memory<byte> packet)
		Task *HandleMasterStatsUpdateAsync(Memory<unsigned char> *packet);

//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [PacketHandler(0xF3, 0x52)] public Task HandleMasterSkillLevelUpdateAsync(Memory<byte> packet)
		Task *HandleMasterSkillLevelUpdateAsync(Memory<unsigned char> *packet);

//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [PacketHandler(0x19, PacketRouter.NoSubCode)] public Task HandleSkillAnimationAsync(Memory<byte> packet)
		Task *HandleSkillAnimationAsync(Memory<unsigned char> *packet);

//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [PacketHandler(0x1E, PacketRouter.NoSubCode)] public Task HandleAreaSkillAnimationAsync(Memory<byte> packet)
		Task *HandleAreaSkillAnimationAsync(Memory<unsigned char> *packet);

	private:
		void HandleElfBuffVisual(unsigned char effectId, unsigned short playerId, bool isActive);
	};
}
