#pragma once

#include "../../Client.Main.Objects.ModelObject.h"
#include <optional>

using namespace Client::Data::BMD;
using namespace Client::Main::Models;
using namespace Client::Main::Objects::Player;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Worlds::Lorencia
{
	class RestPlaceObject : public ModelObject
	{
	private:
		static BMD *const _dummyBmd;

		bool isWaitingForPlayerArrival = false;
		Vector2 *targetTile;
		PlayerObject *targetPlayer;
		bool hasTriggeredRestAnimation = false;

	public:
		virtual ~RestPlaceObject()
		{
			delete targetTile;
			delete targetPlayer;
		}

		RestPlaceObject();

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
		Task *Load() override;

		void OnClick() override;

		void Update(GameTime *gameTime) override;

		void Draw(GameTime *gameTime) override;
	};
}
