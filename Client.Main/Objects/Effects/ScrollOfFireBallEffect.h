#pragma once

#include "../EffectObject.h"
#include <string>
#include <vector>

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Objects::Effects { class SparkParticle; }
namespace Client::Main::Objects::Effects { class FireBallCoreModel; }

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
	/// Fire Ball visual effect: red fire orb with tail, sparks, and dynamic lighting.
	/// </summary>
	class ScrollOfFireBallEffect final : public EffectObject
	{
	private:
		static const std::wstring CoreTexturePath;
		static const std::wstring GlowTexturePath;
		static const std::wstring TailTexturePath;
		static const std::wstring SparkTexturePath;

		static constexpr int MaxSparks = 48;
		static constexpr float DefaultSpeed = 1800.0f;
		static constexpr float ImpactDuration = 0.22f;
		static constexpr float TailLength = 220.0f;
		static constexpr int TailSegments = 6;
		static constexpr float SparkSpawnInterval = 0.015f;
		static constexpr float SparkGravity = 380.0f;
		static constexpr float VisualScale = 12.0f;

		Vector3 *const _startPosition;
		Vector3 *const _targetPosition;
		Vector3 *_currentPosition;
		Vector3 *_direction;

		const float _duration;
		const float _totalDuration;
		float _time = 0;
		float _impactAge = 0;
		bool _impactTriggered = false;
		float _spin = 0;
		float _sparkTimer = 0;

		SpriteBatch *_spriteBatch = nullptr!;
		Texture2D *_coreTexture = nullptr!;
		Texture2D *_glowTexture = nullptr!;
		Texture2D *_tailTexture = nullptr!;
		Texture2D *_sparkTexture = nullptr!;

		const std::vector<SparkParticle> _sparks = std::vector<SparkParticle>(MaxSparks);

		DynamicLight *const _ballLight;
		DynamicLight *const _impactLight;
		bool _lightsAdded = false;
		FireBallCoreModel *const _coreModel;

		Color *const _coreColor = new Color(1.0f, 0.25f, 0.1f, 1.0f);
		Color *const _glowColor = new Color(1.0f, 0.35f, 0.15f, 0.85f);
		Color *const _tailColor = new Color(1.0f, 0.55f, 0.2f, 0.9f);
		Color *const _sparkColor = new Color(1.0f, 0.45f, 0.18f, 1.0f);
		Color *const _smokeColor = new Color(0.35f, 0.2f, 0.2f, 0.7f);

	private:
		class SparkParticle
		{
		public:
			Vector3 *Position;
			Vector3 *Velocity;
			float Life = 0;
			float MaxLife = 0;
			float Rotation = 0;
			float Scale = 0;
			unsigned char Kind = 0;
			virtual ~SparkParticle()
			{
				delete Position;
				delete Velocity;
			}

		};

	public:
		ScrollOfFireBallEffect(Vector3 *startPosition, Vector3 *targetPosition, float speed = DefaultSpeed);

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task LoadContent()
		Task *LoadContent() override;

		void Update(GameTime *gameTime) override;

		void Draw(GameTime *gameTime) override;

	private:
		void DrawLayers();

		void DrawBall(float alpha);

		void DrawTail(float alpha);

		void DrawImpactFlash();

		void DrawSparks();

		void SpawnTrailSparks(float dt);

		void UpdateSparks(float dt);

		void UpdateDynamicLights();

		void TriggerImpact();

		void SpawnImpactSparks(int count);

		void SpawnSmoke(int count);

		int FindDeadSpark();

		static float RandomRange(float min, float max);

		static Vector3 *RandomJitter(float rangeX, float rangeY, float rangeZ);

		static Vector3 *RandomUnitVector3(float zMin, float zMax);

		void DrawSprite(Texture2D *texture, Vector3 *worldPos, Color *color, float rotation, Vector2 *scale, float scaleMultiplier = 1.0f);

		static float ComputeScreenScale(Vector3 *worldPos, float baseScale);

		void RemoveSelf();

	public:
		virtual ~ScrollOfFireBallEffect();
	};
}
