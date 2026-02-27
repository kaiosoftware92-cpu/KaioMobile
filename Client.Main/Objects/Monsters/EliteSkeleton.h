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
//ORIGINAL LINE: [NpcInfo(16, "Elite Skeleton")] public class EliteSkeleton : MonsterObject
	class EliteSkeleton : public MonsterObject
	{
	private:
		static readonly std::unordered_map<MonsterActionType, PlayerAction> _actionMap = new()
		{
			{
				MonsterActionType::Stop1, PlayerAction::PlayerStopMale
			}
		   ,
		   {
				MonsterActionType::Stop2, PlayerAction::PlayerStopMale
		   }
		   ,
		   {
				MonsterActionType::Walk, PlayerAction::PlayerWalkBow
		   }
		   ,
		   {
				MonsterActionType::Attack1, PlayerAction::PlayerAttackSwordRight1
		   }
		   ,
		   {
				MonsterActionType::Attack2, PlayerAction::PlayerAttackSwordRight2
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
				MonsterActionType::Attack3, PlayerAction::PlayerAttackSwordRight1
		   }
		   ,
		   {
				MonsterActionType::Attack4, PlayerAction::PlayerAttackSwordRight2
		   }
		   ,
		   {
				MonsterActionType::Run, PlayerAction::PlayerRun }
		   }
		WeaponObject *_rightHandWeapon;
		WeaponObject *_leftHandWeapon;
	public:
		virtual ~EliteSkeleton()
		{
			delete _rightHandWeapon;
			delete _leftHandWeapon;
		}

		EliteSkeleton();

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
		Task *Load() override;

	protected:
		void OnStartWalk() override;

	public:
		void OnReceiveDamage() override;
		}
	};
