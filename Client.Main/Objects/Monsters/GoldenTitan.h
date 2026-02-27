#pragma once

#include "../MonsterObject.h"
#include <string>

using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Controls;
using namespace Client::Main::Extensions;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Monsters
{
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [NpcInfo(53, "Golden Titan")] public class GoldenTitan : MonsterObject
	class GoldenTitan : public MonsterObject // Uses Titan model but different sounds
	{
	public:
		GoldenTitan();

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
		Task *Load() override;

		// Sounds are like Dark Knight according to C++ comment (which might be an error?)
		// Using Dark Knight sounds as per C++ comment
	protected:
		void OnIdle() override;
	public:
		void OnPerformAttack(int attackType = 1) override;
		void OnDeathAnimationStart() override;
	};
}
