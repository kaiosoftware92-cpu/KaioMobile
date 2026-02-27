#include "MapTileObject.h"

using namespace Client::Main::Content;
using namespace Microsoft::Extensions::Logging;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects
{

	MapTileObject::MapTileObject()
	{
		setBlendState(getBlendState()->AlphaBlend);
		setRenderShadow(false);
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *MapTileObject::Load()
	{
		auto modelPath = Path::Join(StringHelper::formatSimple(L"Object{0}", getWorld()->getWorldIndex()), StringHelper::formatSimple(L"Object{0}.bmd", std::to_wstring(getType() + 1)->PadLeft(2, L'0')));

//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(modelPath));

		if (getModel() == nullptr)
		{
			_logger == nullptr ? nullptr : _logger->LogDebug(StringHelper::formatSimple(L"Can't load MapObject for model: {0}", modelPath));
		}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await ModelObject::Load();
	}

	void MapTileObject::Draw(GameTime *gameTime)
	{
		ModelObject::Draw(gameTime);
	}
}
