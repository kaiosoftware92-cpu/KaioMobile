#pragma once

#include "../../Client.Main.Objects.ModelObject.h"
#include <cmath>

using namespace Client::Data;
using namespace Client::Main::Content;
using namespace Client::Main::Controls;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Worlds::Lorencia
{
	class CandleObject : public ModelObject
	{
	private:
		static Random *const _random;

		// The dynamic light source for this candle.
		DynamicLight *_dynamicLight;

		// A unique time offset to desynchronize the flicker between instances.
		float _timeOffset = 0;

		// A small height offset to place the light source where the flame is.
		float _flameHeight = 30.0f;

	public:
		CandleObject();

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
		Task *Load() override;

		void Update(GameTime *gameTime) override;

		/// <summary>
		/// Updates the position and intensity of the dynamic light source.
		/// </summary>
	private:
		void UpdateDynamicLight(float intensity);

		/// <summary>
		/// Calculates the flickering brightness of the candle flame based on time.
		/// </summary>
		float CalculateBaseLuminosity(float time);

	public:
		virtual ~CandleObject();
	};
}
