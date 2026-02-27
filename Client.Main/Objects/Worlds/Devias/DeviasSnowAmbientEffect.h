#pragma once

#include "../../EffectObject.h"
#include <string>
#include <unordered_set>
#include <vector>
#include "stringhelper.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Objects::Worlds::Devias { class SnowParticle; }

using namespace Client::Main::Configuration;
using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Controls;
using namespace Client::Main::Graphics;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Worlds::Devias
{
	class DeviasSnowAmbientEffect final : public EffectObject
	{
	private:
		static constexpr float SpawnOffsetX = 850.0f;
		static constexpr float SpawnOffsetBack = 600.0f;
		static constexpr float SpawnOffsetForward = 1500.0f;
		static constexpr float SpawnHeightMin = 220.0f;
		static constexpr float SpawnHeightMax = 520.0f;
		static constexpr float InitialFillRatio = 0.65f;

		static constexpr int AlphaTestReference = 30;

		WalkableWorldControl *const _world;
		const float _spawnRate;
		const int _maxParticles;
		const float _minLifetime;
		const float _maxLifetime;
		const float _fadeInDuration;
		const float _fadeOutDuration;
		const float _minHorizontalSpeed;
		const float _maxHorizontalSpeed;
		const float _verticalSpeedRange;
		const float _driftStrength;
		const float _gravity;
		const float _groundFadeTime;
		const float _maxDistanceSq;
		const float _baseScale;
		const float _scaleVariance;
		const float _tiltStrength;
		const float _swayStrength;
		Vector2 *const _windBias;

		const std::vector<std::wstring> _texturePaths;
		std::vector<Texture2D*> _textures;
		std::vector<std::vector<VertexPositionColorTexture*>> _verticesPerTexture;
		std::vector<std::vector<short>> _indicesPerTexture;
		std::vector<int> _renderCounts;

//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private readonly List<SnowParticle> _particles = new();
		std::vector<SnowParticle> _particles = std::vector<SnowParticle>();
		float _spawnAccumulator = 0;
		float _time = 0;
		bool _needsInitialFill = true;

	private:
		class SnowParticle
		{
		public:
			Vector3 *Position;
			Vector3 *Velocity;
			float Age = 0;
			float Lifetime = 0;
			float Scale = 0;
			float RollAngle = 0;
			float RollSpeed = 0;
			float TiltPhase = 0;
			float TiltSpeed = 0;
			float SwayPhase = 0;
			float SwaySpeed = 0;
			float FadeIn = 0;
			float FadeOut = 0;
			float BaseAlpha = 0;
			bool Grounded = false;
			float GroundTimer = 0;
			unsigned char TextureSlot = 0;
			virtual ~SnowParticle()
			{
				delete Position;
				delete Velocity;
			}

		};

	public:
		DeviasSnowAmbientEffect(WalkableWorldControl *world, DeviasSnowEffectSettings *settings);

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async override Task LoadContent()
		Task *LoadContent() override;

		void Update(GameTime *gameTime) override;

	private:
		void ApplyAirForces(SnowParticle &particle, float dt);

		void EmitNewParticles(Vector3 *heroPosition, float dt);

	public:
		void Draw(GameTime *gameTime) override;

		virtual ~DeviasSnowAmbientEffect();

	private:
		void SpawnParticle(Vector3 *heroPosition);

		void PrefillParticles(Vector3 *heroPosition);

		void BuildGeometry();

		float ComputeAlpha(SnowParticle const particle);

		float RequestTerrainHeight(float x, float y, float fallback);

		void RemoveParticle(int index);

		static Texture2D *CreateMaskedTexture(Texture2D *source);

		static float RandomRange(float min, float max);
	};
}
