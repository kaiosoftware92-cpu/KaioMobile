#pragma once

#include "../MonsterObject.h"
#include <string>

using namespace Client::Main::Content;

namespace Client::Main::Objects::Monsters
{
	class LordCenturion : public MonsterObject
	{
	public:
		LordCenturion();

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
		Task *Load() override;
	};
}
