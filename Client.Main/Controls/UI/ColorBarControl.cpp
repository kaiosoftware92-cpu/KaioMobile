#include "ColorBarControl.h"

using namespace Client::Main::Controllers;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Controls::UI::Common
{

	float ColorBarControl::getPercentage() const
	{
		return Percentage;
	}

	void ColorBarControl::setPercentage(float value)
	{
		Percentage = value;
	}

	Color *ColorBarControl::getFillColor() const
	{
		return FillColor;
	}

	void ColorBarControl::setFillColor(Color *value)
	{
		FillColor = value;
	}

	ColorBarControl::ColorBarControl()
	{
		setAutoViewSize(false);
		setInteractive(false);
	}

	void ColorBarControl::Draw(GameTime *gameTime)
	{
		if (!getVisible() || getDisplayRectangle()->Width <= 0 || getDisplayRectangle()->Height <= 0)
		{
			return;
		}

		auto spriteBatch = GraphicsManager::getInstance()->getSprite();
		auto pixel = GraphicsManager::getInstance()->getPixel();
		auto fullRect = getDisplayRectangle();

		if (getBackgroundColor()->A > 0)
		{
			spriteBatch->Draw(pixel, fullRect, getBackgroundColor() * getAlpha());
		}

		if (getPercentage() > 0)
		{
			float clampedPercentage = Math::Clamp(getPercentage(), 0.0f, 1.0f);
			int fillWidth = static_cast<int>(fullRect->Width * clampedPercentage);

			if (fillWidth > 0)
			{
				Rectangle *fillRect = new Rectangle(fullRect->X, fullRect->Y, fillWidth, fullRect->Height);
				spriteBatch->Draw(pixel, fillRect, getFillColor() * getAlpha());

//C# TO C++ CONVERTER TODO TASK: A 'delete fillRect' statement was not added since fillRect was passed to a method or constructor. Handle memory management manually.
			}
		}

		DrawBorder();
	}
}
