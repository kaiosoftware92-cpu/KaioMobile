#include "LevelUpFlare.h"

using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Effects
{

Random *const LevelUpFlare::_rng = new Random();

	std::wstring LevelUpFlare::getTexturePath() const
	{
		return L"Effect/Flare.jpg";
	}

	LevelUpFlare::LevelUpFlare(Vector3 *startPos)
	{
		setPosition(startPos);
		setIsTransparent(true);
		setBlendState(getBlendState()->Additive);
		setLightEnabled(false);

		float angle = static_cast<float>(_rng->NextDouble() * MathHelper::TwoPi);

		float horizontalSpeed = static_cast<float>(_rng->NextDouble() * 40 + 40);

		float upwardSpeed = static_cast<float>(_rng->NextDouble() * 100 + 150);

		_velocity = new Vector3(MathF::Cos(angle) * horizontalSpeed, MathF::Sin(angle) * horizontalSpeed, upwardSpeed);

		_life = _lifeTotal = static_cast<float>(_rng->NextDouble() * 1.5 + 2.5);
		_scale0 = static_cast<float>(_rng->NextDouble() * 1.2 + 1.0);
		setScale(_scale0);
	}

	void LevelUpFlare::Update(GameTime *gameTime)
	{
		SpriteObject::Update(gameTime);

		float dt = static_cast<float>(gameTime->ElapsedGameTime.TotalSeconds);
		setPosition(getPosition() + _velocity * dt);

		_velocity->Z -= 100.0f * dt;

		_life -= dt;
		if (_life <= 0.0f)
		{
			getWorld() == nullptr ? nullptr : getWorld()->RemoveObject(this);
			delete this;
			return;
		}

		float t = _life / _lifeTotal;

		if (t > 0.2f)
		{
			setAlpha(1.0f);
		}
		else
		{
			setAlpha(t / 0.2f);
		}

		setScale(_scale0 * (0.8f + t * 0.2f));
	}
}
