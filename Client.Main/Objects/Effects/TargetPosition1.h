#pragma once

#include "../SpriteObject.h"
#include <string>

using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Effects
{
	class TargetPosition1 : public SpriteObject
	{
	public:
		std::wstring getTexturePath() const override;


		TargetPosition1();

		void Update(GameTime *gameTime) override;
	};
}
