#pragma once

#include "WorldObject.h"

using namespace Client::Main::Objects::Effects;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects
{
	class CursorObject : public WorldObject
	{
	public:
		float _visibleTime = 0.0f;

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
		Task *Load() override;

		void Update(GameTime *gameTime) override;

	protected:
		void OnPositionChanged() override;
	};
}
