#include "ChiefSkeletonWarrior4.h"

using namespace Client::Main::Content;

namespace Client::Main::Objects::Monsters::BloodCastle
{

	ChiefSkeletonWarrior4::ChiefSkeletonWarrior4()
	{
		setScale(1.1f);
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *ChiefSkeletonWarrior4::Load()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(std::wstring::Format(L"Monster/Monster48.bmd")));
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await MonsterObject::Load();
	}
}
