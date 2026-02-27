#include "CanonTrap.h"

using namespace Client::Main::Content;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Monsters
{

	CanonTrap::CanonTrap()
	{
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *CanonTrap::Load()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(std::wstring::Format(L"NPC/c_mon.bmd")));
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await MonsterObject::Load();
	}
}
