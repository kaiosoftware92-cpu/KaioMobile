#include "GoblinGate.h"

using namespace Client::Main::Content;
using namespace Client::Main::Models;

namespace Client::Main::Objects::NPCS
{

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *GoblinGate::Load()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(L"Monster/Monster20.bmd")); // Goblin model
		// Weapon1.Type = (int)ModelType.Staff + MODEL_ITEM; // Staff
		// Weapon1.Level = 4;
		setScale(1.5f);
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await NPCObject::Load();
	}

	void GoblinGate::HandleClick()
	{
	}
}
