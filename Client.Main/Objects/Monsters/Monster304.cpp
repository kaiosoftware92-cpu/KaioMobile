#include "Monster304.h"

using namespace Client::Main::Content;

namespace Client::Main::Objects::Monsters
{

	Monster304::Monster304()
	{
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *Monster304::Load()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(std::wstring::Format(L"Monster/Monster304.bmd")));
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await MonsterObject::Load();
	}
}
