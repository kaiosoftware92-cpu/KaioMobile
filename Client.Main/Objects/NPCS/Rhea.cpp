#include "Rhea.h"
#include "../../MuGame.h"

using namespace Client::Main::Content;
using namespace Client::Main::Networking;

namespace Client::Main::Objects::NPCS
{

	bool Rhea::getCanRepair() const
	{
		return true;
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *Rhea::Load()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(L"NPC/rhea.bmd"));
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await NPCObject::Load();

		// Rhea has slower animation speed
		setAnimationSpeed(3.0f);
	}

	void Rhea::HandleClick()
	{
		auto svc = MuGame::getNetwork() == nullptr ? nullptr : MuGame::getNetwork()->GetCharacterService();
		if (svc != nullptr)
		{
			_ = svc->SendTalkToNpcRequestAsync(getNetworkId());
		}
	}
}
