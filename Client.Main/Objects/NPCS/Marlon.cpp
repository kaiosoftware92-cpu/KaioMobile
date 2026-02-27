#include "Marlon.h"
#include "../../MuGame.h"

using namespace Client::Main::Content;
using namespace Client::Main::Models;
using namespace Client::Main::Networking;

namespace Client::Main::Objects::NPCS
{

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *Marlon::Load()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(L"Player/Player.bmd"));
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await SetBodyPartsAsync(L"Player/", L"HelmMale", L"ArmorMale", L"PantMale", L"GloveMale", L"BootMale", 10);

		getHelm()->setItemLevel(11);
		getArmor()->setItemLevel(11);
		getPants()->setItemLevel(11);
		getGloves()->setItemLevel(11);
		getBoots()->setItemLevel(11);

		// Weapon1.Type = (int)ModelType.Spear + 6 + MODEL_ITEM; // Berdysh
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await NPCObject::Load();
		setAnimationSpeed(25.0f);
		setCurrentAction(static_cast<int>(PlayerAction::PlayerStopMale));
	}

	void Marlon::HandleClick()
	{
		auto svc = MuGame::getNetwork() == nullptr ? nullptr : MuGame::getNetwork()->GetCharacterService();
		if (svc != nullptr)
		{
			_ = svc->SendTalkToNpcRequestAsync(getNetworkId());
		}
	}
}
