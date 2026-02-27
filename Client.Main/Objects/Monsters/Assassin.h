#pragma once

#include "../MonsterObject.h"
#include <string>

using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Controls;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Monsters
{
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [NpcInfo(21, "Assassin")] public class Assassin : MonsterObject
	class Assassin : public MonsterObject
	{
	public:
		Assassin();

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
		Task *Load() override;

		// Sound mapping based on C++ SetMonsterSound(MODEL_MONSTER01 + Type, -1, -1, 65, 66, 67);
		// No Idle sound (-1)

		void OnPerformAttack(int attackType = 1) override;

		void OnDeathAnimationStart() override;
	};
}
