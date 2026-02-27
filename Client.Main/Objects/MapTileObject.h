#pragma once

#include "Client.Main.Objects.ModelObject.h"
#include "stringhelper.h"

using namespace Client::Main::Content;
using namespace Microsoft::Extensions::Logging;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects
{
	class MapTileObject : public ModelObject
	{
	private:
		ILogger *_logger = getAppLoggerFactory() == nullptr ? nullptr : getAppLoggerFactory()->CreateLogger<MapTileObject*>();

	public:
		virtual ~MapTileObject()
		{
			delete _logger;
		}

		MapTileObject();

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
		Task *Load() override;

		void Draw(GameTime *gameTime) override;
	};
}
