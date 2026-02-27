#include "Pasi.h"
#include "../../MuGame.h"

using namespace Client::Main::Content;
using namespace Client::Main::Controls::UI::Game;
using namespace Client::Main::Networking;

namespace Client::Main::Objects::NPCS
{

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *Pasi::Load()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(L"NPC/Wizard01.bmd"));
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await NPCObject::Load();
	}

	void Pasi::HandleClick()
	{
		auto svc = MuGame::getNetwork() == nullptr ? nullptr : MuGame::getNetwork()->GetCharacterService();
		if (svc != nullptr)
		{
			_ = svc->SendTalkToNpcRequestAsync(getNetworkId());
		}
	}
}
