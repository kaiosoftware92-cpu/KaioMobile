#pragma once

#include "../MonsterObject.h"

using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Monsters
{
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [NpcInfo(34, "Cursed Wizard")] public class CursedWizard : MonsterObject
	class CursedWizard : public MonsterObject
	{
	public:
		CursedWizard();

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
		Task *Load() override;
		// No specific sounds assigned in C++ for this case
	};
}
