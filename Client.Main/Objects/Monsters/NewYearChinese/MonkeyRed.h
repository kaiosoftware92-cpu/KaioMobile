#pragma once

#include "../../MonsterObject.h"
#include <string>

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Objects::Monsters { class MonkeyRed; }

using namespace Client::Main::Content;

namespace Client::Main::Objects::Monsters::NewYearChinese
{
	class MonkeyRed : public MonsterObject
	{
	public:
		MonkeyRed();

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
		Task *Load() override;
	};
}
