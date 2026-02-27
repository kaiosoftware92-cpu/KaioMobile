#pragma once

#include "../../Client.Main.Objects.ModelObject.h"
#include "stringhelper.h"

using namespace Client::Data;
using namespace Client::Main::Content;
using namespace Client::Main::Models;
using namespace Client::Main::Objects::Player;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Worlds::Noria
{
	class SitPlaceObject : public ModelObject
	{
	private:
		bool isActivated = false;
		Vector2 *targetTile;

	public:
		virtual ~SitPlaceObject()
		{
			delete targetTile;
		}

		SitPlaceObject();
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
		Task *Load() override;

		void OnClick() override;

		void Update(GameTime *gameTime) override;
	};
}
