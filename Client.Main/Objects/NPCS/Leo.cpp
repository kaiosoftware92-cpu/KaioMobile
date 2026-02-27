#include "Leo.h"

using namespace Client::Main::Content;
using namespace Client::Main::Models;
using namespace Client::Main::Objects;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::NPCS
{

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *Leo::Load()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(L"Player/Player.bmd"));
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await SetBodyPartsAsync(L"Player/", L"HelmMale", L"ArmorMale", L"PantMale", L"GloveMale", L"BootMale", 10);

		// Set item levels +7 or higher to see effects
		getHelm()->setItemLevel(7);
		getArmor()->setItemLevel(7);
		getPants()->setItemLevel(7);
		getGloves()->setItemLevel(7);
		getBoots()->setItemLevel(7);

		// Set item properties for testing
		getArmor()->setIsAncientItem(true);
		getHelm()->setIsAncientItem(true);
		getPants()->setIsAncientItem(true);
		getGloves()->setIsAncientItem(true);
		getBoots()->setIsAncientItem(true);

//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await NPCObject::Load();
		setAnimationSpeed(25.0f);
		setCurrentAction(static_cast<int>(PlayerAction::PlayerStopMale));
	}

	void Leo::HandleClick()
	{
	}
}
