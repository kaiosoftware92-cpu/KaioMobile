#include "FireBallCoreModel.h"

using namespace Client::Main::Content;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Effects
{

	FireBallCoreModel::FireBallCoreModel()
	{
		setContinuousAnimation(true);
		setAnimationSpeed(7.0f);
		setBlendMesh(1);
		setBlendMeshState(getBlendState()->Additive);
		setBlendMeshLight(0.9f);
		setLightEnabled(true);
		Vector3 tempVar(1.0f, 0.25f, 0.08f);
		setLight(&tempVar);
		setIsTransparent(true);
		setDepthState(DepthStencilState::DepthRead);
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *FireBallCoreModel::Load()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(L"Skill/Fire.bmd"));
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await ModelObject::Load();
	}
}
