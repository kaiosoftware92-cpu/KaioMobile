#pragma once

#include "../MonsterObject.h"
#include <string>

using namespace Client::Main::Content;

namespace Client::Main::Objects::Monsters
{
	class CastleGate4 : public MonsterObject
	{
	public:
		CastleGate4();

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
		Task *Load() override;
	};
}
