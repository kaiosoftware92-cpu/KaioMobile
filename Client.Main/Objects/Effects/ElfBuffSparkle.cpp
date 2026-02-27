#include "ElfBuffSparkle.h"
#include "../../MuGame.h"

using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Effects
{

ConcurrentBag<ElfBuffSparkle*> *const ElfBuffSparkle::_pool = new ConcurrentBag<ElfBuffSparkle*>();

	std::wstring ElfBuffSparkle::getTexturePath() const
	{
		return L"Effect/Shiny05.jpg";
	}

	ElfBuffSparkle::ElfBuffSparkle(Vector3 *startPosition, float hueShift, float customLifetime, std::optional<Vector3*> &customColor)
	{
		Reset(startPosition, hueShift, customLifetime, customColor);
	}

	ElfBuffSparkle *ElfBuffSparkle::Rent(Vector3 *startPosition, float hueShift, float customLifetime, std::optional<Vector3*> &customColor)
	{
		T sparkle;
		if (_pool->TryTake(sparkle))
		{
			sparkle->Reset(startPosition, hueShift, customLifetime, customColor);
			return sparkle;
		}

		return new ElfBuffSparkle(startPosition, hueShift, customLifetime, customColor);
	}

	void ElfBuffSparkle::Reset(Vector3 *startPosition, float hueShift, float customLifetime, std::optional<Vector3*> &customColor)
	{
		setPosition(startPosition);
		setAngle(Vector3::Zero);

		setIsTransparent(true);
		setAffectedByTransparency(true);
		setBlendState(getBlendState()->Additive);
		setDepthState(DepthStencilState::DepthRead);
		setLightEnabled(false);
		BoundingBox tempVar(Vector3::Zero, Vector3::Zero);
		setBoundingBoxLocal(&tempVar);
		setHidden(false);

		_age = 0.0f;

		_lifetime = customLifetime > 0 ? customLifetime : MathHelper::Lerp(0.4f, 0.8f, static_cast<float>(MuGame::getRandom()->NextDouble()));
		_initialScale = MathHelper::Lerp(0.7f, 1.3f, static_cast<float>(MuGame::getRandom()->NextDouble()));
		_rotationSpeed = MathHelper::Lerp(-6.0f, 6.0f, static_cast<float>(MuGame::getRandom()->NextDouble()));

		setScale(_initialScale);
		setAlpha(MathHelper::Lerp(0.75f, 1.0f, static_cast<float>(MuGame::getRandom()->NextDouble())));

		if (customColor)
		{
			setLight(customColor.value());
			setLightEnabled(true);
			setBlendState(getBlendState()->Additive);
		}
		else
		{
			setBlendState(getBlendState()->Additive);
		}

		float angle = static_cast<float>(MuGame::getRandom()->NextDouble() * MathHelper::TwoPi);
		float horizontalSpeed = MathHelper::Lerp(15.0f, 45.0f, static_cast<float>(MuGame::getRandom()->NextDouble()));
		float verticalSpeed = MathHelper::Lerp(20.0f, 60.0f, static_cast<float>(MuGame::getRandom()->NextDouble()));

		_velocity = new Vector3(MathF::Cos(angle) * horizontalSpeed, MathF::Sin(angle) * horizontalSpeed, verticalSpeed);
	}

	void ElfBuffSparkle::Update(GameTime *gameTime)
	{
		SpriteObject::Update(gameTime);

		if (getStatus() != GameControlStatus::Ready)
		{
			return;
		}

		float dt = static_cast<float>(gameTime->ElapsedGameTime.TotalSeconds);
		_age += dt;

		// Check lifetime
		if (_age >= _lifetime)
		{
			Recycle();
			return;
		}

		// Move with slight deceleration
		float t = _age / _lifetime;
		float speedMult = 1.0f - t * 0.6f;
		setPosition(getPosition() + _velocity * speedMult * dt);

		// Gentle gravity/float effect
		Vector3 tempVar(0, 0, -15.0f * dt);
		setPosition(getPosition() + &tempVar);

		// Fade out and shrink
		float fadeT = t * t; // Quadratic fade for smoother end
		setAlpha(MathHelper::Lerp(0.8f, 0.0f, fadeT));
		setScale(_initialScale * MathHelper::Lerp(1.0f, 0.3f, t));

		// Rotate
		Vector3 tempVar2(0, 0, _age * _rotationSpeed);
		setAngle(&tempVar2);
	}

	void ElfBuffSparkle::Recycle()
	{
		if (getParent() != nullptr)
		{
			getParent()->getChildren()->Detach(this);
		}
		else if (getWorld() != nullptr)
		{
			getWorld()->getObjects()->Detach(this);
		}

		setWorld(nullptr);
		setHidden(true);
		_pool->Add(this);
	}
}
