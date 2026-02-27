//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "FishObject.h"

using namespace Client::Main::Content;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Worlds::Atlans
{

	Vector3 *FishObject::getDirection() const
	{
		return _desiredDirection;
	}

	void FishObject::setDirection(Vector3 *value)
	{
		_desiredDirection = value->LengthSquared() > 0.001f ? Vector3::Normalize(value) : value;
	}

	float FishObject::getVelocity() const
	{
		return Velocity;
	}

	void FishObject::setVelocity(float value)
	{
		Velocity = value;
	}

	float FishObject::getTimer() const
	{
		return _timer;
	}

	void FishObject::setTimer(float value)
	{
		_timer = value;
	}

	int FishObject::getSubType() const
	{
		return SubType;
	}

	void FishObject::setSubType(int value)
	{
		SubType = value;
	}

	int FishObject::getLifeTime() const
	{
		return LifeTime;
	}

	void FishObject::setLifeTime(int value)
	{
		LifeTime = value;
	}

	FishObject::FishObject()
	{
		_timer = static_cast<float>(_random->NextDouble() * MathF::PI * 2); // Random phase for wander
		_baseSpeed = 30.0f + static_cast<float>(_random->NextDouble()) * 20.0f; // 30-50 units/sec
		_currentSpeed = _baseSpeed;
		_targetSpeed = _baseSpeed;
		// Scale is set by BoidManager during spawn (random 1.7-2.3)
		setAlpha(1.0f);
		setLightEnabled(false);
		setBlendState(getBlendState()->AlphaBlend);
		setIsTransparent(true);
		setDepthState(DepthStencilState::DepthRead);
		_targetHeight = SwimHeight;
		_directionChangeTimer = 0.0f;
		_wanderOffset = 0.0f;

		// Initialize velocity system
		_currentVelocity = Vector3::Zero;
		_desiredDirection = Vector3::Zero;

		setSubType(0);
		setLifeTime(0);
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *FishObject::Load()
	{
		if (getStatus() != GameControlStatus::NonInitialized)
		{
			return;
		}

		int fishModelIndex = getType() + 1;
		auto modelPath = StringHelper::formatSimple(L"Object8/Fish{0}.bmd", std::to_wstring(fishModelIndex)->PadLeft(2, L'0'));

//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(modelPath));

		if (getModel() != nullptr)
		{
			setCurrentAction(0);
			setAnimationSpeed(4.5f);
		}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await ModelObject::Load();

		// Initialize velocity to match initial angle
		float angleRad = getAngle()->Z;
		_desiredDirection = new Vector3(MathF::Cos(angleRad), MathF::Sin(angleRad), 0.0f);
		_currentVelocity = _desiredDirection * _currentSpeed;
	}

	void FishObject::Update(GameTime *gameTime)
	{
		if (getStatus() == GameControlStatus::NonInitialized)
		{
			_ = Load();
			return;
		}

		ModelObject::Update(gameTime);

		if (getStatus() != GameControlStatus::Ready)
		{
			return;
		}

		float deltaTime = static_cast<float>(gameTime->ElapsedGameTime.TotalSeconds);

		// Fade in alpha
		if (getAlpha() < 1.0f)
		{
			setAlpha(getAlpha() + deltaTime * 2.0f);
			if (getAlpha() > 1.0f)
			{
				setAlpha(1.0f);
			}
		}
	}

	void FishObject::UpdateMovement(GameTime *gameTime, Vector3 *heroPosition, float terrainHeight)
	{
		float deltaTime = static_cast<float>(gameTime->ElapsedGameTime.TotalSeconds);

		_timer += deltaTime;
		_directionChangeTimer += deltaTime;

		// Update target height
		_targetHeight = terrainHeight + SwimHeight;

		// SPEED VARIATION - fish speed up and slow down naturally
		// Change target speed periodically
		if (_random->NextDouble() < deltaTime * 0.3f) // 30% chance per second
		{
			float speedMultiplier = MinSpeedMultiplier + static_cast<float>(_random->NextDouble()) * (MaxSpeedMultiplier - MinSpeedMultiplier);
			_targetSpeed = _baseSpeed * speedMultiplier;
		}

		// Smoothly lerp current speed to target speed
		_currentSpeed = MathHelper::Lerp(_currentSpeed, _targetSpeed, MathHelper::Clamp(deltaTime * 0.5f, 0.0f, 1.0f));

		// Check distance from hero for despawn (handled by BoidManager)
		Vector2 *toHero = new Vector2(heroPosition->X - getPosition()->X, heroPosition->Y - getPosition()->Y);
		float distance = toHero->Length();

		// Build desired direction from behaviors
		Vector3 *behaviorInfluence = Vector3::Zero;

		// 1. Random wander - change direction periodically (main behavior)
		if (_directionChangeTimer >= DirectionChangeInterval)
		{
			_directionChangeTimer = 0.0f;
			float randomAngle = static_cast<float>(_random->NextDouble() * MathF::PI * 2.0f);
			// Gentle random influence for smooth direction changes
			behaviorInfluence += new Vector3(MathF::Cos(randomAngle), MathF::Sin(randomAngle), 0.0f) * 0.8f; // REDUCED from 2.0f
		}

		// 2. SINUSOIDAL WANDER - adds natural curved swimming paths
		// Calculate perpendicular direction to current velocity for side-to-side movement
		if (_currentVelocity->LengthSquared() > 0.1f)
		{
			Vector3 *forward = Vector3::Normalize(_currentVelocity);
			Vector3 *perpendicular = new Vector3(-forward->Y, forward->X, 0.0f); // Rotate 90 degrees

			// Sinusoidal offset for smooth S-curves
			_wanderOffset = MathF::Sin(_timer * WanderFrequency) * WanderStrength;
			behaviorInfluence += perpendicular * _wanderOffset;

			delete perpendicular;
		}

		// Update desired direction (will be applied with steering in ApplyMovement)
		if (behaviorInfluence->LengthSquared() > 0.001f)
		{
			// Blend current desired direction with behavior influence
			_desiredDirection += behaviorInfluence * deltaTime;

			// Normalize to keep it as unit vector
			if (_desiredDirection->LengthSquared() > 0.001f)
			{
				_desiredDirection = Vector3::Normalize(_desiredDirection);
			}
		}

		// If desired direction is still zero, use current velocity direction
		if (_desiredDirection->LengthSquared() < 0.001f && _currentVelocity->LengthSquared() > 0.001f)
		{
			_desiredDirection = Vector3::Normalize(_currentVelocity);
		}

		delete toHero;
	}

	float FishObject::GetDistanceFromHero(Vector3 *heroPosition)
	{
		Vector2 tempVar(getPosition()->X, getPosition()->Y);
		Vector2 tempVar2(heroPosition->X, heroPosition->Y);
		return Vector2::Distance(&tempVar, &tempVar2);
	}


//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
