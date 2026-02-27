#pragma once

#include "stringhelper.h"

using namespace Client::Main::Controls;
using namespace Client::Main::Graphics;
using namespace Microsoft::Extensions::Logging;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Input;

namespace Client::Main::Worlds
{
	class LoadWorld : public WorldControl
	{
	private:
		static ILogger *const _logger;

	public:
		LoadWorld();

	protected:
		void CreateMapTileObjects() override;

	public:
		void AfterLoad() override;

		void Update(GameTime *time) override;
	};
}
