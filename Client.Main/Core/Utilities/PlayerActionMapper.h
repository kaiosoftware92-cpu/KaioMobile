#pragma once

#include <string>
#include <unordered_map>
#include <vector>
#include "stringhelper.h"

using namespace Client::Main::Models; // PlayerAction, ServerPlayerActionType, WeaponType
using namespace Client::Main::Objects::Player;
using namespace MUnique::OpenMU::Network::Packets; // CharacterClassNumber

namespace Client::Main::Core::Utilities
{
	class PlayerActionMapper final
	{

	public:
		static std::wstring GetActionName(PlayerAction action);

		static std::wstring GetActionName(int actionIndex);


//		#region ------------------------------------------ Server → Client map
	private:
		static readonly std::unordered_map<ServerPlayerActionType, PlayerAction> ServerToClientMap = new()
		{
			{
				ServerPlayerActionType::Attack1, PlayerAction::PlayerAttackFist
			}
		   ,
		   {
				ServerPlayerActionType::Attack2, PlayerAction::PlayerAttackFist
		   }
		   ,

		   {
				ServerPlayerActionType::Stand1, PlayerAction::PlayerStopMale
		   }
		   ,
		   {
				ServerPlayerActionType::Stand2, PlayerAction::PlayerStopMale
		   }
		   ,
		   {
				ServerPlayerActionType::Move1, PlayerAction::PlayerWalkMale
		   }
		   ,
		   {
				ServerPlayerActionType::Move2, PlayerAction::PlayerWalkMale
		   }
		   ,
		   {
				ServerPlayerActionType::Damage1, PlayerAction::PlayerShock
		   }
		   ,
		   {
				ServerPlayerActionType::Die1, PlayerAction::PlayerDie1
		   }
		   ,

		   {
				ServerPlayerActionType::Sit, PlayerAction::PlayerSit1
		   }
		   ,
		   {
				ServerPlayerActionType::Healing, PlayerAction::PlayerHealing1
		   }
		   ,
		   {
				ServerPlayerActionType::Pose, PlayerAction::PlayerPoseMale1
		   }
		   ,

		   {
				ServerPlayerActionType::Greeting, PlayerAction::PlayerGreeting1
		   }
		   ,
		   {
				ServerPlayerActionType::Goodbye, PlayerAction::PlayerGoodbye1
		   }
		   ,
		   {
				ServerPlayerActionType::Clap, PlayerAction::PlayerClap1
		   }
		   ,
		   {
				ServerPlayerActionType::Gesture, PlayerAction::PlayerGesture1
		   }
		   ,
		   {
				ServerPlayerActionType::Direction, PlayerAction::PlayerDirection1
		   }
		   ,
		   {
				ServerPlayerActionType::Unknown, PlayerAction::PlayerUnknown1
		   }
		   ,
		   {
				ServerPlayerActionType::Cry, PlayerAction::PlayerCry1
		   }
		   ,
		   {
				ServerPlayerActionType::Cheer, PlayerAction::PlayerCheer1
		   }
		   ,
		   {
				ServerPlayerActionType::Awkward, PlayerAction::PlayerAwkward1
		   }
		   ,
		   {
				ServerPlayerActionType::See, PlayerAction::PlayerSee1
		   }
		   ,
		   {
				ServerPlayerActionType::Win, PlayerAction::PlayerWin1
		   }
		   ,
		   {
				ServerPlayerActionType::Smile, PlayerAction::PlayerSmile1
		   }
		   ,
		   {
				ServerPlayerActionType::Sleep, PlayerAction::PlayerSleep1
		   }
		   ,
		   {
				ServerPlayerActionType::Cold, PlayerAction::PlayerCold1
		   }
		   ,
		   {
				ServerPlayerActionType::Again, PlayerAction::PlayerAgain1
		   }
		   ,
		   {
				ServerPlayerActionType::Respect, PlayerAction::PlayerRespect1
		   }
		   ,
		   {
				ServerPlayerActionType::Salute, PlayerAction::PlayerSalute1
		   }
		   ,
		   {
				ServerPlayerActionType::Rush, PlayerAction::PlayerRush1
		   }
		   ,
		   {
				ServerPlayerActionType::Scissors, PlayerAction::PlayerScissors
		   }
		   ,
		   {
				ServerPlayerActionType::Rock, PlayerAction::PlayerRock
		   }
		   ,
		   {
				ServerPlayerActionType::Paper, PlayerAction::PlayerPaper
		   }
		   ,
		   {
				ServerPlayerActionType::Hustle, PlayerAction::PlayerHustle
		   }
		   ,
		   {
				ServerPlayerActionType::Provocation, PlayerAction::PlayerProvocation
		   }
		   ,
		   {
				ServerPlayerActionType::LookAround, PlayerAction::PlayerLookAround
		   }
		   ,
		   {
				ServerPlayerActionType::Cheers, PlayerAction::PlayerCheers
		   }
		   ,

		   {
			// —— transform rings ————————————————————————
				ServerPlayerActionType::Jack1, PlayerAction::PlayerJack1
		   }
		   ,
		   {
				ServerPlayerActionType::Jack2, PlayerAction::PlayerJack2
		   }
		   ,

		   {
				ServerPlayerActionType::Santa1_1, PlayerAction::PlayerSanta1
		   }
		   ,
		   {
				ServerPlayerActionType::Santa1_2, PlayerAction::PlayerSanta1
		   }
		   ,
		   {
				ServerPlayerActionType::Santa1_3, PlayerAction::PlayerSanta1
		   }
		   ,
		   {
				ServerPlayerActionType::Santa2_1, PlayerAction::PlayerSanta2
		   }
		   ,
		   {
				ServerPlayerActionType::Santa2_2, PlayerAction::PlayerSanta2
		   }
		   ,
		   {
				ServerPlayerActionType::Santa2_3, PlayerAction::PlayerSanta2 }
		   }
//		#endregion

//		#region ------------------------------------------ Client → Server map
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private static readonly Dictionary<PlayerAction, ServerPlayerActionType> ClientToServerMap;
		static std::unordered_map<PlayerAction, ServerPlayerActionType> ClientToServerMap;

	private:
		class StaticConstructor
		{
		public:
			StaticConstructor();
		};

	private:
		static PlayerActionMapper::StaticConstructor staticConstructor;

//		#endregion

//		#region --------------------------------------------------- helpers
//C# TO C++ CONVERTER TODO TASK: 'switch expressions' are not converted by C# to C++ Converter:
//		public static bool IsCharacterFemale(CharacterClassNumber cls) => cls switch
//		{
//			CharacterClassNumber.FairyElf or
//			CharacterClassNumber.MuseElf or
//			CharacterClassNumber.HighElf or
//			CharacterClassNumber.Summoner or
//			CharacterClassNumber.BloodySummoner or
//			CharacterClassNumber.DimensionMaster => true,
//			_ => false
//		};
//		#endregion

//		#region --------------------------------------------- main → client
	public:
		static PlayerAction GetClientAction(unsigned char serverActionId, CharacterClassNumber *characterClass);
//		#endregion

//		#region --------------------------------------------- main → server
		static ServerPlayerActionType GetServerActionType(PlayerAction clientAction, CharacterClassNumber *characterClass);
//		#endregion

//		#region ------------------------------------ attack-animation logic
	private:
		static PlayerAction GetAttackAnimationForClass(CharacterClassNumber *cls);

//C# TO C++ CONVERTER TODO TASK: 'switch expressions' are not converted by C# to C++ Converter:
//		private static WeaponType GetWeaponTypeForClass(CharacterClassNumber cls) => cls switch
//		{
//			CharacterClassNumber.DarkWizard or
//			CharacterClassNumber.SoulMaster or
//			CharacterClassNumber.GrandMaster => WeaponType.Staff,
//
//			CharacterClassNumber.FairyElf or
//			CharacterClassNumber.MuseElf or
//			CharacterClassNumber.HighElf => WeaponType.Bow,
//
//			CharacterClassNumber.DarkKnight or
//			CharacterClassNumber.BladeKnight or
//			CharacterClassNumber.BladeMaster => WeaponType.Sword,
//
//			CharacterClassNumber.MagicGladiator or
//			CharacterClassNumber.DuelMaster => WeaponType.Sword,
//
//			CharacterClassNumber.DarkLord or
//			CharacterClassNumber.LordEmperor => WeaponType.Scepter,
//
//			CharacterClassNumber.Summoner or
//			CharacterClassNumber.BloodySummoner or
//			CharacterClassNumber.DimensionMaster => WeaponType.Book,
//
//			CharacterClassNumber.RageFighter or
//			CharacterClassNumber.FistMaster => WeaponType.Fist,
//
//			_ => WeaponType.None
//		};
//		#endregion
		}
	};
