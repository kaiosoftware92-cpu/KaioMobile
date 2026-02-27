//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "CharacterDataHandler.h"
#include "../../NetworkManager.h"
#include "../../../MuGame.h"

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

	CharacterDataHandler::CharacterDataHandler(ILoggerFactory *loggerFactory, CharacterState *characterState, NetworkManager *networkManager, TargetProtocolVersion targetVersion) : _logger(loggerFactory->CreateLogger<CharacterDataHandler*>()), _characterState(characterState), _networkManager(networkManager), _targetVersion(targetVersion), _elfBuffEffectManager(new ElfBuffEffectManager())
	{
	}

	Task *CharacterDataHandler::HandleMagicEffectStatusAsync(Memory<unsigned char> *packet)
	{
		try
		{
			auto effectPacket = new MagicEffectStatus(packet);
			unsigned char effectId = effectPacket->EffectId;
			unsigned short playerId = effectPacket->PlayerId;
			bool isActive = effectPacket->IsActive;

			_logger->LogDebug(L"MagicEffectStatus received: Effect ID: {EffectId}, Player ID: {PlayerId}, Active: {IsActive}", effectId, playerId, isActive);

			// Update character state
			if (isActive)
			{
				_characterState->ActivateBuff(effectId, playerId);

				// Special message for Elf Soldier buff (ID 3 - NPC Helper buff) - only for local player
				if (effectId == 3 && (playerId & 0x7FFF) == (_characterState->getId() & 0x7FFF))
				{
					MuGame::ScheduleOnMainThread([&] ()
					{
						auto gameScene = MuGame::getInstance() == nullptr ? nullptr : dynamic_cast<Scenes::GameScene*>(MuGame::getInstance()->getActiveScene());
						if (gameScene != nullptr)
						{
							gameScene->getChatLog() == nullptr ? nullptr : gameScene->getChatLog()->AddMessage(L"System", L"You received a buff from Elf Soldier that enhances attack and defense!", Models::MessageType::Info);
						}
					});
				}
			}
			else
			{
				_characterState->DeactivateBuff(effectId, playerId);
			}

			HandleElfBuffVisual(effectId, playerId, isActive);

			delete effectPacket;
			return Task::CompletedTask;
		}
		catch (const std::runtime_error &ex)
		{
			_logger->LogError(ex, L"Error processing MagicEffectStatus packet.");
			return Task::CompletedTask;
		}
	}

	Task *CharacterDataHandler::HandleMagicEffectCancelledAsync(Memory<unsigned char> *packet)
	{
		try
		{
			auto effectPacket = new MagicEffectCancelled(packet);
			unsigned short skillId = effectPacket->SkillId;
			unsigned short targetId = effectPacket->TargetId;

			_logger->LogDebug(L"MagicEffectCancelled received: Skill ID: {SkillId}, Target ID: {TargetId}", skillId, targetId);

			// Map skill ID to effect ID and deactivate
			// For now, we'll use the lower byte of skill ID as effect ID
			// This mapping may need to be adjusted based on actual game data
			unsigned char effectId = static_cast<unsigned char>(skillId & 0xFF);
			_characterState->DeactivateBuff(effectId, targetId);
			HandleElfBuffVisual(effectId, targetId, false);

			delete effectPacket;
			return Task::CompletedTask;
		}
		catch (const std::runtime_error &ex)
		{
			_logger->LogError(ex, L"Error processing MagicEffectCancelled packet.");
			return Task::CompletedTask;
		}
	}

	Task *CharacterDataHandler::HandleCharacterInformationAsync(Memory<unsigned char> *packet)
	{
		try
		{
			unsigned short mapId = 0;
			unsigned char x = 0, y = 0;
			unsigned long long currentExp = 0, nextExp = 1;
			unsigned short level = 1, levelUpPoints = 0;
			unsigned int initialHp = 0, maxHp = 1;
			unsigned int initialSd = 0, maxSd = 0;
			unsigned int initialMana = 0, maxMana = 1;
			unsigned int initialAbility = 0, maxAbility = 0;
			unsigned short str = 0, agi = 0, vit = 0, ene = 0, cmd = 0;
			unsigned short attackSpeed = 0, magicSpeed = 0, maxAttackSpeed = 0;
			unsigned char inventoryExpansion = 0;
			CharacterStatus *status = CharacterStatus::Normal;
			CharacterHeroState *heroState = CharacterHeroState::Normal;
			unsigned int money = 0;
			unsigned char direction = 0; // Default direction

			// Parse according to protocol version
			switch (_targetVersion)
			{
				case TargetProtocolVersion::Season6:
					if (packet->Length >= CharacterInformationExtended->Length)
					{
						auto info = new CharacterInformationExtended(packet);
						mapId = info->MapId;
						x = info->X;
						y = info->Y;
						currentExp = info->CurrentExperience;
						nextExp = info->ExperienceForNextLevel;
						levelUpPoints = info->LevelUpPoints;
						str = info->Strength;
						agi = info->Agility;
						vit = info->Vitality;
						ene = info->Energy;
						cmd = info->Leadership;
						initialHp = info->CurrentHealth;
						maxHp = info->MaximumHealth;
						initialSd = info->CurrentShield;
						maxSd = info->MaximumShield;
						initialMana = info->CurrentMana;
						maxMana = info->MaximumMana;
						initialAbility = info->CurrentAbility;
						maxAbility = info->MaximumAbility;
						attackSpeed = info->AttackSpeed;
						magicSpeed = info->MagicSpeed;
						maxAttackSpeed = info->MaximumAttackSpeed;
						money = info->Money;
						heroState = info->HeroState;
						status = info->Status;
						inventoryExpansion = info->InventoryExtensions;
						// Note: CharacterInformationExtended (S6) does not have a direction field. Client might get it from MapChange or default.

//C# TO C++ CONVERTER TODO TASK: A 'delete info' statement was not added since info was assigned to an outer scope variable. Handle memory management manually.
					}
					else if (packet->Length >= CharacterInformation->Length)
					{

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
