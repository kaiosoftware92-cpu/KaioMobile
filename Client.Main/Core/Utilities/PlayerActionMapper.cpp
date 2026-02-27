#include "PlayerActionMapper.h"
#include "../../Models/ServerPlayerActionType.h"

using namespace Client::Main::Models;
using namespace Client::Main::Objects::Player;
using namespace MUnique::OpenMU::Network::Packets;

namespace Client::Main::Core::Utilities
{

	std::wstring PlayerActionMapper::GetActionName(PlayerAction action)
	{
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to 'ToString':
		return System::Enum::IsDefined(typeof(PlayerAction), action) ? action.ToString() : StringHelper::formatSimple(L"Unknown Action ({0})", static_cast<int>(action));
	}

	std::wstring PlayerActionMapper::GetActionName(int actionIndex)
	{
		return GetActionName(static_cast<PlayerAction>(actionIndex));
	}

std::unordered_map<PlayerAction, ServerPlayerActionType> PlayerActionMapper::ClientToServerMap;

	PlayerActionMapper::StaticConstructor::StaticConstructor()
	{
		ClientToServerMap = std::unordered_map<PlayerAction, ServerPlayerActionType>();
        
		for (auto kvp : ServerToClientMap)
		{
			if (ClientToServerMap.find(kvp->Value) == ClientToServerMap.end())
			{
				ClientToServerMap.emplace(kvp->Value, kvp->Key);
			}
		}
        
		auto attackAnims = std::vector<Client::Main::Models::PlayerAction> {PlayerAction::PlayerAttackFist, PlayerAction::PlayerAttackSwordRight1, PlayerAction::PlayerAttackSwordRight2, PlayerAction::PlayerAttackSwordLeft1, PlayerAction::PlayerAttackSwordLeft2, PlayerAction::PlayerAttackTwoHandSword1, PlayerAction::PlayerAttackTwoHandSword2, PlayerAction::PlayerAttackTwoHandSword3, PlayerAction::PlayerAttackSpear1, PlayerAction::PlayerAttackScythe1, PlayerAction::PlayerAttackScythe2, PlayerAction::PlayerAttackScythe3, PlayerAction::PlayerAttackBow, PlayerAction::PlayerAttackCrossbow, PlayerAction::PlayerAttackFlyBow, PlayerAction::PlayerAttackFlyCrossbow, PlayerAction::PlayerSkillHand1};
        
		for (auto a : attackAnims)
		{
			ClientToServerMap[a] = ServerPlayerActionType::Attack1;
		}
	}

PlayerActionMapper::StaticConstructor PlayerActionMapper::staticConstructor;

	PlayerAction PlayerActionMapper::GetClientAction(unsigned char serverActionId, CharacterClassNumber *characterClass)
	{
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
		if (!System::Enum::IsDefined(typeof(ServerPlayerActionType), serverActionId))
		{
			return PlayerAction::PlayerStopMale;
		}

		auto serverAction = static_cast<ServerPlayerActionType>(serverActionId);

		if (serverAction == ServerPlayerActionType::Attack1 || serverAction == ServerPlayerActionType::Attack2)
		{
			return GetAttackAnimationForClass(characterClass);
		}

		// —— emotes / idle / damage / ... ——
		std::any baseClientAction;
		if (ServerToClientMap::TryGetValue(serverAction, baseClientAction))
		{
			if (IsCharacterFemale(characterClass))
			{
				if (baseClientAction == PlayerAction::PlayerSit1)
				{
					return PlayerAction::PlayerSitFemale1;
				}

				if (baseClientAction == PlayerAction::PlayerHealing1)
				{
					return PlayerAction::PlayerHealingFemale1;
				}

				if (baseClientAction == PlayerAction::PlayerPoseMale1)
				{
					return PlayerAction::PlayerPoseMale1;
				}

				bool noFemaleRange = baseClientAction >= PlayerAction::PlayerRespect1 && baseClientAction <= PlayerAction::PlayerRush1;

				if (noFemaleRange && !(baseClientAction >= PlayerAction::PlayerScissors && baseClientAction <= PlayerAction::PlayerPaper) && baseClientAction != PlayerAction::PlayerHustle && baseClientAction != PlayerAction::PlayerProvocation && baseClientAction != PlayerAction::PlayerLookAround && baseClientAction != PlayerAction::PlayerCheers)
				{
					return baseClientAction;
				}

				PlayerAction femaleCandidate = baseClientAction + 1;
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
				if (System::Enum::IsDefined(typeof(PlayerAction), femaleCandidate))
				{
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
					std::wstring maleName = System::Enum::GetName(typeof(PlayerAction), baseClientAction);
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
					std::wstring femaleName = System::Enum::GetName(typeof(PlayerAction), femaleCandidate);

					if (femaleName == maleName + L"Female1" || (baseClientAction == PlayerAction::PlayerStopMale && femaleCandidate == PlayerAction::PlayerStopFemale) || (baseClientAction == PlayerAction::PlayerWalkMale && femaleCandidate == PlayerAction::PlayerWalkFemale))
					{
						return femaleCandidate;
					}
				}
			}

			return baseClientAction;
		}

		return PlayerAction::PlayerStopMale;
	}

	ServerPlayerActionType PlayerActionMapper::GetServerActionType(PlayerAction clientAction, CharacterClassNumber *characterClass)
	{
		PlayerAction baseMaleAction = clientAction;

		if (IsCharacterFemale(characterClass))
		{
			if (clientAction == PlayerAction::PlayerSitFemale1)
			{
				baseMaleAction = PlayerAction::PlayerSit1;
			}
			else if (clientAction == PlayerAction::PlayerHealingFemale1)
			{
				baseMaleAction = PlayerAction::PlayerHealing1;
			}
			else
			{
				PlayerAction potentialMale = clientAction - 1;
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
				if (System::Enum::IsDefined(typeof(PlayerAction), potentialMale))
				{
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
					std::wstring maleName = System::Enum::GetName(typeof(PlayerAction), potentialMale);
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
					std::wstring femaleName = System::Enum::GetName(typeof(PlayerAction), clientAction);

					if (femaleName == maleName + L"Female1" || (potentialMale == PlayerAction::PlayerStopMale && clientAction == PlayerAction::PlayerStopFemale) || (potentialMale == PlayerAction::PlayerWalkMale && clientAction == PlayerAction::PlayerWalkFemale))
					{
						baseMaleAction = potentialMale;
					}
				}
			}
		}

		TValue serverAction;
		std::unordered_map<PlayerAction, ServerPlayerActionType>::const_iterator ClientToServerMap_iterator = ClientToServerMap.find(baseMaleAction);
		if (ClientToServerMap_iterator != ClientToServerMap.end())
		{
			serverAction = ClientToServerMap_iterator->second;
			return serverAction;
		}
		else
		{
			serverAction = ClientToServerMap_iterator->second;
		}

		return static_cast<Client::Main::Models::ServerPlayerActionType>(0);
	}

	PlayerAction PlayerActionMapper::GetAttackAnimationForClass(CharacterClassNumber *cls)
	{
	//C# TO C++ CONVERTER TODO TASK: 'switch expressions' are not converted by C# to C++ Converter:
	//			return GetWeaponTypeForClass(cls) switch
	//			{
	//				WeaponType.Sword => PlayerAction.PlayerAttackSwordRight1,
	//				WeaponType.TwoHandSword => PlayerAction.PlayerAttackTwoHandSword1,
	//				WeaponType.Spear => PlayerAction.PlayerAttackSpear1,
	//				WeaponType.Bow => PlayerAction.PlayerAttackBow,
	//				WeaponType.Crossbow => PlayerAction.PlayerAttackCrossbow,
	//				WeaponType.Staff => PlayerAction.PlayerSkillHand1,
	//				// WeaponType.Scepter => PlayerAction.PlayerAttackStrike, //TODO:
	//				WeaponType.Scythe => PlayerAction.PlayerAttackScythe1,
	//				// WeaponType.Book => PlayerAction.PlayerSkillSummon, //TODO:
	//				WeaponType.Fist or _ => PlayerAction.PlayerAttackFist
	//			};
	}
