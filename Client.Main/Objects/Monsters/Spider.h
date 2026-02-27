#pragma once

#include "../MonsterObject.h"
#include <string>

using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Monsters
{
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [NpcInfo(3, "Spider")] public class Spider : MonsterObject
	class Spider : public MonsterObject
	{
	public:
		Spider();

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
		Task *Load() override;

	private:
		void PlaySpiderSound();

	protected:
		void OnIdle() override;

		void OnStartWalk() override;

	public:
		void OnPerformAttack(int attackType = 1) override;

		void OnReceiveDamage() override;

		void OnDeathAnimationStart() override;
	};
}
