#pragma once

#include "../SpriteObject.h"
#include <string>

using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Effects
{
	class Lightning2Effect : public SpriteObject
	{
	public:
		std::wstring getTexturePath() const override;

		Lightning2Effect();

		void Update(GameTime *gameTime) override;
	};
}
