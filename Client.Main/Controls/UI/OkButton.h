#pragma once

#include "SpriteControl.h"

using namespace Client::Main::Graphics;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;
using namespace Microsoft::Xna::Framework::Input;

namespace Client::Main::Controls::UI
{
	class OkButton : public SpriteControl
	{
	public:
		OkButton();

		void Update(GameTime *gameTime) override;
	};
}
