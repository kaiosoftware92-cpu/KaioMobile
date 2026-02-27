//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "ButterflyObject.h"

using namespace Client::Main::Content;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Worlds::Noria
{

	Vector3 *ButterflyObject::getDirection() const
	{
		return _desiredDirection;
	}

	void ButterflyObject::setDirection(Vector3 *value)
	{
		_desiredDirection = value->LengthSquared() > 0.001f ? Vector3::Normalize(value) : value;
	}

	float ButterflyObject::getVelocity() const
	{
		return Velocity;
	}

	void ButterflyObject::setVelocity(float value)
	{
		Velocity = value;
	}

	float ButterflyObject::getTimer() const
	{
		return _timer;
	}

	void ButterflyObject::setTimer(float value)
	{
		_timer = value;
	}

	int ButterflyObject::getSubType() const
	{
		return SubType;
	}

	void ButterflyObject::setSubType(int value)
	{
		SubType = value;
	}

	ButterflyObject::ButterflyObject()
	{
		_timer = static_cast<float>(_random->NextDouble() * MathF::PI * 2);
		_verticalFlutterPhase = static_cast<float>(_random->NextDouble() * MathF::PI * 2);
		_baseSpeed = 60.0f + static_cast<float>(_random->NextDouble()) * 40.0f; // 60-100 units/sec (much faster)
		_currentSpeed = _baseSpeed;
		_targetSpeed = _baseSpeed;
		// Scale is set by ButterflyManager during spawn (random 2.0-2.4)
		setAlpha(1.0f);
		setLightEnabled(false);
		setBlendState(getBlendState()->AlphaBlend);
		setIsTransparent(true);
		setDepthState(DepthStencilState::DepthRead);
		_directionChangeTimer = 0.0f;
		_flutterOffset = 0.0f;

		// Initialize velocity system
		_currentVelocity = Vector3::Zero;
		_desiredDirection = Vector3::Zero;
		_targetHeight = MinFlightHeight + static_cast<float>(_random->NextDouble()) * (MaxFlightHeight - MinFlightHeight);

		setSubType(0);
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *ButterflyObject::Load()
	{
		if (getStatus() != GameControlStatus::NonInitialized)
		{
			return;
		}

		auto modelPath = L"Object1/Butterfly01.bmd";
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(modelPath));

		if (getModel() != nullptr)
		{
			setCurrentAction(0);
			setAnimationSpeed(15.0f); // Very fast wing flapping
		}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await ModelObject::Load();

		// Initialize velocity to match initial angle
		float angleRad = getAngle()->Z;
		_desiredDirection = new Vector3(MathF::Cos(angleRad), MathF::Sin(angleRad), 0.0f);
		_currentVelocity = _desiredDirection * _currentSpeed;
	}

	void ButterflyObject::Update(GameTime *gameTime)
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

	void ButterflyObject::UpdateMovement(GameTime *gameTime, Vector3 *heroPosition, float terrainHeight)
	{
		float deltaTime = static_cast<float>(gameTime->ElapsedGameTime.TotalSeconds);

		_timer += deltaTime;
		_verticalFlutterPhase += deltaTime * FlutterFrequency;
		_directionChangeTimer += deltaTime;

		// SPEED VARIATION - butterflies speed up and slow down constantly
		if (_random->NextDouble() < deltaTime * 1.5f) // Very frequent speed changes
		{
			float speedMultiplier = MinSpeedMultiplier + static_cast<float>(_random->NextDouble()) * (MaxSpeedMultiplier - MinSpeedMultiplier);
			_targetSpeed = _baseSpeed * speedMultiplier;
		}

		_currentSpeed = MathHelper::Lerp(_currentSpeed, _targetSpeed, MathHelper::Clamp(deltaTime * 1.2f, 0.0f, 1.0f));

		// MAJOR DIRECTION CHANGE - completely reorient butterfly
		if (_directionChangeTimer >= DirectionChangeInterval)
		{
			_directionChangeTimer = 0.0f;

			// COMPLETELY REPLACE direction with random new one
			float randomAngle = static_cast<float>(_random->NextDouble() * MathF::PI * 2.0f);
			Vector3 *newDirection = new Vector3(MathF::Cos(randomAngle), MathF::Sin(randomAngle), 0.0f);

			// Blend 70% new direction with 30% old for some continuity
			_desiredDirection = Vector3::Lerp(_desiredDirection, newDirection, 0.7f);
			if (_desiredDirection->LengthSquared() > 0.001f)
			{
				_desiredDirection = Vector3::Normalize(_desiredDirection);
			}

			// Also randomize target height
			_targetHeight = MinFlightHeight + static_cast<float>(_random->NextDouble()) * (MaxFlightHeight - MinFlightHeight);

//C# TO C++ CONVERTER TODO TASK: A 'delete newDirection' statement was not added since newDirection was passed to a method or constructor. Handle memory management manually.
		}

		// CONSTANT CHAOTIC NUDGES - frequent small direction changes (NO deltaTime multiply!)
		if (_random->NextDouble() < 0.5f) // 50% chance every frame at 60fps = 30 nudges/sec
		{
			float nudgeAngle = static_cast<float>(_random->NextDouble() * MathF::PI * 2.0f);
			Vector3 *nudge = new Vector3(MathF::Cos(nudgeAngle), MathF::Sin(nudgeAngle), 0.0f);

			// Add nudge with significant strength (NOT multiplied by deltaTime!)
			_desiredDirection = Vector3::Lerp(_desiredDirection, nudge, 0.15f); // 15% towards random direction
			if (_desiredDirection->LengthSquared() > 0.001f)
			{
				_desiredDirection = Vector3::Normalize(_desiredDirection);
			}

//C# TO C++ CONVERTER TODO TASK: A 'delete nudge' statement was not added since nudge was passed to a method or constructor. Handle memory management manually.
		}

		// VERTICAL FLUTTER - wing flapping causes up/down movement
		_flutterOffset = MathF::Sin(_verticalFlutterPhase) * FlutterStrength;

		// If desired direction is still zero, use current velocity direction
		if (_desiredDirection->LengthSquared() < 0.001f && _currentVelocity->LengthSquared() > 0.001f)
		{
			_desiredDirection = Vector3::Normalize(_currentVelocity);
		}
	}

	float ButterflyObject::GetDistanceFromHero(Vector3 *heroPosition)
	{
		Vector2 tempVar(getPosition()->X, getPosition()->Y);
		Vector2 tempVar2(heroPosition->X, heroPosition->Y);
		return Vector2::Distance(&tempVar, &tempVar2);
	}

	void ButterflyObject::ApplyMovement(GameTime *gameTime, float terrainHeight)
	{
		float deltaTime = static_cast<float>(gameTime->ElapsedGameTime.TotalSeconds);

		// Calculate target velocity (horizontal movement)
		Vector3 *targetVelocity = _desiredDirection * _currentSpeed;

		// Smoothly steer current velocity towards target velocity
		_currentVelocity = Vector3::Lerp(_currentVelocity, targetVelocity, MathHelper::Clamp(deltaTime * SteeringSpeed, 0.0f, 1.0f));

		// DYNAMIC ANIMATION SPEED - wings flap faster when flying faster
		float actualSpeed = _currentVelocity->Length();
		float speedRatio = actualSpeed / _baseSpeed;
		setAnimationSpeed(MathHelper::Clamp(10.0f + speedRatio * 8.0f, 8.0f, 20.0f)); // Much faster wing flapping!

		// Apply horizontal movement
		Vector3 tempVar(getPosition()->X + _currentVelocity->X * deltaTime, getPosition()->Y + _currentVelocity->Y * deltaTime, getPosition()->Z);

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
