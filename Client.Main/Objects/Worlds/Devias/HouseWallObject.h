#pragma once

#include "../../Client.Main.Objects.ModelObject.h"
#include <cmath>
#include "stringhelper.h"

using namespace Client::Data;
using namespace Client::Main::Content;
using namespace Client::Main::Controls;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Worlds::Devias
{
	class HouseWallObject : public ModelObject
	{
		// Constants
	private:
		static constexpr float TARGET_ALPHA = 0.3f;
		static constexpr float FADE_SPEED = 0.3f;
		static constexpr float Y_PROXIMITY_THRESHOLD = 100.0f;
		static constexpr float ScaleLocation = 100.0f; // Conversion factor for player position

		// Flicker effect settings for mesh 3 when Type == 78
		static Random *const _rand;

		// State fields
		float _alpha = 1.0f;
		bool _isTransparent = false;

		bool _flickerEnabled = false;
		float _flickerAlpha = 1.0f;
		float _flickerStart = 1.0f;
		float _flickerTarget = 1.0f;
		float _flickerDur = 0.0f;
		float _flickerElapsed = 0.0f;

	public:
		bool getIsTransparent() const override;

		// Cannot be cached due to flicker animation and player-proximity fading
		bool getIsStaticForCaching() const override;

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
		Task *Load() override;

		void Update(GameTime *gameTime) override;

		void Draw(GameTime *gameTime) override;

		void DrawMesh(int mesh) override;
	};
}
