#include "WaterPlantObject.h"

using namespace Client::Main::Content;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Worlds::Atlans
{

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *WaterPlantObject::Load()
	{
		auto idx = std::to_wstring(getType() + 1)->PadLeft(2, L'0');
		setBlendState(getBlendState()->AlphaBlend);
		setLightEnabled(true);
		setBlendMesh(0);
		setBlendMeshState(getBlendState()->NonPremultiplied);
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(StringHelper::formatSimple(L"Object8/Object{0}.bmd", idx)));

//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await ModelObject::Load();
	}

	void WaterPlantObject::Update(GameTime *gameTime)
	{
		ModelObject::Update(gameTime);
	}

	void WaterPlantObject::Draw(GameTime *gameTime)
	{
		ModelObject::Draw(gameTime);
	}
}
