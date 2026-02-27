#pragma once

using namespace Client::Main::Controls;
using namespace Client::Main::Graphics;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Worlds
{
	class SelectCharacterWorld : public WorldControl
	{
	public:
		SelectCharacterWorld();

		void Update(GameTime *time) override;
	};
}
