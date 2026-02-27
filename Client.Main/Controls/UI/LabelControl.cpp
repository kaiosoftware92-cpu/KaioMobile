//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "LabelControl.h"
#include "../../Constants.h"

using namespace Client::Main::Controllers;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Controls::UI
{

	Matrix *MatrixExtensions::CreateSkew(float skewX, float skewY)
	{
		// Creates a 2D skew matrix.
		return new Matrix(1, skewY, 0, 0, skewX, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1);
	}

	bool LabelControl::getIsBold() const
	{
		return IsBold;
	}

	void LabelControl::setIsBold(bool value)
	{
		IsBold = value;
	}

	bool LabelControl::getIsItalic() const
	{
		return IsItalic;
	}

	void LabelControl::setIsItalic(bool value)
	{
		IsItalic = value;
	}

	bool LabelControl::getHasShadow() const
	{
		return HasShadow;
	}

	void LabelControl::setHasShadow(bool value)
	{
		HasShadow = value;
	}

	bool LabelControl::getHasUnderline() const
	{
		return HasUnderline;
	}

	void LabelControl::setHasUnderline(bool value)
	{
		HasUnderline = value;
	}

	float LabelControl::getShadowOpacity() const
	{
		return ShadowOpacity;
	}

	void LabelControl::setShadowOpacity(float value)
	{
		ShadowOpacity = value;
	}

	Vector2 *LabelControl::getShadowOffset() const
	{
		return ShadowOffset;
	}

	void LabelControl::setShadowOffset(Vector2 *value)
	{
		ShadowOffset = value;
	}

	Color *LabelControl::getShadowColor() const
	{
		return ShadowColor;
	}

	void LabelControl::setShadowColor(Color *value)
	{
		ShadowColor = value;
	}

	float LabelControl::getBoldStrength() const
	{
		return BoldStrength;
	}

	void LabelControl::setBoldStrength(float value)
	{
		BoldStrength = value;
	}

	bool LabelControl::getUseManualPosition() const
	{
		return UseManualPosition;
	}

	void LabelControl::setUseManualPosition(bool value)
	{
		UseManualPosition = value;
	}

	bool LabelControl::getUseControlSizeBackground() const
	{
		return UseControlSizeBackground;
	}

	void LabelControl::setUseControlSizeBackground(bool value)
	{
		UseControlSizeBackground = value;
	}

	std::wstring LabelControl::getText() const
	{
		return _text;
	}

	void LabelControl::setText(const std::wstring &value)
	{
		if (_text != value)
		{
			_text = value;
			OnChangeText();
		}
	}

	std::vector<std::any> LabelControl::getTextArgs() const
	{
		return _textArgs;
	}

	void LabelControl::setTextArgs(const std::vector<std::any> &value)
	{
		if (_textArgs != value)
		{
			_textArgs = value;
			OnChangeText();
		}
	}

	float LabelControl::getFontSize() const
	{
		return _fontSize;
	}

	void LabelControl::setFontSize(float value)
	{
		if (_fontSize != value)
		{
			_fontSize = value;
			OnChangeText();
		}
	}

	float LabelControl::getAlpha() const
	{
		return Alpha;
	}

	void LabelControl::setAlpha(float value)
	{
		Alpha = value;
	}

	Color *LabelControl::getTextColor() const
	{
		return TextColor;
	}

	void LabelControl::setTextColor(Color *value)
	{
		TextColor = value;
	}

	HorizontalAlign LabelControl::getTextAlign() const
	{
		return TextAlign;
	}

	void LabelControl::setTextAlign(HorizontalAlign value)
	{
		TextAlign = value;
	}

	void LabelControl::Draw(GameTime *gameTime)
	{
		if (!getVisible() || _renderedText.empty() || GraphicsManager::getInstance()->getFont() == nullptr)
		{
			return;
		}

		auto sb = GraphicsManager::getInstance()->getSprite();
		auto font = GraphicsManager::getInstance()->getFont();

		Vector2 *textPosition = getDisplayRectangle()->Location.ToVector2();

		auto baseTextSize = font->MeasureString(_renderedText) * _scaleFactor;
		auto totalTextWidth = static_cast<int>(std::ceil(baseTextSize->X));
		auto totalTextHeight = static_cast<int>(std::ceil(baseTextSize->Y));

		if (getHasShadow())
		{
			totalTextWidth += static_cast<int>(std::ceil(std::abs(getShadowOffset()->X)));
			totalTextHeight += static_cast<int>(std::ceil(std::abs(getShadowOffset()->Y)));
		}

		if (getIsBold())
		{
			totalTextWidth += static_cast<int>(std::ceil(getBoldStrength() * 2));
			totalTextHeight += static_cast<int>(std::ceil(getBoldStrength() * 2));
		}

		if (getBackgroundColor()->A > 0)
		{
			int bgWidth = totalTextWidth + getPadding().Left + getPadding().Right;
			int bgHeight = totalTextHeight + getPadding().Top + getPadding().Bottom;

			if (getUseControlSizeBackground())
			{
				bgWidth = getControlSize()->X + getPadding().Left + getPadding().Right;
				bgHeight = getControlSize()->Y + getPadding().Top + getPadding().Bottom;
			}

			auto backgroundRect = new Rectangle(static_cast<int>(textPosition->X - getPadding().Left), static_cast<int>(textPosition->Y - getPadding().Top), bgWidth, bgHeight);
			sb->Draw(GraphicsManager::getInstance()->getPixel(), backgroundRect, getBackgroundColor() * getAlpha());

//C# TO C++ CONVERTER TODO TASK: A 'delete backgroundRect' statement was not added since backgroundRect was passed to a method or constructor. Handle memory management manually.
		}


//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
