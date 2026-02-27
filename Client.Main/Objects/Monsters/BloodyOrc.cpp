#include "BloodyOrc.h"

using namespace Client::Main::Content;

namespace Client::Main::Objects::Monsters
{

	BloodyOrc::BloodyOrc()
	{
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *BloodyOrc::Load()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(std::wstring::Format(L"Monster/Monster194.bmd")));
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await MonsterObject::Load();
	}
}
