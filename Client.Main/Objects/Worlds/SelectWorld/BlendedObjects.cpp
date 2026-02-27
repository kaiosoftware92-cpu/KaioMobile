#include "BlendedObjects.h"

using namespace Client::Main::Content;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Worlds::SelectWrold
{

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *BlendedObjects::Load()
	{
		auto idx = std::to_wstring(getType() + 1)->PadLeft(2, L'0');
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(StringHelper::formatSimple(L"Object94/Object{0}.bmd", idx)));
		setBlendState(getBlendState()->AlphaBlend);
		setLightEnabled(true);
		setIsTransparent(true);
		setBlendMesh(0);
		setBlendMeshState(getBlendState()->Additive);
		if (getType() != 30)
		{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
			await ModelObject::Load();
		}
	}

	void BlendedObjects::Draw(GameTime *gameTime)
	{
		ModelObject::Draw(gameTime);
	}
}
