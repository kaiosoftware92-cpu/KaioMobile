#include "Bolo.h"

using namespace Client::Main::Content;

namespace Client::Main::Objects::NPCS
{

	bool Bolo::getCanRepair() const
	{
		return true;
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *Bolo::Load()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(std::wstring::Format(L"NPC/Karutan_Npc_Volvo.bmd")));
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await NPCObject::Load();
	}

	void Bolo::HandleClick()
	{
	}
}
