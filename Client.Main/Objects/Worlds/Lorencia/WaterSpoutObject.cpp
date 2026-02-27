#include "WaterSpoutObject.h"

using namespace Client::Data;
using namespace Client::Main::Content;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Worlds::Lorencia
{

	WaterSpoutObject::WaterSpoutObject()
	{
		setLightEnabled(true);
		Microsoft::Xna::Framework::Vector3 tempVar();
		setLight(&tempVar);
		setBlendMesh(3);
		setBlendMeshState(getBlendState()->Additive);
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *WaterSpoutObject::Load()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(std::wstring::Format(L"Object1/Waterspout01.bmd")));
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await ModelObject::Load();
	}
}
