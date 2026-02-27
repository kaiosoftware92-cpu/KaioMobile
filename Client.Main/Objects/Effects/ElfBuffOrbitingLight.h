#pragma once

#include "../SpriteObject.h"
#include <string>

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Objects::Effects { class ElfBuffOrbTrail; }

using namespace Client::Main::Models;
using namespace Client::Main::Objects::Player;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;
using namespace Client::Main::Controls;

namespace Client::Main::Objects::Effects
{
	/// <summary>
	/// Glowing magical orb that orbits the player with a smooth round trail and sparkle effects.
	/// The orb stays rigidly attached to the player's position.
	/// </summary>
	class ElfBuffOrbitingLight : public SpriteObject
	{
	private:
		PlayerObject *const _owner;
		ElfBuffOrbTrail *const _trail;
		const float _baseRadius;
		const float _heightOffset;
		const float _orbitSpeed;
		const float _verticalBobSpeed;
		const float _verticalBobAmount;
		const float _phaseOffset;
		const float _trailHue;
		const bool _reverseOrbit;
		const float _pulsePhase;
		const float _snakeYawSway;
		const float _snakeYawFrequency;
		const float _snakePitchAmplitude;
		const float _snakePitchSpeed;
		const float _radiusWobble;
		const float _snakePhaseOffset;
		const float _lightBaseRadius;
		const float _lightRadiusJitter;
		DynamicLight *const _dynamicLight;

		float _orbitAngle = 0;
		float _time = 0;
		float _sparkleTimer = 0;
		float _currentLightIntensity = 1.0f;

		// Current orbital offset from owner (computed each frame)
		Vector3 *_orbitalOffset;

		// Visual parameters
		static constexpr float PulseSpeed = 4.5f;
		static constexpr float PulseMin = 0.7f;
			static constexpr float PulseMax = 1.15f;
			static constexpr float BaseOrbScale = 1.2f;
			static constexpr float SparkleInterval = 0.12f;
			static constexpr int MaxSparklesPerFrame = 12;
			static int _sparkleFrame;
			static int _sparklesThisFrame;

	public:
		std::wstring getTexturePath() const override;

//C# TO C++ CONVERTER TODO TASK: Throw expressions are not converted by C# to C++ Converter:
//ORIGINAL LINE: public ElfBuffOrbitingLight(PlayerObject owner, float radius, float heightOffset, int orbitIndex = 0, int totalOrbits = 1)
		ElfBuffOrbitingLight(PlayerObject *owner, float radius, float heightOffset, int orbitIndex = 0, int totalOrbits = 1);

		/// <summary>
		/// Gets the current world position of the owner/player.
		/// </summary>
	private:
		Vector3 *GetOwnerPosition();

		/// <summary>
		/// Gets the current world position of the orb based on owner's position + orbital offset.
		/// </summary>
		Vector3 *GetCurrentOrbPosition();

	public:
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
		Task *Load() override;

		void Update(GameTime *gameTime) override;

		private:
			void SpawnSparkle();

	public:
		float getDepth() const override;

	private:
		bool TrySyncOwner();

		void RemoveSelf();

		void UpdateDynamicLight(float pulse, float lightPulse);

	public:
		virtual ~ElfBuffOrbitingLight();
	};
}
