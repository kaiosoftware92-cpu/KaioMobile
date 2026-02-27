#include "Lumen.h"
#include "../../MuGame.h"

using namespace Client::Main::Content;
using namespace Client::Main::Controls::UI::Game;
using namespace Client::Main::Networking;
using namespace Client::Main::Objects;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::NPCS
{

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *Lumen::Load()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(L"NPC/Female01.bmd"));
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await SetBodyPartsAsync(L"NPC/", L"FemaleHead", L"FemaleUpper", L"FemaleLower", L"FemaleGlove", L"FemaleBoots", 2);
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await NPCObject::Load();
	}

	void Lumen::HandleClick()
	{
		auto svc = MuGame::getNetwork() == nullptr ? nullptr : MuGame::getNetwork()->GetCharacterService();
		if (svc != nullptr)
		{
			_ = svc->SendTalkToNpcRequestAsync(getNetworkId());
		}
	}
}
