#include "MoveTargetPostEffectObject.h"

using namespace Client::Main::Content;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Effects
{

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *MoveTargetPostEffectObject::Load()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(L"Effect/MoveTargetPosEffect.bmd"));
		setBlendMesh(0);
		setLightEnabled(true);
		Vector3 tempVar(1.0f, 0.7f, 0.3f);
		setLight(&tempVar);
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await ModelObject::Load();
	}
}
