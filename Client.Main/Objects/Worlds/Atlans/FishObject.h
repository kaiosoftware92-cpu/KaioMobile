#pragma once

#include "../../Client.Main.Objects.ModelObject.h"
#include "stringhelper.h"

using namespace Client::Main::Content;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Worlds::Atlans
{
	/// <summary>
	/// Represents a swimming fish in the Atlans underwater world.
	/// Uses velocity-based physics with momentum for realistic swimming behavior.
	/// </summary>
	class FishObject : public ModelObject
	{
	private:
		float Velocity = 0;
		int SubType = 0;
		int LifeTime = 0;

		Random *_random = new Random();
		float _timer = 0;
		float _baseSpeed = 0; // Desired swimming speed
		float _targetHeight = 0;
		float _directionChangeTimer = 0;

		// NEW VELOCITY-BASED SYSTEM
		Vector3 *_currentVelocity; // ACTUAL velocity with momentum (units/sec)
		Vector3 *_desiredDirection; // Target direction (normalized) from Boid/behavior
		float _wanderOffset = 0; // Sinusoidal offset for curved swimming
		float _currentSpeed = 0; // Current speed (varies over time)
		float _targetSpeed = 0; // Target speed to lerp towards

		static constexpr float DirectionChangeInterval = 3.0f; // Change direction every 4 seconds
		static constexpr float SteeringSpeed = 1.2f; // How fast fish can change direction
		static constexpr float RotationSpeed = 2.0f; // How fast visual model rotates
		static constexpr float WanderStrength = 1.0f; // How much fish meanders (0 = straight, 1 = very curved)
		static constexpr float WanderFrequency = 1.5f; // How fast the meandering oscillates
		static constexpr float MinSpeedMultiplier = 1.2f; // Minimum speed
		static constexpr float MaxSpeedMultiplier = 2.4f; // Maximum speed

		static constexpr float SwimHeight = 80.0f; // Fixed swim height above terrain

		// Legacy properties for BoidManager compatibility
	public:
		virtual ~FishObject()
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
		int getLifeTime() const;
		void setLifeTime(int value);

		FishObject();

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
		Task *Load() override;

		void Update(GameTime *gameTime) override;

		/// <summary>
		/// Updates desired swimming direction based on behavior and environment.
		/// Called by BoidManager - modifies _desiredDirection, speed, and wander.
		/// Fish swim freely in random directions, not following the hero.
		/// </summary>
		void UpdateMovement(GameTime *gameTime, Vector3 *heroPosition, float terrainHeight);

		/// <summary>
		/// Returns distance from hero (used by BoidManager for despawning)
		/// </summary>
		float GetDistanceFromHero(Vector3 *heroPosition);

		/// <summary>
		/// Applies velocity-based movement with momentum and smooth rotation.
		/// Uses MU Online's isometric Direction system for correct visual orientation.
		/// </summary>
		void ApplyMovement(GameTime *gameTime);

		void Draw(GameTime *gameTime) override;
	};
}
