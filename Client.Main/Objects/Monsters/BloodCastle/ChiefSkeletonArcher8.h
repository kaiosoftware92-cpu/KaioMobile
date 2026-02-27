#pragma once

#include "../../MonsterObject.h"
#include <string>

using namespace Client::Main::Content;

namespace Client::Main::Objects::Monsters::BloodCastle
{
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [NpcInfo(429, "Chief Skeleton Archer (Master Level)")] public class ChiefSkeletonArcher8 : MonsterObject
	class ChiefSkeletonArcher8 : public MonsterObject
	{
	public:
		ChiefSkeletonArcher8();

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
		Task *Load() override;
	};
}
