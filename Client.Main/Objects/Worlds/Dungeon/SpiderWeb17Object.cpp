#include "SpiderWeb17Object.h"

using namespace Client::Main::Content;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Worlds::Dungeon
{

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *SpiderWeb17Object::Load()
	{
		setBlendState(getBlendState()->Additive);
		setLightEnabled(true);
		setIsTransparent(true);
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(std::wstring::Format(L"Object2/Object18.bmd")));

//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await ModelObject::Load();
	}

	void SpiderWeb17Object::Update(GameTime *gameTime)
	{
		ModelObject::Update(gameTime);
	}

	void SpiderWeb17Object::Draw(GameTime *gameTime)
	{
		ModelObject::Draw(gameTime);
	}
}
