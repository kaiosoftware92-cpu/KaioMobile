#pragma once

#include "../SpriteObject.h"
#include <string>

using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Effects
{
	/// <summary>
	/// Periodic flash that hovers around a dropped item to make it easier to spot.
	/// </summary>
	class DroppedItemShineEffect : public SpriteObject
	{
	private:
		static constexpr float FlashDuration = 0.55f;
		static constexpr float MinInterval = 2.4f;
		static constexpr float MaxInterval = 4.2f;
		static constexpr float BaseScale = 0.65f;
		static constexpr float MaxScale = 1.1f;

		float _timeUntilNextFlash = 0;
		float _flashElapsed = 0;
		bool _isFlashing = false;
		Vector3 *_flashOffset;

	public:
		virtual ~DroppedItemShineEffect()
		{
			delete _flashOffset;
		}

		std::wstring getTexturePath() const override;

		DroppedItemShineEffect();

		void Update(GameTime *gameTime) override;

	private:
		void BeginFlash();

		void ScheduleNextFlash();

		Vector3 *PickLocalOffset();
	};
}
