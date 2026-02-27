#pragma once

#include "BudgeDragon.h"

using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Models;
using namespace Client::Main::Extensions;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Monsters
{
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [NpcInfo(43, "Golden Budge Dragon")] public class GoldenBudgeDragon : BudgeDragon
	class GoldenBudgeDragon : public BudgeDragon // Inherits from BudgeDragon
	{
	public:
		GoldenBudgeDragon();

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
		Task *Load() override;
		// Sounds inherited
	};
}
