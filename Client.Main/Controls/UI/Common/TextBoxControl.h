#pragma once

#include "../../GameControl.h"
#include <string>
#include <cctype>
#include <optional>
#include "stringbuilder.h"

using namespace Client::Main::Controllers;
using namespace Client::Main::Graphics;
using namespace Client::Main::Helpers;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;
using namespace Microsoft::Xna::Framework::Input;

namespace Client::Main::Controls::UI::Common
{
	/// <summary>
	/// A simple text input control for entering text.
	/// </summary>
	class TextBoxControl : public GameControl
	{
	private:
		int MaxLength = 50;
		std::wstring PlaceholderText = L"";
		float FontSize = 14.0f;
		Color *TextColor = Color::White;
		Color *PlaceholderColor = Color::Gray;
		Color *BackgroundColor = new Color(32, 32, 42, 200);
		Color *BorderColor = Color::Gray;
		Color *FocusedBorderColor = Color::Gold;
		int BorderThickness = 1;
		int Padding = 8;

		StringBuilder *_text = new StringBuilder();
		bool _isFocused = false;
		double _cursorBlinkTimer = 0;
		bool _cursorVisible = true;
		KeyboardState *_previousKeyboardState;

	public:
		virtual ~TextBoxControl()
		{
			delete _text;
			delete _previousKeyboardState;
		}

		std::wstring getText() const;
		void setText(const std::wstring &value);

		int getMaxLength() const;
		void setMaxLength(int value);
		std::wstring getPlaceholderText() const;
		void setPlaceholderText(const std::wstring &value);
		float getFontSize() const;
		void setFontSize(float value);
		Color *getTextColor() const;
		void setTextColor(Color *value);
		Color *getPlaceholderColor() const;
		void setPlaceholderColor(Color *value);
		Color *getBackgroundColor() const;
		void setBackgroundColor(Color *value);
		Color *getBorderColor() const;
		void setBorderColor(Color *value);
		Color *getFocusedBorderColor() const;
		void setFocusedBorderColor(Color *value);
		int getBorderThickness() const;
		void setBorderThickness(int value);
		int getPadding() const;
		void setPadding(int value);

		TextBoxControl();

		void Update(GameTime *gameTime) override;

	private:
		void HandleKeyPress(Keys *key, KeyboardState *keyboardState);

		std::optional<wchar_t> KeyToChar(Keys *key, bool shift);

	public:
		bool OnClick() override;

		void Draw(GameTime *gameTime) override;

	private:
		void DrawBorder(SpriteBatch *spriteBatch, Rectangle *rect, Color *color, int thickness);

	public:
		void Focus();

		void Unfocus();
	};
}
