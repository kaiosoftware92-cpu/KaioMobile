#include "CherryBlossomSpirit.h"
#include "../../MuGame.h"

using namespace Client::Main::Content;

namespace Client::Main::Objects::NPCS
{

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *CherryBlossomSpirit::Load()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(std::wstring::Format(L"NPC/cherryblossom/cherry_blossom.bmd")));
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await NPCObject::Load();
	}

	void CherryBlossomSpirit::HandleClick()
	{
		auto svc = MuGame::getNetwork() == nullptr ? nullptr : MuGame::getNetwork()->GetCharacterService();
		if (svc != nullptr)
		{
			_ = svc->SendTalkToNpcRequestAsync(getNetworkId());
		}
	}
}
