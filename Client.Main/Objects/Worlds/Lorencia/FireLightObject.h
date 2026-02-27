#pragma once

#include "../../Client.Main.Objects.ModelObject.h"
#include <vector>
#include <cmath>
#include "stringhelper.h"

using namespace Client::Data;
using namespace Client::Main::Content;
using namespace Client::Main::Controls;
using namespace Client::Main::Models;
using namespace Client::Main::Objects::Effects;
using namespace Microsoft::Extensions::Logging;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Worlds::Lorencia
{
	class FireLightObject : public ModelObject
	{
	private:
		static Random *const _random;

		// Lists of effects
		std::vector<FireHik01Effect*> _topFlames;
		std::vector<FireHik02Effect*> _middleFlames;
		std::vector<FireHik03Effect*> _baseFlames;
		DynamicLight *_dynamicLight;

		// A unique time offset for this specific fire instance.
		float _timeOffset = 0;

		float _baseHeight = 10.0f;
		Vector3 *_basePosition;

		// Parameters for simulating wind and scale changes
		std::vector<float> _individualWindTimes;
		std::vector<float> _individualWindStrengths;
		std::vector<float> _scaleOffsets;

		// Effect parameter constants
		static constexpr float MIN_ALPHA = 0.6f;
		static constexpr float MAX_ALPHA = 0.8f;
		static constexpr float WIND_CHANGE_SPEED = 0.4f;
		static constexpr float MAX_WIND_STRENGTH = 0.5f;
		static constexpr int FLAME_COUNT = 3;
		static constexpr float SCALE_CHANGE_SPEED = 0.9f;
		static constexpr float RANDOM_SCALE_INFLUENCE = 0.15f;
		static constexpr float OFFSET_Y = -5.0f;
		static constexpr float MIDDLE_FLAME_ADDITIONAL_Z = 18.0f;
		static constexpr float TOP_FLAME_ADDITIONAL_Z = 35.0f;

		// Effect colors
		Vector3 *const BaseFlameColor = new Vector3(1.0f, 0.45f, 0.15f);
		Vector3 *const MiddleFlameColor = new Vector3(1.0f, 0.65f, 0.25f);
		Vector3 *const TopFlameColor = new Vector3(1.0f, 0.75f, 0.35f);

		ILogger *_logger = ModelObject::getAppLoggerFactory() == nullptr ? nullptr : ModelObject::getAppLoggerFactory()->CreateLogger<ModelObject*>();

	public:
		FireLightObject();

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
		Task *Load() override;

		void Update(GameTime *gameTime) override;

	private:
		void UpdateDynamicLight(float intensity);

		Vector3 *GetLightAnchorWorld();

		void UpdateIndividualWindEffects(float time, float elapsed);

		float CalculateIndividualWindStrength(int index, float time);

		float CalculateBaseLuminosity(float time);

		Vector3 *CalculateIndividualFlameOffset(int index, float time, float baseFrequency, float amplitude);

		void UpdateFireEffects(float time, float baseLuminosity, float elapsed);

		float CalculateTurbulence(float time);

		float CalculateFlameScale(int index, float baseScale, float turbulence, float time);

		void UpdateBaseFlame(int index, float time, float baseLuminosity, float turbulence);

		void UpdateMiddleFlame(int index, float time, float baseLuminosity, float turbulence);

		void UpdateTopFlame(int index, float time, float baseLuminosity, float turbulence);

		float ClampAlpha(float alpha);

	public:
		virtual ~FireLightObject();
	};
}
