#include "PortalObject.h"

using namespace Client::Main::Content;
using namespace Client::Main::Models;
using namespace Microsoft::Extensions::Logging;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Worlds::Atlans
{

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *PortalObject::Load()
	{
		auto idx = std::to_wstring(getType() + 1)->PadLeft(2, L'0');
		setBlendState(getBlendState()->NonPremultiplied);
		setBlendMesh(0);
		setBlendMeshState(getBlendState()->Additive);
		setLightEnabled(true);
		setIsTransparent(true);
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(StringHelper::formatSimple(L"Object8/Object{0}.bmd", idx)));

		// Ensure smooth continuous animation for portal
		setCurrentAction(0);
		setAnimationSpeed(2.0f); // Consistent animation speed
		setContinuousAnimation(true); // Enable continuous looping

//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await ModelObject::Load();
	}

	void PortalObject::Update(GameTime *gameTime)
	{
		ModelObject::Update(gameTime);
	}

	void PortalObject::Draw(GameTime *gameTime)
	{
		ModelObject::Draw(gameTime);
	}
}
