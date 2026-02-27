#include "GatewayMachine.h"

using namespace Client::Main::Content;

namespace Client::Main::Objects::Monsters
{

	GatewayMachine::GatewayMachine()
	{
		setScale(4.76f);
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *GatewayMachine::Load()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(std::wstring::Format(L"NPC/to3gate.bmd")));
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await NPCObject::Load();
		Microsoft::Xna::Framework::Vector3 tempVar(getPosition()->X - 20, getPosition()->Y - 200, getPosition()->Z);
		setPosition(&tempVar);
	}

	void GatewayMachine::HandleClick()
	{
	}
}
