//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "TextBoxControl.h"

using namespace Client::Main::Controllers;
using namespace Client::Main::Graphics;
using namespace Client::Main::Helpers;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;
using namespace Microsoft::Xna::Framework::Input;

namespace Client::Main::Controls::UI::Common
{

	std::wstring TextBoxControl::getText() const
	{
		return _text->toString();
	}

	void TextBoxControl::setText(const std::wstring &value)
	{
		_text->clear();
		if (!value.empty())
		{
			_text->append(value.substr(0, std::min(value.length(), getMaxLength())));
		}
	}

	int TextBoxControl::getMaxLength() const
	{
		return MaxLength;
	}

	void TextBoxControl::setMaxLength(int value)
	{
		MaxLength = value;
	}

	std::wstring TextBoxControl::getPlaceholderText() const
	{
		return PlaceholderText;
	}

	void TextBoxControl::setPlaceholderText(const std::wstring &value)
	{
		PlaceholderText = value;
	}

	float TextBoxControl::getFontSize() const
	{
		return FontSize;
	}

	void TextBoxControl::setFontSize(float value)
	{
		FontSize = value;
	}

	Color *TextBoxControl::getTextColor() const
	{
		return TextColor;
	}

	void TextBoxControl::setTextColor(Color *value)
	{
		TextColor = value;
	}

	Color *TextBoxControl::getPlaceholderColor() const
	{
		return PlaceholderColor;
	}

	void TextBoxControl::setPlaceholderColor(Color *value)
	{
		PlaceholderColor = value;
	}

	Color *TextBoxControl::getBackgroundColor() const
	{
		return BackgroundColor;
	}

	void TextBoxControl::setBackgroundColor(Color *value)
	{
		BackgroundColor = value;
	}

	Color *TextBoxControl::getBorderColor() const
	{
		return BorderColor;
	}

	void TextBoxControl::setBorderColor(Color *value)
	{
		BorderColor = value;
	}

	Color *TextBoxControl::getFocusedBorderColor() const
	{
		return FocusedBorderColor;
	}

	void TextBoxControl::setFocusedBorderColor(Color *value)
	{
		FocusedBorderColor = value;
	}

	int TextBoxControl::getBorderThickness() const
	{
		return BorderThickness;
	}

	void TextBoxControl::setBorderThickness(int value)
	{
		BorderThickness = value;
	}

	int TextBoxControl::getPadding() const
	{
		return Padding;
	}

	void TextBoxControl::setPadding(int value)
	{
		Padding = value;
	}

	TextBoxControl::TextBoxControl()
	{
		setInteractive(true);
		setAutoViewSize(false);
		Point tempVar(200, 30);
		setViewSize(&tempVar);
		_previousKeyboardState = Keyboard::GetState();
	}

	void TextBoxControl::Update(GameTime *gameTime)
	{
		GameControl::Update(gameTime);

		if (_isFocused)
		{
			// Update cursor blink
			_cursorBlinkTimer += gameTime->ElapsedGameTime.TotalSeconds;
			if (_cursorBlinkTimer >= 0.5)
			{
				_cursorVisible = !_cursorVisible;
				_cursorBlinkTimer = 0;
			}

			// Handle keyboard input
			auto currentKeyboardState = Keyboard::GetState();
			auto pressedKeys = currentKeyboardState->GetPressedKeys();

			for (auto key : *pressedKeys)
			{
				if (_previousKeyboardState->IsKeyUp(key))
				{
					HandleKeyPress(key, currentKeyboardState);
				}
			}

			_previousKeyboardState = currentKeyboardState;
		}
	}

	void TextBoxControl::HandleKeyPress(Keys *key, KeyboardState *keyboardState)
	{
		bool shift = keyboardState->IsKeyDown(Keys->LeftShift) || keyboardState->IsKeyDown(Keys->RightShift);

		if (key == Keys->Back && _text->length() > 0)
		{
			_text->remove(_text->length() - 1, 1);
			return;
		}

		if (key == Keys->Delete)
		{
			_text->clear();
			return;
		}

		if (key == Keys->Enter || key == Keys->Escape)
		{
			_isFocused = false;
			return;
		}

		if (_text->length() >= getMaxLength())
		{
			return;
		}

		// Convert key to character
		std::optional<wchar_t> c = KeyToChar(key, shift);
		if (c)
		{
			_text->append(c.value());
		}
	}

	std::optional<wchar_t> TextBoxControl::KeyToChar(Keys *key, bool shift)
	{
		// Letters
		if (key >= Keys->A && key <= Keys->Z)
		{
			wchar_t baseChar = static_cast<wchar_t>(L'a' + (key - Keys->A));
			return shift ? std::make_optional(std::toupper(baseChar)) : std::make_optional(baseChar);
		}

		// Numbers
		if (key >= Keys->D0 && key <= Keys->D9)
		{
			if (shift)
			{
	//C# TO C++ CONVERTER TODO TASK: 'switch expressions' are not converted by C# to C++ Converter:
	//					return key switch
	//					{
	//						Keys.D1 => '!',
	//						Keys.D2 => '@',
	//						Keys.D3 => '#',
	//						Keys.D4 => '$',
	//						Keys.D5 => '%',
	//						Keys.D6 => '^',
	//						Keys.D7 => '&',
	//						Keys.D8 => '*',
	//						Keys.D9 => '(',
	//						Keys.D0 => ')',
	//						_ => null
	//					};
			}
			return std::make_optional(static_cast<wchar_t>(L'0' + (key - Keys->D0)));
		}

		// NumPad numbers
		if (key >= Keys->NumPad0 && key <= Keys->NumPad9)
		{
			return std::make_optional(static_cast<wchar_t>(L'0' + (key - Keys->NumPad0)));
		}

		// Special characters
	//C# TO C++ CONVERTER TODO TASK: 'switch expressions' are not converted by C# to C++ Converter:
	//			return key switch
	//			{
	//				Keys.Space => ' ',
	//				Keys.OemMinus => shift ? '_' : '-',
	//				Keys.OemPeriod => shift ? '>' : '.',
	//				Keys.OemComma => shift ? '<' : ',',
	//				_ => null
	//			};
	}

	bool TextBoxControl::OnClick()
	{
		_isFocused = true;

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
