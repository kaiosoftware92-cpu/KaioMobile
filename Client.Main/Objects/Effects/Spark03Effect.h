#pragma once

#include "../SpriteObject.h"
#include <string>

using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Effects
{
	class Spark03Effect : public SpriteObject
	{
	public:
		std::wstring getTexturePath() const override;

		Spark03Effect();

		void Update(GameTime *gameTime) override;
	};
}
