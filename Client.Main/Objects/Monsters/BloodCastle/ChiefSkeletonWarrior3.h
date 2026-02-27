#pragma once

#include "../../MonsterObject.h"
#include <string>

using namespace Client::Main::Content;

namespace Client::Main::Objects::Monsters::BloodCastle
{
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [NpcInfo(96, "Chief Skeleton Warrior")] public class ChiefSkeletonWarrior3 : MonsterObject
	class ChiefSkeletonWarrior3 : public MonsterObject
	{
	public:
		ChiefSkeletonWarrior3();

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
		Task *Load() override;
	};
}
