#pragma once

#include "../SpriteObject.h"
#include <string>

using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Effects
{
	/// <summary>
	/// Single additive spark flying away from the center and upward.
	/// Corrected for a Z-up coordinate system.
	/// </summary>
	class LevelUpFlare : public SpriteObject
	{
	private:
		static Random *const _rng;

		Vector3 *_velocity;
		float _life = 0;
		float _lifeTotal = 0;
		float _scale0 = 0;

	public:
		virtual ~LevelUpFlare()
		{
			delete _velocity;
		}

		std::wstring getTexturePath() const override;

		LevelUpFlare(Vector3 *startPos);
		void Update(GameTime *gameTime) override;
	};
}
