#pragma once

#include "../../EffectObject.h"
#include <string>
#include <vector>

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Objects::Worlds::Noria { class LeafParticle; }

using namespace Client::Main::Configuration;
using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Controls;
using namespace Client::Main::Graphics;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Worlds::Noria
{
	class NoriaLeafAmbientEffect final : public EffectObject
	{
	private:
		static constexpr float SpawnOffsetX = 800.0f;
		static constexpr float SpawnOffsetBack = 500.0f;
		static constexpr float SpawnOffsetForward = 1400.0f;
		static constexpr float SpawnHeightMin = 200.0f;
		static constexpr float SpawnHeightMax = 450.0f;
		static constexpr float InitialFillRatio = 0.6f;
		static constexpr float HorizontalSpeedMultiplier = 0.4f;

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
		const std::wstring _texturePath;

//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private readonly List<LeafParticle> _particles = new();
		std::vector<LeafParticle> _particles = std::vector<LeafParticle>();
		Texture2D *_texture;
		std::vector<VertexPositionColorTexture*> _vertices;
		std::vector<short> _indices;
		float _spawnAccumulator = 0;
		bool _needsInitialFill = true;
		float _time = 0;

	private:
		class LeafParticle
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
			virtual ~LeafParticle()
			{
				delete Position;
				delete Velocity;
			}

		};

	public:
		NoriaLeafAmbientEffect(WalkableWorldControl *world, NoriaLeafEffectSettings *settings);

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async override Task LoadContent()
		Task *LoadContent() override;

		void Update(GameTime *gameTime) override;

	private:
		void ApplyAirForces(LeafParticle &particle, float dt);

		void EmitNewParticles(Vector3 *heroPosition, float dt);

	public:
		void Draw(GameTime *gameTime) override;

		virtual ~NoriaLeafAmbientEffect();

	private:
		void SpawnParticle(Vector3 *heroPosition);

		int BuildGeometry();

		float ComputeAlpha(LeafParticle const particle);

		void PrefillParticles(Vector3 *heroPosition);

		float RequestTerrainHeight(float x, float y, float fallback);

		void RemoveParticle(int index);

		static float RandomRange(float min, float max);
	};
}
