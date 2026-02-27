#pragma once

#include "../../MonsterObject.h"
#include <string>

using namespace Client::Main::Content;

namespace Client::Main::Objects::Monsters::BloodCastle
{
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [NpcInfo(428, "Chief Skeleton Warrior (Master Level)")] public class ChiefSkeletonWarrior8 : MonsterObject
	class ChiefSkeletonWarrior8 : public MonsterObject
	{
	public:
		ChiefSkeletonWarrior8();

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
		Task *Load() override;
	};
}
