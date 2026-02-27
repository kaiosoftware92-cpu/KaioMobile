#include "GoldenDragon.h"

using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Extensions;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Monsters
{

	GoldenDragon::GoldenDragon()
	{
		setScale(0.9f); // Set according to C++ Setting_Monster
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *GoldenDragon::Load()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await RedDragon::Load();

		// Apply intense golden glow effect
		this->SetGoldGlow(2.5f);
	}
}
