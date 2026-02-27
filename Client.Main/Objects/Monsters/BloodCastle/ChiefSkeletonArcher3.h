#pragma once

#include "../../MonsterObject.h"
#include <string>

using namespace Client::Main::Content;

namespace Client::Main::Objects::Monsters::BloodCastle
{
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [NpcInfo(97, "Chief Skeleton Archer")] public class ChiefSkeletonArcher3 : MonsterObject
	class ChiefSkeletonArcher3 : public MonsterObject
	{
	public:
		ChiefSkeletonArcher3();

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
		Task *Load() override;
	};
}
