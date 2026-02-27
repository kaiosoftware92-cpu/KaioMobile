#include "ClimberObject.h"

using namespace Client::Main::Content;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Worlds::Noria
{

	ClimberObject::ClimberObject()
	{
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *ClimberObject::Load()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(std::wstring::Format(L"Object4/Object07.bmd")));
		setBlendState(getBlendState()->NonPremultiplied);
		setBlendMesh(1);
		setBlendMeshState(getBlendState()->Additive);
		setLightEnabled(true);
		setIsTransparent(true);
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await ModelObject::Load();
	}

	void ClimberObject::Update(GameTime *gameTime)
	{
		ModelObject::Update(gameTime);
	}

	void ClimberObject::Draw(GameTime *gameTime)
	{
		ModelObject::Draw(gameTime);
	}
}
