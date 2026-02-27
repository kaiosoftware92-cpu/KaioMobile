#pragma once

#include "UIControl.h"
#include <cmath>

using namespace Client::Main::Controllers;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Controls::UI::Common
{
	class ColorBarControl : public UIControl
	{
	private:
		float Percentage = 0;
		Color *FillColor = Color::Red;

	public:
		float getPercentage() const;
		void setPercentage(float value);
		Color *getFillColor() const;
		void setFillColor(Color *value);

		ColorBarControl();

		void Draw(GameTime *gameTime) override;
	};
}
