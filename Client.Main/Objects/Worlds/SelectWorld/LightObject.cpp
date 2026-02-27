#include "LightObject.h"
#include "../../../MuGame.h"

using namespace Client::Main::Content;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Worlds::SelectWrold
{

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *LightObject::Load()
	{
		auto idx = std::to_wstring(getType() + 1)->PadLeft(2, L'0');
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(StringHelper::formatSimple(L"Object94/Object{0}.bmd", idx)));
		setBlendState(getBlendState()->AlphaBlend);
		setBlendMesh(2);
		setBlendMeshState(getBlendState()->Additive);
		setLightEnabled(true);
		setIsTransparent(true);
		setScale(1.1f);
		setAlpha(0.5f);
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await ModelObject::Load();
	}

	void LightObject::Draw(GameTime *gameTime)
	{
		// Save the current DepthStencilState
		DepthStencilState *previousDepthState = MuGame::getInstance()->GraphicsDevice.DepthStencilState;
		// Set DepthStencilState to disable depth buffer writes for transparent objects
		MuGame::getInstance()->GraphicsDevice->DepthStencilState = MuGame::getInstance()->getDisableDepthMask();

		ModelObject::Draw(gameTime);

		// Restore the previous DepthStencilState
		MuGame::getInstance()->GraphicsDevice->DepthStencilState = previousDepthState;
	}
}
