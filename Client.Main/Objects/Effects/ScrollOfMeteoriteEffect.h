#pragma once

//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "../EffectObject.h"
#include <string>
#include <vector>

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Objects::Effects { class Particle; }

#nullable enable
using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Controls;
using namespace Client::Main::Graphics;
using namespace Client::Main::Helpers;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Effects
{
	/// <summary>
	/// Ultimate Meteorite visual effect: fiery descent with magical accents,
	/// massive impact with debris, shockwave, sparks fountain, and dynamic lighting.
	/// </summary>
	class ScrollOfMeteoriteEffect final : public EffectObject
	{
	private:
		static const std::wstring CoreTexturePath;
		static const std::wstring GlowTexturePath;
		static const std::wstring FireTexturePath;
		static const std::wstring SparkTexturePath;
		static const std::wstring RingTexturePath;

		static constexpr int MaxParticles = 180;
		static constexpr float DefaultDuration = 1.6f;
		static constexpr float StartHeight = 900.0f;
		static constexpr float ImpactHeightOffset = 35.0f;
		static constexpr float LateralOffset = 120.0f;
		static constexpr float TrailSpawnInterval = 0.008f;
		static constexpr float TailLength = 380.0f;
		static constexpr int TailSegments = 15;
		static constexpr float ParticleGravity = 600.0f;
		static constexpr float VisualScale = 15.0f;

		Vector3 *const _seedTarget;
		Vector3 *_targetPosition;
		Vector3 *_startPosition;
		Vector3 *_meteorPosition;
		Vector3 *_trailDirection;

		const float _duration;
		const float _fallDuration;
		const float _impactDuration;
		float _time = 0;
		float _impactAge = 0;
		float _trailSpawnTimer = 0;
		bool _positionsReady = false;
		bool _impactTriggered = false;

		SpriteBatch *_spriteBatch = nullptr!;
		Texture2D *_coreTexture = nullptr!;
		Texture2D *_glowTexture = nullptr!;
		Texture2D *_fireTexture = nullptr!;
		Texture2D *_sparkTexture = nullptr!;
		Texture2D *_ringTexture = nullptr!;

		const std::vector<Particle> _particles = std::vector<Particle>(MaxParticles);

		DynamicLight *const _meteorLight;
		DynamicLight *const _impactLight;
		DynamicLight *const _ambientLight;
		bool _lightsAdded = false;

		// Color palette
		Color *const _whiteHotCore = new Color(1.0f, 1.0f, 0.95f, 1.0f);
		Color *const _orangeCore = new Color(1.0f, 0.7f, 0.3f, 1.0f);
		Color *const _redFire = new Color(1.0f, 0.4f, 0.15f, 0.95f);
		Color *const _magicAccent = new Color(0.7f, 0.5f, 1.0f, 0.6f);
		Color *const _blueAccent = new Color(0.4f, 0.6f, 1.0f, 0.5f);
		Color *const _trailOrange = new Color(1.0f, 0.65f, 0.2f, 0.9f);
		Color *const _trailRed = new Color(1.0f, 0.35f, 0.1f, 0.85f);
		Color *const _impactWhite = new Color(1.0f, 0.95f, 0.85f, 1.0f);
		Color *const _impactOrange = new Color(1.0f, 0.55f, 0.2f, 1.0f);
		Color *const _debrisColor = new Color(0.85f, 0.7f, 0.5f, 0.9f);
		Color *const _smokeColor = new Color(0.35f, 0.32f, 0.3f, 0.7f);
		Color *const _shockwaveColor = new Color(1.0f, 0.8f, 0.5f, 0.8f);

	private:
		enum class ParticleKind : unsigned char
		{
			TrailSpark = 0,
			ImpactSpark = 1,
			Smoke = 2,
			Debris = 3,
			MagicTrail = 4
		};

	private:
		class Particle
		{
		public:
			Vector3 *Position;
			Vector3 *Velocity;
			float Life = 0;
			float MaxLife = 0;
			float Rotation = 0;
			float RotationSpeed = 0;
			float Scale = 0;
			ParticleKind Kind = static_cast<ParticleKind>(0);
			unsigned char ColorVariant = 0;
			virtual ~Particle()
			{
				delete Position;
				delete Velocity;
			}

		};

	public:
		ScrollOfMeteoriteEffect(Vector3 *targetPosition, float durationSeconds = DefaultDuration);

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task LoadContent()
		Task *LoadContent() override;

		void Update(GameTime *gameTime) override;

		void Draw(GameTime *gameTime) override;

	private:
		void DrawLayers();

		void DrawMeteorBody(float alpha);

		void DrawTail(float alpha);

		void DrawImpactEffects();

		void DrawParticles();

		void UpdateTrailParticles(float dt);

		void UpdateParticles(float dt);


//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
