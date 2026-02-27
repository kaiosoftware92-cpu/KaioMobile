#pragma once

#include "../../Client.Main.Objects.ModelObject.h"
#include <vector>
#include <cmath>
#include <type_traits>

using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Controls;
using namespace Client::Main::Graphics;
using namespace Client::Main::Objects::Effects;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Worlds::Lorencia
{
	class BonfireObject : public ModelObject
	{
	private:
		static Random *const _random;

		std::vector<FireHik01Effect*> _topFlames;
		std::vector<FireHik02Effect*> _middleFlames;
		std::vector<FireHik03Effect*> _baseFlames;

		// The dynamic light source for this bonfire.
		DynamicLight *_dynamicLight;

		// A unique time offset for this bonfire instance.
		float _timeOffset = 0;

		float _baseHeight = 30.0f;
		Vector3 *_basePosition;
		std::vector<float> _individualWindTimes;
		std::vector<float> _individualWindStrengths;
		std::vector<float> _scaleOffsets;

		static constexpr float MIN_ALPHA = 0.6f;
		static constexpr float MAX_ALPHA = 0.8f;
		static constexpr float WIND_CHANGE_SPEED = 0.4f;
		static constexpr float MAX_WIND_STRENGTH = 0.5f;
		static constexpr int FLAME_COUNT = 3;

		static constexpr float SCALE_CHANGE_SPEED = 0.9f;
		static constexpr float RANDOM_SCALE_INFLUENCE = 0.15f;

		Vector3 *const BaseFlameColor = new Vector3(1.0f, 0.45f, 0.15f);
		Vector3 *const MiddleFlameColor = new Vector3(1.0f, 0.65f, 0.25f);
		Vector3 *const TopFlameColor = new Vector3(1.0f, 0.75f, 0.35f);

		// Sparks system - procedural rendering
		static constexpr int SPARK_COUNT = 8;
		std::vector<Vector3*> _sparkPositions;
		std::vector<Vector3*> _sparkVelocities;
		std::vector<float> _sparkLifetimes;
		std::vector<float> _sparkMaxLifetimes;

		// Smoke particle system - procedural texture, no external assets
		static constexpr int SMOKE_PARTICLE_COUNT = 10;
		std::vector<Vector3*> _smokePositions;
		std::vector<Vector3*> _smokeVelocities;
		std::vector<float> _smokeLives;
		std::vector<float> _smokeMaxLives;
		std::vector<float> _smokeScales;
		std::vector<float> _smokeRotations;

		// Shared procedural textures
		static Texture2D *_sparkTexture;
		static Texture2D *_smokeTexture;
		static Vector2 *_textureCenter;

	public:
		BonfireObject();

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
		Task *Load() override;

	private:
		static void GenerateProceduralTextures();

	public:
		void Update(GameTime *gameTime) override;

	private:
		void UpdateDynamicLight(float intensity);

		Vector3 *GetFlameLightPosition();

		template<typename T>
		static void AccumulateFlamePositions(IReadOnlyList<T> *flames, Vector3 *&sum, int &count)
		{
			static_assert(std::is_base_of<SpriteObject, T>::value, L"T must inherit from SpriteObject");

			for (int i = 0; i < flames->Count; i++)
			{
				auto flame = flames[i];
				if (flame == nullptr ? nullptr : flame->getStatus() == GameControlStatus::Ready)
				{
					sum += flame->getWorldPosition()->Translation;
					count++;
				}
			}
		}

		void UpdateIndividualWindEffects(float time);

		float CalculateIndividualWindStrength(int index, float time);

		float CalculateBaseLuminosity(float time);

		Vector3 *CalculateIndividualFlameOffset(int index, float time, float baseFrequency, float amplitude);

		void UpdateFireEffects(float time, float baseLuminosity);

		float CalculateTurbulence(float time);

		float CalculateFlameScale(int index, float baseScale, float turbulence, float time);

		void UpdateBaseFlame(int index, float time, float baseLuminosity, float turbulence);

		void UpdateMiddleFlame(int index, float time, float baseLuminosity, float turbulence);

		void UpdateTopFlame(int index, float time, float baseLuminosity, float turbulence);

		float ClampAlpha(float alpha);

		void UpdateSparks(float deltaTime, float time);

		void RespawnSpark(int index);

		void UpdateSmoke(float deltaTime, float time);

		void RespawnSmoke(int index);

	public:
		void DrawAfter(GameTime *gameTime) override;

	private:
		void DrawParticles();

	public:
		virtual ~BonfireObject();
	};
}
