#include "LavaObject.h"

using namespace Client::Main::Content;
using namespace Client::Main::Graphics;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Worlds::Tarkan
{

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *LavaObject::Load()
	{
		setBlendState(Blendings::InverseDestinationBlend);
		setLightEnabled(true);
		setIsTransparent(true);
		setScale(1.0f);
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(std::wstring::Format(L"Object9/Object08.bmd")));

//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await ModelObject::Load();
	}

	void LavaObject::Update(GameTime *gameTime)
	{
		ModelObject::Update(gameTime);
	}

	void LavaObject::Draw(GameTime *gameTime)
	{
		ModelObject::Draw(gameTime);
	}
}
