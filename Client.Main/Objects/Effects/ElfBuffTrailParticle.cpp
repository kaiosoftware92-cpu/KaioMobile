#include "ElfBuffTrailParticle.h"
#include "../../MuGame.h"

using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Effects
{

	std::wstring ElfBuffTrailParticle::getTexturePath() const
	{
		return L"Effect/Shiny05.jpg";
	}

	ElfBuffTrailParticle::ElfBuffTrailParticle(Vector3 *position, float hueShift, float sizeMultiplier) : _lifetime(MathHelper::Lerp(0.6f, 1.2f, static_cast<float>(MuGame::getRandom()->NextDouble()))), _initialScale(MathHelper::Lerp(0.5f, 0.9f, static_cast<float>(MuGame::getRandom()->NextDouble())) * sizeMultiplier), _initialAlpha(MathHelper::Lerp(0.7f, 1.0f, static_cast<float>(MuGame::getRandom()->NextDouble()))), _drift(new Vector3(MathHelper::Lerp(-8.0f, 8.0f, static_cast<float>(MuGame::getRandom()->NextDouble())), MathHelper::Lerp(-8.0f, 8.0f, static_cast<float>(MuGame::getRandom()->NextDouble())), MathHelper::Lerp(-3.0f, 12.0f, static_cast<float>(MuGame::getRandom()->NextDouble()))))
	{
		setPosition(position);

		setIsTransparent(true);
		setAffectedByTransparency(true);
		setBlendState(getBlendState()->Additive);
		setDepthState(DepthStencilState::DepthRead);
		setLightEnabled(true);
		BoundingBox tempVar(Vector3::Zero, Vector3::Zero);
		setBoundingBoxLocal(&tempVar);

		// Randomize trail particle properties

		setScale(_initialScale);
		setAlpha(_initialAlpha);

		// Green-cyan light color
		float lightIntensity = MathHelper::Lerp(0.4f, 0.7f, static_cast<float>(MuGame::getRandom()->NextDouble()));
		Vector3 tempVar2(0.3f * hueShift * lightIntensity, 0.9f * lightIntensity, 0.6f * hueShift * lightIntensity);
		setLight(&tempVar2);

		// Slight random drift for organic feel
	}

	void ElfBuffTrailParticle::Update(GameTime *gameTime)
	{
		SpriteObject::Update(gameTime);

		if (getStatus() != GameControlStatus::Ready)
		{
			return;
		}

		float dt = static_cast<float>(gameTime->ElapsedGameTime.TotalSeconds);
		_age += dt;

		if (_age >= _lifetime)
		{
			Despawn();
			return;
		}

		float t = _age / _lifetime;

		// Gentle drift
		setPosition(getPosition() + _drift * dt * (1.0f - t));

		// Smooth fade out (ease out)
		float fadeT = 1.0f - (1.0f - t) * (1.0f - t);
		setAlpha(_initialAlpha * (1.0f - fadeT));

		// Slight size reduction
		setScale(_initialScale * MathHelper::Lerp(1.0f, 0.4f, t));

		// Dim the light as it fades
		setLight(getLight() * (1.0f - dt * 2.0f));
	}

	void ElfBuffTrailParticle::Despawn()
	{
		getWorld() == nullptr ? nullptr : getWorld()->RemoveObject(this);
	}
}
