#include "WerewolfQuarrel.h"
#include "../../MuGame.h"

using namespace Client::Main::Content;
using namespace Client::Main::Controls::UI;
using namespace Client::Main::Core::Client;
using namespace Client::Main::Networking;
using namespace MUnique::OpenMU::Network::Packets;

namespace Client::Main::Objects::NPCS
{

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *WerewolfQuarrel::Load()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(std::wstring::Format(L"NPC/Npc_Quarrel.bmd")));
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await NPCObject::Load();
	}

	void WerewolfQuarrel::HandleClick()
	{
		auto svc = MuGame::getNetwork() == nullptr ? nullptr : MuGame::getNetwork()->GetCharacterService();
		auto state = MuGame::getNetwork() == nullptr ? nullptr : MuGame::getNetwork()->GetCharacterState();
		if (svc == nullptr)
		{
			return;
		}

		if (state == nullptr)
		{
			RequestDialog::ShowInfo(L"Character state is not available.");
			return;
		}

		// Devin Part 2 (quest index 5)
		auto questState = state->GetLegacyQuestState(5);
		if (questState != LegacyQuestState::Active)
		{
			std::wstring msg = questState == LegacyQuestState::Complete ? L"You have already completed this step." : L"You are not on the Barracks of Balgass quest step.";
			RequestDialog::ShowInfo(msg);
			return;
		}

		if (state->getLevel() < 400)
		{
			RequestDialog::ShowInfo(L"Level 400+ is required.");
			return;
		}

		if (state->getInventoryZen() < 7'000'000)
		{
			RequestDialog::ShowInfo(L"7,000,000 Zen is required.");
			return;
		}

		RequestDialog::Show(L"Enter Barracks of Balgass?\n(Requires Devin's 3rd class quest - Part 2 active)", [&] ()
		{
			_ = svc->SendEnterOnWerewolfRequestAsync();
		}, [&] ()
		{
		}, L"Enter", L"Cancel");
	}
}
