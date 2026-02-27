#pragma once

#include "../SpriteControl.h"
#include <string>
#include "stringbuilder.h"

using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;
using namespace Client::Main::Controllers; // Dla GraphicsManager

namespace Client::Main::Controls::UI::Common
{
	class ButtonControl : public SpriteControl // Inherit from SpriteControl
	{
	private:
		float FontSize = 12.0f;
		Color *TextColor = Color::White;
		Color *HoverTextColor = Color::Yellow;
		Color *DisabledTextColor = Color::DarkGray;
		Color *HoverBackgroundColor = new Color(80, 80, 120, 200);
		Color *PressedBackgroundColor = new Color(60, 60, 100, 220);
		bool Enabled = true;
		int TextPaddingX = 2;
		int TextPaddingY = 1;

		std::wstring _text;
	public:
		virtual ~ButtonControl()
		{
			delete _font;
		}

		std::wstring getText() const;
		void setText(const std::wstring &value);

		float getFontSize() const;
		void setFontSize(float value);
		Color *getTextColor() const;
		void setTextColor(Color *value);
		Color *getHoverTextColor() const;
		void setHoverTextColor(Color *value);
		Color *getDisabledTextColor() const;
		void setDisabledTextColor(Color *value);
		Color *getHoverBackgroundColor() const;
		void setHoverBackgroundColor(Color *value);
		Color *getPressedBackgroundColor() const;
		void setPressedBackgroundColor(Color *value);
		bool getEnabled() const;
		void setEnabled(bool value);

	private:
		SpriteFont *_font;
		std::wstring _truncatedText;

	public:
		int getTextPaddingX() const;
		void setTextPaddingX(int value);
		int getTextPaddingY() const;
		void setTextPaddingY(int value);

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
		Task *Load() override;

	private:
		std::wstring TruncateTextToFit(const std::wstring &text, float maxWidth);

	public:
		void Update(GameTime *gameTime) override;

		void Draw(GameTime *gameTime) override;

		bool OnClick() override;

	protected:
		void OnScreenSizeChanged() override;
	};
}
