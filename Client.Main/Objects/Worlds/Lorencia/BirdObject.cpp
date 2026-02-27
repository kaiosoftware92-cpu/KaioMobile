//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "BirdObject.h"
#include "../../../Controls/WalkableWorldControl.h"
#include "../../../Controllers/SoundController.h"

using namespace Client::Main::Content;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Worlds::Lorencia
{

	Vector3 *BirdObject::getDirection() const
	{
		return _desiredDirection;
	}

	void BirdObject::setDirection(Vector3 *value)
	{
		_desiredDirection = value->LengthSquared() > 0.001f ? Vector3::Normalize(value) : value;
	}

	float BirdObject::getVelocity() const
	{
		return Velocity;
	}

	void BirdObject::setVelocity(float value)
	{
		Velocity = value;
	}

	float BirdObject::getTimer() const
	{
		return _timer;
	}

	void BirdObject::setTimer(float value)
	{
		_timer = value;
	}

	int BirdObject::getSubType() const
	{
		return SubType;
	}

	void BirdObject::setSubType(int value)
	{
		SubType = value;
	}

	BirdObject::BirdAIState BirdObject::getAIState() const
	{
		return _aiState;
	}

	BirdObject::BirdObject()
	{
		_timer = static_cast<float>(_random->NextDouble() * MathF::PI * 2);
		_baseSpeed = 600.0f + static_cast<float>(_random->NextDouble()) * 50.0f; // 100-150 units/sec (much faster!)
		_currentSpeed = _baseSpeed;
		_targetSpeed = _baseSpeed;
		// Scale is set by BirdManager during spawn
		setAlpha(1.0f);
		setLightEnabled(true); // Enable lighting for shadows
		setBlendState(getBlendState()->AlphaBlend);
		setIsTransparent(true);
		setRenderShadow(true);
		setDepthState(DepthStencilState::Default); // Use default depth state for proper rendering
		_directionChangeTimer = 0.0f;

		// Initialize velocity system
		_currentVelocity = Vector3::Zero;
		_desiredDirection = Vector3::Zero;
		_targetHeight = MinFlightHeight + static_cast<float>(_random->NextDouble()) * (MaxFlightHeight - MinFlightHeight);

		// Start in flying state
		_aiState = BirdAIState::Flying;
		_stateTimer = 0.0f;

		setSubType(0);
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *BirdObject::Load()
	{
		if (getStatus() != GameControlStatus::NonInitialized)
		{
			return;
		}

		auto modelPath = L"Object1/Bird01.bmd";
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(modelPath));

		if (getModel() != nullptr)
		{
			setCurrentAction(0);
			setAnimationSpeed(12.0f); // Wing flapping speed
		}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await ModelObject::Load();

		// Initialize velocity to match initial angle
		float angleRad = getAngle()->Z;
		_desiredDirection = new Vector3(MathF::Cos(angleRad), MathF::Sin(angleRad), 0.0f);
		_currentVelocity = _desiredDirection * _currentSpeed;
	}

	void BirdObject::Update(GameTime *gameTime)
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

	void BirdObject::UpdateMovement(GameTime *gameTime, Vector3 *heroPosition)
	{
		float deltaTime = static_cast<float>(gameTime->ElapsedGameTime.TotalSeconds);

		_timer += deltaTime;
		_stateTimer += deltaTime;
		_directionChangeTimer += deltaTime;

		Vector2 tempVar(getPosition()->X, getPosition()->Y);
		Vector2 tempVar2(heroPosition->X, heroPosition->Y);
		float distanceFromHero = Vector2::Distance(&tempVar, &tempVar2);

		// STATE MACHINE
		switch (_aiState)
		{
			case BirdAIState::Flying:
				UpdateFlyingState(deltaTime, distanceFromHero);
				break;

			case BirdAIState::Descending:
				UpdateDescendingState(deltaTime);
				break;

			case BirdAIState::OnGround:
				UpdateGroundState(deltaTime, heroPosition);
				break;

			case BirdAIState::Ascending:
				UpdateAscendingState(deltaTime);
				break;
		}
	}

	void BirdObject::UpdateFlyingState(float deltaTime, float distanceFromHero)
	{
		// Occasional chirping while flying
		if (_random->NextDouble() < deltaTime * 0.05f) // 5% chance per second
		{
			PlayBirdSound();
		}

		// Speed variation
		if (_random->NextDouble() < deltaTime * 0.5f)
		{
			float speedMultiplier = MinSpeedMultiplier + static_cast<float>(_random->NextDouble()) * (MaxSpeedMultiplier - MinSpeedMultiplier);
			_targetSpeed = _baseSpeed * speedMultiplier;
		}

		_currentSpeed = MathHelper::Lerp(_currentSpeed, _targetSpeed, MathHelper::Clamp(deltaTime * 0.8f, 0.0f, 1.0f));

		// Direction changes (less chaotic than butterflies)
		if (_directionChangeTimer >= DirectionChangeInterval)
		{
			_directionChangeTimer = 0.0f;
			float randomAngle = static_cast<float>(_random->NextDouble() * MathF::PI * 2.0f);
			Vector3 *newDirection = new Vector3(MathF::Cos(randomAngle), MathF::Sin(randomAngle), 0.0f);
			_desiredDirection = Vector3::Lerp(_desiredDirection, newDirection, 0.5f);
			if (_desiredDirection->LengthSquared() > 0.001f)
			{
				_desiredDirection = Vector3::Normalize(_desiredDirection);
			}

			// Change target height within flight range

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
