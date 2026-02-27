#include "LukeTheHelper.h"

using namespace Client::Main::Content;
using namespace Client::Main::Models;

namespace Client::Main::Objects::NPCS
{

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *LukeTheHelper::Load()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(L"Player/Player.bmd"));
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await SetBodyPartsAsync(L"Player/", L"HelmMale", L"ArmorMale", L"PantMale", L"GloveMale", L"BootMale", 10); // Plate Set
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await NPCObject::Load();
		setCurrentAction(static_cast<int>(PlayerAction::PlayerStopMale));
	}

	void LukeTheHelper::HandleClick()
	{
	}
}
