#pragma once

#include "../MonsterObject.h"
#include <string>
#include <unordered_map>

using namespace Client::Main::Content;
using namespace Client::Main::Core::Utilities;
using namespace Client::Main::Models;
using namespace Client::Main::Objects::Monsters;
using namespace Client::Main::Extensions;

namespace Client::Main::Objects::NPCS
{
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [NpcInfo(236, "Golden Archer")] public class GoldenArcher : MonsterObject
	class GoldenArcher : public MonsterObject
	{
	public:
		GoldenArcher();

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
				MonsterActionType::Walk, PlayerAction::PlayerWalkMale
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

	public:
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
		Task *Load() override;
		// protected override void HandleClick() { }

		}
	};
