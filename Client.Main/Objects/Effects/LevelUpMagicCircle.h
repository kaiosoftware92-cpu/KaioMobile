#pragma once

#include "../SpriteObject.h"
#include <string>
#include <vector>

using namespace Client::Main::Controllers;
using namespace Client::Main::Graphics;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Effects
{
	/// <summary>
	/// Expanding golden circle rendered horizontally (flat on ground level).
	/// </summary>
	class LevelUpMagicCircle : public SpriteObject
	{
	private:
		static constexpr float _lifeTotal = 3.5f;
		float _life = _lifeTotal;

	public:
		std::wstring getTexturePath() const override;

		LevelUpMagicCircle(Vector3 *startPos);

		void Update(GameTime *gameTime) override;

		void Draw(GameTime *gameTime) override;
	};
}
