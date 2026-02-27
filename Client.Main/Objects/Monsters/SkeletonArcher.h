#pragma once

#include "../MonsterObject.h"
#include <string>
#include <unordered_map>

using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Models;
using namespace Client::Main::Objects::Player;
using namespace Client::Main::Core::Utilities;

namespace Client::Main::Objects::Monsters
{
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [NpcInfo(15, "Skeleton Archer")] public class SkeletonArcher : MonsterObject
	class SkeletonArcher : public MonsterObject
	{
	private:
		static readonly std::unordered_map<MonsterActionType, PlayerAction> _actionMap = new()
		{
			{
				MonsterActionType::Stop1, PlayerAction::PlayerStopBow
			}
		   ,
		   {
				MonsterActionType::Stop2, PlayerAction::PlayerStopBow
		   }
		   ,
		   {
				MonsterActionType::Walk, PlayerAction::PlayerWalkBow
		   }
		   ,
		   {
				MonsterActionType::Attack1, PlayerAction::PlayerAttackBow
		   }
		   ,
		   {
				MonsterActionType::Attack2, PlayerAction::PlayerAttackBow
		   }
		   ,
		   {
				MonsterActionType::Shock, PlayerAction::PlayerShock
		   }
		   ,
		   {
				MonsterActionType::Die, PlayerAction::PlayerDie1
		   }
		   ,
		   {
				MonsterActionType::Appear, PlayerAction::PlayerComeUp
		   }
		   ,
		   {
				MonsterActionType::Attack3, PlayerAction::PlayerAttackBow
		   }
		   ,
		   {
				MonsterActionType::Attack4, PlayerAction::PlayerAttackBow
		   }
		   ,
		   {
				MonsterActionType::Run, PlayerAction::PlayerRun }
		   }
		WeaponObject *_rightHandWeapon;
	public:
		virtual ~SkeletonArcher()
		{
			delete _rightHandWeapon;
		}

		SkeletonArcher();

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
		Task *Load() override;

	protected:
		void OnStartWalk() override;

	public:
		void OnReceiveDamage() override;
		}
	};
