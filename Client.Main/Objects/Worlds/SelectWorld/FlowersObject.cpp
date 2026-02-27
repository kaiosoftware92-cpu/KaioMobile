#include "FlowersObject.h"
#include "../../../MuGame.h"

using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Worlds::SelectWrold
{

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *FlowersObject::Load()
	{
		auto idx = std::to_wstring(getType() + 1)->PadLeft(2, L'0');
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(StringHelper::formatSimple(L"Object94/Object{0}.bmd", idx)));
		// Use NonPremultiplied blend state; ensure your texture is prepared accordingly
		setBlendState(getBlendState()->NonPremultiplied);
		setLightEnabled(true);
		setIsTransparent(false);
		setBlendMesh(0);
		setBlendMeshState(getBlendState()->NonPremultiplied);
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await ModelObject::Load();
	}

	void FlowersObject::Draw(GameTime *gameTime)
	{
		// Save the current ReferenceAlpha value from the built-in AlphaTestEffect
		int previousReferenceAlpha = GraphicsManager::getInstance()->getAlphaTestEffect3D()->ReferenceAlpha;
		// Set a higher alpha threshold to clip out edge pixels (adjust the value as needed)
		GraphicsManager::getInstance()->getAlphaTestEffect3D()->ReferenceAlpha = 220;

		// Save the current sampler state for slot 0
		SamplerState *previousSampler = MuGame::getInstance()->GraphicsDevice.SamplerStates[0];
		// Set the sampler state to LinearClamp to prevent texture bleeding from edges
		MuGame::getInstance()->GraphicsDevice.SamplerStates[0] = SamplerState::LinearClamp;

		// Draw the model using the modified AlphaTestEffect parameters
		ModelObject::Draw(gameTime);

		// Restore the original sampler state and ReferenceAlpha value
		MuGame::getInstance()->GraphicsDevice.SamplerStates[0] = previousSampler;
		GraphicsManager::getInstance()->getAlphaTestEffect3D()->ReferenceAlpha = previousReferenceAlpha;
	}
}
