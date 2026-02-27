#pragma once

#include "../MonsterObject.h"
#include <string>

using namespace Client::Main::Content;

namespace Client::Main::Objects::Monsters
{
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [NpcInfo(569, "Venomous Chain Scorpion")] public class VenomousChainScorpion : MonsterObject
	class VenomousChainScorpion : public MonsterObject
	{
	public:
		VenomousChainScorpion();

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
		Task *Load() override;
	};
}
