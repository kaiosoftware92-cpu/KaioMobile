#include "Monster438.h"

using namespace Client::Main::Content;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Monsters
{

	Monster438::Monster438()
	{
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *Monster438::Load()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(std::wstring::Format(L"Monster/Monster438.bmd")));
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await MonsterObject::Load();
	}

	void Monster438::Update(GameTime *gameTime)
	{
		MonsterObject::Update(gameTime);
	}
}
