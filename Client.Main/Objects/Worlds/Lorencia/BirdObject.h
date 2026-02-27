#pragma once

#include "../../Client.Main.Objects.ModelObject.h"
#include <string>

using namespace Client::Main::Content;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Worlds::Lorencia
{
	/// <summary>
	/// Represents a flying bird in Lorencia world.
	/// Birds have 4 AI states: Flying (200-600 height), Descending, OnGround, Ascending
	/// Based on original client's MoveBird algorithm with BOID_FLY/DOWN/GROUND/UP states.
	/// </summary>
	class BirdObject : public ModelObject
	{
	private:
		float Velocity = 0;
		int SubType = 0;

		Random *_random = new Random();
		float _timer = 0;
		float _baseSpeed = 0;
		float _directionChangeTimer = 0;

		// 3D VELOCITY SYSTEM
		Vector3 *_currentVelocity;
		Vector3 *_desiredDirection;
		float _currentSpeed = 0;
		float _targetSpeed = 0;
		float _targetHeight = 0;

		// AI STATE SYSTEM
		BirdAIState _aiState = static_cast<BirdAIState>(0);
		float _stateTimer = 0; // Time spent in current state

		static constexpr float DirectionChangeInterval = 1.0f; // Change direction frequently for chaotic flight
		static constexpr float SteeringSpeed = 2.5f; // Fast steering for erratic movement
		static constexpr float RotationSpeed = 4.0f;
		static constexpr float MinSpeedMultiplier = 1.0f;
		static constexpr float MaxSpeedMultiplier = 1.3f;
		static constexpr float MinFlightHeight = 350.0f; // Birds fly high (original: 200-600)
		static constexpr float MaxFlightHeight = 450.0f;
		static constexpr float LandCheckDistance = 200.0f; // Start checking for landing at 200 units
		static constexpr float LandCheckMaxDistance = 400.0f; // Stop checking at 400 units
		static constexpr float VerticalLerpSpeed = 0.3f; // Moderate vertical movement
		static constexpr float GroundOffset = 65.0f; // Height above terrain when on ground (increased to prevent underground)

	public:
		enum class BirdAIState
		{
			Flying, // Normal flight at 200-600 height
			Descending, // Flying down to ground
			OnGround, // Resting on terrain
			Ascending // Taking off from ground
		};

		// Legacy properties
	public:
		virtual ~BirdObject()
		{
			delete _random;
			delete _currentVelocity;
			delete _desiredDirection;
		}

		Vector3 *getDirection() const;
		void setDirection(Vector3 *value);
		float getVelocity() const;
		void setVelocity(float value);
		float getTimer() const;
		void setTimer(float value);

		int getSubType() const;
		void setSubType(int value);
		BirdAIState getAIState() const;

		BirdObject();

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
		Task *Load() override;

		void Update(GameTime *gameTime) override;

		/// <summary>
		/// Updates bird behavior based on AI state and hero position.
		/// Birds periodically land when hero is at distance 200-400.
		/// </summary>
		void UpdateMovement(GameTime *gameTime, Vector3 *heroPosition);

	private:
		void UpdateFlyingState(float deltaTime, float distanceFromHero);

		void UpdateDescendingState(float deltaTime);

		void UpdateGroundState(float deltaTime, Vector3 *heroPosition);

		void UpdateAscendingState(float deltaTime);

		/// <summary>
		/// Returns distance from hero (used by BirdManager for despawning)
		/// </summary>
	public:
		float GetDistanceFromHero(Vector3 *heroPosition);

		/// <summary>
		/// Applies velocity-based movement with AI state-specific behavior.
		/// Uses World.Terrain.RequestTerrainHeight for accurate terrain elevation.
		/// </summary>
		void ApplyMovement(GameTime *gameTime);

		/// <summary>
		/// Plays random bird chirp sound with 3D positional audio
		/// Original: LoadWaveFile(SOUND_BIRD01/02, L"Data\\Sound\\aBird1.wav/aBird2.wav")
		/// </summary>
	private:
		void PlayBirdSound();

	public:
		void Draw(GameTime *gameTime) override;
	};
}
