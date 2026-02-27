#pragma once

#include "../../Client.Main.Objects.ModelObject.h"
#include "stringhelper.h"

using namespace Client::Data;
using namespace Client::Main::Content;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Worlds::Lorencia
{
	class GrassObject : public ModelObject
	{
	private:
		float _lastWindUpdate = 0;
		float _currentAngleX = 0.0f;
		float _currentAngleZ = 0.0f;
		float _targetAngleX = 0.0f;
		float _targetAngleZ = 0.0f;
		float _windTime = 0.0f;
		Vector2 *_windOffset;
		float _modelHeight = 1.0f;
		static constexpr float TERRAIN_OFFSET = -10.0f;

		static constexpr float WIND_UPDATE_INTERVAL = 32.0f;
		static constexpr float BASE_WIND_INTENSITY = 0.015f;
		static constexpr float WIND_SMOOTH_SPEED = 0.2f;
		static constexpr float WIND_WAVE_SPEED = 0.2f;
		static constexpr float MAX_ANGLE = 0.25f;
		static constexpr float RANDOM_INTENSITY = 0.25f;
		static constexpr float HEIGHT_INFLUENCE = 1.0f;
		static constexpr float HEIGHT_GRADIENT = 0.5f;

		Random *const _random;

	public:
		virtual ~GrassObject()
		{
			delete _windOffset;
			delete _random;
		}

		GrassObject();

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
		Task *Load() override;

	private:
		bool IsGroundCoverType();

		void AdjustGroundCoverHeight(float terrainHeight);

	public:
		void Update(GameTime *gameTime) override;

	private:
		void UpdateWindTarget(float deltaTime);

		void ApplyWindEffect();

	protected:
		void RecalculateWorldPosition() override;

	public:
		void Draw(GameTime *gameTime) override;
	};
}
