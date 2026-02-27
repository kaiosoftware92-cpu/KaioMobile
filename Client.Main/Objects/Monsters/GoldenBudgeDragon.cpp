#include "GoldenBudgeDragon.h"

using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Models;
using namespace Client::Main::Extensions;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Monsters
{

	GoldenBudgeDragon::GoldenBudgeDragon()
	{
		setScale(0.7f); // Set according to C++ Setting_Monster
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *GoldenBudgeDragon::Load()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await BudgeDragon::Load();

		// Apply intense golden glow effect
		this->SetGoldGlow(2.5f);
	}
}
