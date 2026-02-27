//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "ElfBuffOrbitingLight.h"
#include "ElfBuffOrbTrail.h"
#include "../../MuGame.h"
#include "ElfBuffSparkle.h"

using namespace Client::Main::Models;
using namespace Client::Main::Objects::Player;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;
using namespace Client::Main::Controls;

namespace Client::Main::Objects::Effects
{

int ElfBuffOrbitingLight::_sparkleFrame = -1;
int ElfBuffOrbitingLight::_sparklesThisFrame = 0;

	std::wstring ElfBuffOrbitingLight::getTexturePath() const
	{
		return L"Effect/Shiny02.jpg";
	}

//C# TO C++ CONVERTER TODO TASK: Throw expressions are not converted by C# to C++ Converter:
//ORIGINAL LINE: public ElfBuffOrbitingLight(PlayerObject owner, float radius, float heightOffset, int orbitIndex = 0, int totalOrbits = 1)
	ElfBuffOrbitingLight::ElfBuffOrbitingLight(PlayerObject *owner, float radius, float heightOffset, int orbitIndex, int totalOrbits) : _owner((owner != nullptr) ? owner : throw std::invalid_argument("owner")), _trail(new ElfBuffOrbTrail(trailColor, 1.2f)), _baseRadius(MathF::Max(35.0f, radius)), _heightOffset(heightOffset), _orbitSpeed(MathHelper::Lerp(1.4f, 2.0f, static_cast<float>(MuGame::getRandom()->NextDouble()))), _verticalBobSpeed(MathHelper::Lerp(2.0f, 3.0f, static_cast<float>(MuGame::getRandom()->NextDouble()))), _verticalBobAmount(MathHelper::Lerp(25.0f, 45.0f, static_cast<float>(MuGame::getRandom()->NextDouble()))), _phaseOffset(MathHelper::TwoPi / totalOrbs * orbitIndex), _trailHue(MathHelper::Lerp(0.85f, 1.15f, static_cast<float>(MuGame::getRandom()->NextDouble()))), _reverseOrbit(orbitIndex % 2 == 1), _pulsePhase(MathHelper::TwoPi * static_cast<float>(MuGame::getRandom()->NextDouble())), _snakeYawSway(MathHelper::Lerp(0.25f, 0.55f, static_cast<float>(MuGame::getRandom()->NextDouble()))), _snakeYawFrequency(MathHelper::Lerp(0.8f, 1.6f, static_cast<float>(MuGame::getRandom()->NextDouble()))), _snakePitchAmplitude(MathHelper::Lerp(0.2f, 0.5f, static_cast<float>(MuGame::getRandom()->NextDouble()))), _snakePitchSpeed(MathHelper::Lerp(1.2f, 1.8f, static_cast<float>(MuGame::getRandom()->NextDouble()))), _radiusWobble(MathHelper::Lerp(8.0f, 14.0f, static_cast<float>(MuGame::getRandom()->NextDouble()))), _snakePhaseOffset(MathHelper::TwoPi * static_cast<float>(MuGame::getRandom()->NextDouble())), _lightBaseRadius(MathHelper::Lerp(240.0f, 320.0f, static_cast<float>(MuGame::getRandom()->NextDouble()))), _lightRadiusJitter(MathHelper::Lerp(24.0f, 48.0f, static_cast<float>(MuGame::getRandom()->NextDouble()))), _dynamicLight(new DynamicLight();
		_dynamicLight->setOwner(this);
		Vector3 tempVar(0.25f * _trailHue, lightGreen, 0.5f * _trailHue);
		_dynamicLight->setColor(&tempVar);
		_dynamicLight->setRadius(_lightBaseRadius);
		_dynamicLight->setIntensity(1.0f))
		{
		int totalOrbs = std::max(1, totalOrbits);

		// Visual setup
		setIsTransparent(true);
		setAffectedByTransparency(true);
		setBlendState(getBlendState()->Additive);
		setDepthState(DepthStencilState::DepthRead);
		BoundingBox tempVar2(new Vector3(-20.0f, -20.0f, -20.0f), new Vector3(20.0f, 20.0f, 20.0f));
		setBoundingBoxLocal(&tempVar2);
		setLightEnabled(true);
		setAlpha(1.0f);
		setScale(BaseOrbScale);

		// Distribute orbits evenly around the player
		_orbitAngle = _phaseOffset;

		// Randomize motion parameters for organic feel

		// Color variation - green to cyan range

		// Create smooth round trail with circular sprites
		Color *trailColor = new Color(static_cast<int>(100 * _trailHue), static_cast<int>(255 * MathHelper::Clamp(_trailHue, 0.9f, 1.1f)), static_cast<int>(180 * _trailHue));

		_trail->setSamplePoint([&] () {return GetCurrentOrbPosition();});
		_trail->setReferencePoint([&] () {return GetOwnerPosition();});

		float lightGreen = MathHelper::Clamp(0.85f * _trailHue, 0.6f, 1.1f);

		delete trailColor;
		}

	Vector3 *ElfBuffOrbitingLight::GetOwnerPosition()
	{
		if (_owner == nullptr || _owner->getStatus() == GameControlStatus::Disposed)
		{
			return Vector3::Zero;
		}

		return _owner->getWorldPosition()->Translation;
	}

	Vector3 *ElfBuffOrbitingLight::GetCurrentOrbPosition()
	{
		if (_owner == nullptr || _owner->getStatus() == GameControlStatus::Disposed)
		{
			return getPosition();
		}

		return _owner->getWorldPosition()->Translation + _orbitalOffset;
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *ElfBuffOrbitingLight::Load()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await SpriteObject::Load();
		getChildren()->Add(_trail);
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await _trail->Load();

		if (getWorld() == nullptr ? nullptr : getWorld()->getTerrain() != nullptr)
		{
			_dynamicLight->setPosition(GetCurrentOrbPosition());
			getWorld()->getTerrain()->AddDynamicLight(_dynamicLight);
		}
	}

	void ElfBuffOrbitingLight::Update(GameTime *gameTime)
	{
		if (!TrySyncOwner())
		{
			return;
		}

		float dt = static_cast<float>(gameTime->ElapsedGameTime.TotalSeconds);
		_time += dt;

		// Update orbit angle
		float direction = _reverseOrbit ? -1.0f : 1.0f;
		_orbitAngle += _orbitSpeed * direction * dt;

		// Calculate orbital offset with serpentine movement across a sphere
		float dynamicRadius = _baseRadius + MathF::Sin(_time * 1.6f + _phaseOffset) * _radiusWobble;
		float yawSway = MathF::Sin(_time * _snakeYawFrequency + _phaseOffset) * _snakeYawSway;
		float pitch = MathF::Sin(_time * _snakePitchSpeed + _snakePhaseOffset) * _snakePitchAmplitude;
		float yaw = _orbitAngle + yawSway;
		float verticalBob = MathF::Sin(_time * _verticalBobSpeed + _phaseOffset) * (_verticalBobAmount * 0.35f);

		Vector3 *directionVector = new Vector3(MathF::Cos(yaw) * MathF::Cos(pitch), MathF::Sin(yaw) * MathF::Cos(pitch), MathF::Sin(pitch));

		// Store orbital offset for use in GetCurrentOrbPosition and drawing
		_orbitalOffset = directionVector * dynamicRadius + new Vector3(0.0f, 0.0f, _heightOffset + verticalBob);

		// Set position to current world position (owner + offset)
		setPosition(_owner->getWorldPosition()->Translation + _orbitalOffset);

		// Pulsing glow effect
		float pulse = MathHelper::Lerp(PulseMin, PulseMax, 0.5f + 0.5f * MathF::Sin(_time * PulseSpeed + _pulsePhase));
		setAlpha(pulse);
		setScale(BaseOrbScale * MathHelper::Lerp(0.85f, 1.15f, pulse));

		// Dynamic light color that shifts slightly
		float lightPulse = 0.5f + 0.5f * MathF::Sin(_time * 3.2f + _pulsePhase);
		setLight(new Vector3(0.3f + lightPulse * 0.2f, 0.9f + lightPulse * 0.1f, 0.5f + lightPulse * 0.3f) * pulse);

		UpdateDynamicLight(pulse, lightPulse);

		// Spawn sparkles periodically
		_sparkleTimer += dt;
		if (_sparkleTimer >= SparkleInterval)
		{
			_sparkleTimer = 0.0f;
			SpawnSparkle();
		}

		SpriteObject::Update(gameTime);

		delete directionVector;
	}

	void ElfBuffOrbitingLight::SpawnSparkle()
	{
		if (getWorld() == nullptr || getStatus() != GameControlStatus::Ready || getHidden())
		{
			return;
		}

		// 50% chance to spawn a sparkle each interval
		if (MuGame::getRandom()->NextDouble() > 0.5)
		{
			return;
		}

		int frame = MuGame::getFrameIndex();
		if (frame != _sparkleFrame)
		{
			_sparkleFrame = frame;
			_sparklesThisFrame = 0;
		}
		if (_sparklesThisFrame >= MaxSparklesPerFrame)
		{
			return;
		}
		_sparklesThisFrame++;

		auto sparkle = ElfBuffSparkle::Rent(GetCurrentOrbPosition(), _trailHue);
		getWorld()->getObjects()->Add(sparkle);
		if (sparkle->getStatus() == GameControlStatus::NonInitialized)
		{
			_ = sparkle->Load();
		}
	}

	float ElfBuffOrbitingLight::getDepth() const
	{
		return getPosition()->Y + getPosition()->Z + 400.0f;
	}

	bool ElfBuffOrbitingLight::TrySyncOwner()
	{
		if (_owner == nullptr || _owner->getStatus() == GameControlStatus::Disposed || _owner->getWorld() == nullptr)
		{
			RemoveSelf();
			return false;
		}

		bool hide = _owner->getHidden() || _owner->getIsDead() || _owner->getStatus() != GameControlStatus::Ready;
		setHidden(hide);
		_trail->setHidden(hide);
		if (hide && _dynamicLight != nullptr)
		{

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
