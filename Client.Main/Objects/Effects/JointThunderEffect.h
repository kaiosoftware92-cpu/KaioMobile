#pragma once

#include "../SpriteObject.h"
#include <string>

using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Effects
{
	class JointThunderEffect : public SpriteObject
	{
	public:
		std::wstring getTexturePath() const override;

		JointThunderEffect();

		void Update(GameTime *gameTime) override;
	};
}
