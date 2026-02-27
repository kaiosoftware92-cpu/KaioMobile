#include "StatueOfSaint2.h"

using namespace Client::Main::Content;

namespace Client::Main::Objects::Monsters::BloodCastle
{

	StatueOfSaint2::StatueOfSaint2()
	{
		setScale(0.7f);
		setRenderShadow(false);
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *StatueOfSaint2::Load()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(std::wstring::Format(L"Monster/Monster61.bmd")));
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await MonsterObject::Load();
	}
}
