#include "DarkSkullSoldier5.h"

using namespace Client::Main::Content;

namespace Client::Main::Objects::Monsters::BloodCastle
{

	DarkSkullSoldier5::DarkSkullSoldier5()
	{
		setScale(1.0f);
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *DarkSkullSoldier5::Load()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(std::wstring::Format(L"Monster/Monster60.bmd")));
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await MonsterObject::Load();
	}
}
