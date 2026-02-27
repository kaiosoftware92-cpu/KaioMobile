#pragma once

#include "../SpriteObject.h"
#include <string>

using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Effects
{
	class Flare01Effect : public SpriteObject
	{
	public:
		std::wstring getTexturePath() const override;

		Flare01Effect();
	};
}
