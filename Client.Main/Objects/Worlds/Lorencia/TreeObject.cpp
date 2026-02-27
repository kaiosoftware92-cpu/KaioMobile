#include "TreeObject.h"

using namespace Client::Data;
using namespace Client::Main::Content;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Worlds::Lorencia
{

	TreeObject::TreeObject()
	{
		setLightEnabled(true);
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *TreeObject::Load()
	{
		auto idx = std::to_wstring(getType() - static_cast<unsigned short>(ModelType::Tree01) + 1)->PadLeft(2, L'0');
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(StringHelper::formatSimple(L"Object1/Tree{0}.bmd", idx)));
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await ModelObject::Load();

		float terrainHeight = getWorld()->getTerrain()->RequestTerrainHeight(getPosition()->X, getPosition()->Y);

		if (getPosition()->Z < terrainHeight)
		{
			return;
		}

		if (getType() == 9)
		{
			float baseHeight = terrainHeight + 10.0f;
			Vector3 tempVar(getPosition()->X, getPosition()->Y, baseHeight);
			setPosition(&tempVar);
		}
	}
}
