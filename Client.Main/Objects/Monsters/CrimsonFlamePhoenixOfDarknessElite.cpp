#include "CrimsonFlamePhoenixOfDarknessElite.h"

using namespace Client::Main::Content;

namespace Client::Main::Objects::Monsters
{

	CrimsonFlamePhoenixOfDarknessElite::CrimsonFlamePhoenixOfDarknessElite()
	{
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *CrimsonFlamePhoenixOfDarknessElite::Load()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(std::wstring::Format(L"Monster/Monster371.bmd")));
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await MonsterObject::Load();
	}
}
