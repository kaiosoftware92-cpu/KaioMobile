#pragma once

#include "../../Client.Main.Objects.ModelObject.h"
#include <vector>
#include <algorithm>
#include "stringhelper.h"

using namespace Client::Data::BMD;
using namespace Client::Main::Content;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Worlds::SelectWrold
{
	class WaterFallObject : public ModelObject
	{
	private:
		static constexpr float TEXTURE_SCROLL_SPEED = 0.5f;
		double _accumulatedTime = 0.0;
		std::vector<std::vector<BMDTexCoord>> _originalTexCoords;
	public:
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
		Task *Load() override;

		void Update(GameTime *gameTime) override;

		void Draw(GameTime *gameTime) override;
	};
}
