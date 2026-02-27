#pragma once

#include "../../Client.Main.Objects.ModelObject.h"
#include <vector>
#include <cmath>
#include <type_traits>

using namespace Client::Main::Content;
using namespace Client::Main::Controls;
using namespace Client::Main::Models;
using namespace Client::Main::Objects::Effects;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Worlds::Lorencia
{
	class DungeonGateObject : public ModelObject
	{
		// A single, static Random instance shared by all DungeonGateObject instances.
	private:
		static Random *const _random;

	private:
		class FlameSet
		{
		private:
			std::vector<FireHik01Effect*> TopFlames = std::vector<FireHik01Effect*>();
			std::vector<FireHik02Effect*> MiddleFlames = std::vector<FireHik02Effect*>();
			std::vector<FireHik03Effect*> BaseFlames = std::vector<FireHik03Effect*>();
			std::vector<float> IndividualWindTimes = std::vector<float>();
			std::vector<float> IndividualWindStrengths = std::vector<float>();
			std::vector<float> ScaleOffsets = std::vector<float>();
			Vector3 *BasePosition;
			float TimeOffset = 0;
			DynamicLight *Light = new DynamicLight {Color = new Vector3(1.0f, 0.7f, 0.4f), Radius = 400.0f, Intensity = 1.0f};

		public:
			std::vector<FireHik01Effect*> getTopFlames() const;
			std::vector<FireHik02Effect*> getMiddleFlames() const;
			std::vector<FireHik03Effect*> getBaseFlames() const;
			std::vector<float> getIndividualWindTimes() const;
			std::vector<float> getIndividualWindStrengths() const;
			std::vector<float> getScaleOffsets() const;
			Vector3 *getBasePosition() const;
			void setBasePosition(Vector3 *value);

			// Each flame set gets its own light and unique time offset.
			float getTimeOffset() const;
			void setTimeOffset(float value);
			DynamicLight *getLight() const;
		};

	private:
		FlameSet *_firstFlameSet;
		FlameSet *_secondFlameSet;
		float _baseHeight = 40.0f;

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

	public:
		DungeonGateObject();

	private:
		FlameSet *CreateFlameSet();

	public:
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
		Task *Load() override;

		void Update(GameTime *gameTime) override;

		// --- THE FIX: STEP 5 ---
		// Update now handles the dynamic light as well.
	private:
		void UpdateFlameSet(FlameSet *flameSet, float time);

		void UpdateDynamicLight(FlameSet *set, float intensity);

		Vector3 *GetFlameSetLightPosition(FlameSet *set);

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

		void UpdateIndividualWindEffects(FlameSet *flameSet, float time);

		float CalculateIndividualWindStrength(FlameSet *flameSet, int index, float time);

		float CalculateBaseLuminosity(float time);

		Vector3 *CalculateIndividualFlameOffset(FlameSet *flameSet, int index, float time, float baseFrequency, float amplitude);

		void UpdateFireEffects(FlameSet *flameSet, float time, float baseLuminosity);

		float CalculateTurbulence(float time);

		float CalculateFlameScale(FlameSet *flameSet, int index, float baseScale, float turbulence, float time);

		void UpdateBaseFlame(FlameSet *flameSet, int index, float time, float baseLuminosity, float turbulence);

		void UpdateMiddleFlame(FlameSet *flameSet, int index, float time, float baseLuminosity, float turbulence);

		void UpdateTopFlame(FlameSet *flameSet, int index, float time, float baseLuminosity, float turbulence);

		float ClampAlpha(float alpha);

	public:
		virtual ~DungeonGateObject();
	};
}
