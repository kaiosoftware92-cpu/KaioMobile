#pragma once

#include "PlayerObject.h"

using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Player
{
	class HeroObject final : public PlayerObject
	{
	public:
		HeroObject(AppearanceData appearance);

		virtual ~HeroObject();
	};
}
