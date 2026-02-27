#include "LightBeamObject.h"

using namespace Client::Main::Content;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Worlds::LostTower
{

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *LightBeamObject::Load()
	{
		setBlendState(getBlendState()->Opaque);
		setBlendMesh(1);
		setBlendMeshState(getBlendState()->Additive);
		setLightEnabled(true);
		setIsTransparent(true);
		setScale(1.0f);
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(std::wstring::Format(L"Object5/Object19.bmd")));

//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await ModelObject::Load();
	}

	void LightBeamObject::Update(GameTime *gameTime)
	{
		ModelObject::Update(gameTime);
	}

	void LightBeamObject::Draw(GameTime *gameTime)
	{
		ModelObject::Draw(gameTime);
	}
}
