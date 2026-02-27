#include "AuroraObject.h"

using namespace Client::Main::Content;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Worlds::Devias
{

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *AuroraObject::Load()
	{
		setBlendState(getBlendState()->AlphaBlend);
		setLightEnabled(true);
		setBlendMesh(0);
		setBlendMeshState(getBlendState()->Additive);
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(StringHelper::formatSimple(L"Object3/Object{0}.bmd", getType() + 1)));
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await ModelObject::Load();
	}

	void AuroraObject::Draw(GameTime *gameTime)
	{
		ModelObject::Draw(gameTime);
	}
}
