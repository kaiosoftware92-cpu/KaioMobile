#include "WoodenBeast.h"

using namespace Client::Main::Content;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Monsters
{

	WoodenBeast::WoodenBeast()
	{
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *WoodenBeast::Load()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(std::wstring::Format(L"Monster/Monster325.bmd")));
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await MonsterObject::Load();
	}

	void WoodenBeast::Update(GameTime *gameTime)
	{
		MonsterObject::Update(gameTime);
		setBlendMesh(4);
	}
}
