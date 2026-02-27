#pragma once

#include "../../Client.Main.Objects.ModelObject.h"

using namespace Client::Main::Content;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Worlds::Noria
{
	/// <summary>
	/// Represents a flying butterfly in the Noria world.
	/// Uses 3D velocity-based physics with vertical flutter for realistic flight behavior.
	/// </summary>
	class ButterflyObject : public ModelObject
	{
	private:
		float Velocity = 0;
		int SubType = 0;

		Random *_random = new Random();
		float _timer = 0;
		float _baseSpeed = 0;
		float _directionChangeTimer = 0;
		float _verticalFlutterPhase = 0;

		// 3D VELOCITY SYSTEM (includes vertical movement)
		Vector3 *_currentVelocity; // Actual 3D velocity with momentum
		Vector3 *_desiredDirection; // Target direction (normalized, includes Z)
		float _currentSpeed = 0;
		float _targetSpeed = 0;
		float _targetHeight = 0; // Target height above terrain
		float _flutterOffset = 0; // Sinusoidal vertical flutter

		static constexpr float DirectionChangeInterval = 0.3f; // Change direction every 0.3 seconds (extremely frequent!)
		static constexpr float SteeringSpeed = 2.5f; // How fast butterfly can change direction
		static constexpr float RotationSpeed = 5.0f; // How fast visual model rotates (very fast)
		static constexpr float FlutterStrength = 12.0f; // Vertical flutter amplitude
		static constexpr float FlutterFrequency = 5.0f; // Wing flapping speed (very fast)
		static constexpr float MinSpeedMultiplier = 1.5f; // Faster baseline
		static constexpr float MaxSpeedMultiplier = 3.2f; // Faster max
		static constexpr float MinFlightHeight = 70.0f; // Very low minimum height
		static constexpr float MaxFlightHeight = 160.0f; // Lower maximum height

		// Legacy properties for compatibility
	public:
		virtual ~ButterflyObject()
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

		ButterflyObject();

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
		Task *Load() override;

		void Update(GameTime *gameTime) override;

		/// <summary>
		/// Updates desired flight direction and vertical behavior.
		/// Butterflies fly more chaotically than fish with frequent direction changes.
		/// </summary>
		void UpdateMovement(GameTime *gameTime, Vector3 *heroPosition, float terrainHeight);

		/// <summary>
		/// Returns distance from hero (used by ButterflyManager for despawning)
		/// </summary>
		float GetDistanceFromHero(Vector3 *heroPosition);

		/// <summary>
		/// Applies velocity-based 3D movement with vertical flutter.
		/// Maintains height constraints (50-300 above terrain).
		/// </summary>
		void ApplyMovement(GameTime *gameTime, float terrainHeight);

		void Draw(GameTime *gameTime) override;
	};
}
