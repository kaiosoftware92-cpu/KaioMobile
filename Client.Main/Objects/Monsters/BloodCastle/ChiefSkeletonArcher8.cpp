#include "ChiefSkeletonArcher8.h"

using namespace Client::Main::Content;

namespace Client::Main::Objects::Monsters::BloodCastle
{

	ChiefSkeletonArcher8::ChiefSkeletonArcher8()
	{
		setScale(1.1f);
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *ChiefSkeletonArcher8::Load()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(std::wstring::Format(L"Monster/Monster47.bmd")));
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await MonsterObject::Load();
	}
}
