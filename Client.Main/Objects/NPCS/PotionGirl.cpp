#include "PotionGirl.h"
#include "../../MuGame.h"

using namespace Client::Main::Content;
using namespace Client::Main::Controls::UI::Game;
using namespace Client::Main::Networking;
using namespace Client::Main::Objects;

namespace Client::Main::Objects::NPCS
{

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *PotionGirl::Load()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(L"NPC/Girl01.bmd"));
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await SetBodyPartsAsync(L"Npc/", L"GirlHead", L"GirlUpper", L"GirlLower", L"Glove", L"Boot", 1);
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await NPCObject::Load();
	}

	void PotionGirl::HandleClick()
	{
		auto svc = MuGame::getNetwork() == nullptr ? nullptr : MuGame::getNetwork()->GetCharacterService();
		if (svc != nullptr)
		{
			_ = svc->SendTalkToNpcRequestAsync(getNetworkId());
		}
	}
}
