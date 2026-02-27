#include "CurtainObject.h"

using namespace Client::Data;
using namespace Client::Main::Content;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Worlds::Lorencia
{

	CurtainObject::CurtainObject()
	{
		setLightEnabled(true);
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *CurtainObject::Load()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(std::wstring::Format(L"Object1/Curtain01.bmd")));
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await ModelObject::Load();
	}

	void CurtainObject::Update(GameTime *gameTime)
	{
		ModelObject::Update(gameTime);
	}

	void CurtainObject::Draw(GameTime *gameTime)
	{
		ModelObject::Draw(gameTime);
	}
}
