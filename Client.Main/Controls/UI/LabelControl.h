#pragma once

#include "UIControl.h"
#include <string>
#include <vector>
#include <cmath>
#include <any>
#include "exceptionhelper.h"

using namespace Client::Main::Controllers;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Controls::UI
{
	class MatrixExtensions final
	{
		// Methods
	public:
		static Matrix *CreateSkew(float skewX, float skewY);
	};

	class LabelControl : public UIControl
	{
	private:
		bool IsBold = false;
		bool IsItalic = false;
		bool HasShadow = true;
		bool HasUnderline = false;
		float ShadowOpacity = 0.5f;
		Vector2 *ShadowOffset = new Vector2(1, 1);
		Color *ShadowColor = Color::Black;
		float BoldStrength = 0.5f;
		bool UseManualPosition = false;
		bool UseControlSizeBackground = false;
		float Alpha = 1.0f;
		Color *TextColor = Color::WhiteSmoke;
		HorizontalAlign TextAlign = HorizontalAlign::Left;

		// Fields
		std::wstring _text;
		std::vector<std::any> _textArgs = Array::Empty<std::any>();
		std::wstring _renderedText;
		float _fontSize = 12.0f;
		float _scaleFactor = 0;

		// Properties

		// New properties for text formatting
	public:
		bool getIsBold() const;
		void setIsBold(bool value);
		bool getIsItalic() const;
		void setIsItalic(bool value);
		bool getHasShadow() const;
		void setHasShadow(bool value);
		bool getHasUnderline() const;
		void setHasUnderline(bool value);
		float getShadowOpacity() const;
		void setShadowOpacity(float value);
		Vector2 *getShadowOffset() const;
		void setShadowOffset(Vector2 *value);
		Color *getShadowColor() const;
		void setShadowColor(Color *value);

		// Improved bold settings
		float getBoldStrength() const;
		void setBoldStrength(float value);

		bool getUseManualPosition() const;
		void setUseManualPosition(bool value);

		// When true, background size uses ControlSize instead of text dimensions
		bool getUseControlSizeBackground() const;
		void setUseControlSizeBackground(bool value);

		/// <summary>
		/// Text to display. Changing this recalculates the rendered text.
		/// </summary>
		std::wstring getText() const;
		void setText(const std::wstring &value);

		/// <summary>
		/// Format arguments.
		/// </summary>
		std::vector<std::any> getTextArgs() const;
		void setTextArgs(const std::vector<std::any> &value);

		/// <summary>
		/// Desired font size on screen.
		/// </summary>
		float getFontSize() const;
		void setFontSize(float value);

		float getAlpha() const;
		void setAlpha(float value);

		Color *getTextColor() const;
		void setTextColor(Color *value);
		HorizontalAlign getTextAlign() const;
		void setTextAlign(HorizontalAlign value);

		// Methods
		void Draw(GameTime *gameTime) override;

	private:
		void OnChangeText();

		std::wstring SafeFormat(const std::wstring &format, std::vector<std::any> &args);
	};
}
