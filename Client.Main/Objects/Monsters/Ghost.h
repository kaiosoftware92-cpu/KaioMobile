#pragma once

#include "../MonsterObject.h"
#include <string>

using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Controls;
using namespace Client::Main::Graphics;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics; // Needed for BlendState

namespace Client::Main::Objects::Monsters
{
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [NpcInfo(11, "Ghost")] public class Ghost : MonsterObject
	class Ghost : public MonsterObject // Renamed
	{
	public:
		Ghost();

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
		Task *Load() override;

		// Sound mapping based on C++ SetMonsterSound(MODEL_MONSTER01 + Type, 35, 36, 37, 38, 39);
	protected:
		void OnIdle() override;

	public:
		void OnPerformAttack(int attackType = 1) override;

		void OnDeathAnimationStart() override;
	};
}
