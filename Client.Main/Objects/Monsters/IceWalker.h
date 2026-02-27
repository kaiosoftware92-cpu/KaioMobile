#pragma once

#include "../MonsterObject.h"
#include <string>

using namespace Client::Main::Content;

namespace Client::Main::Objects::Monsters
{
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [NpcInfo(454, "Ice Walker")] public class IceWalker : MonsterObject
	class IceWalker : public MonsterObject
	{
	public:
		IceWalker();

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
		Task *Load() override;
	};
}
