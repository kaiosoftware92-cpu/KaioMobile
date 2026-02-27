//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "TextFieldControl.h"
#include "../../Constants.h"
#include "../../MuGame.h"

using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Helpers;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;
using namespace Microsoft::Xna::Framework::Input;
using namespace Microsoft::Extensions::Logging;

namespace Client::Main::Controls::UI
{

std::type_info TextFieldControl::ControlType = typeof(TextFieldControl);

	TextFieldControl *TextFieldControl::Create()
	{
		return std::any_cast<TextFieldControl*>(Activator::CreateInstance(ControlType, true));
	}

const std::vector<std::wstring> TextFieldControl::s_nineSliceSuffixes = {L"01", L"02", L"03", L"04", L"05", L"06", L"07", L"08", L"09"};
ILogger *const TextFieldControl::_logger = MuGame::getAppLoggerFactory() == nullptr ? nullptr : MuGame::getAppLoggerFactory()->CreateLogger<TextFieldControl*>();

	TextFieldSkin TextFieldControl::getSkin() const
	{
		return Skin;
	}

	void TextFieldControl::setSkin(TextFieldSkin value)
	{
		Skin = value;
	}

	Color *TextFieldControl::getTextColor() const
	{
		return TextColor;
	}

	void TextFieldControl::setTextColor(Color *value)
	{
		TextColor = value;
	}

	float TextFieldControl::getFontSize() const
	{
		return FontSize;
	}

	void TextFieldControl::setFontSize(float value)
	{
		FontSize = value;
	}

	bool TextFieldControl::getIsFocused() const
	{
		return IsFocused;
	}

	void TextFieldControl::setIsFocused(bool value)
	{
		IsFocused = value;
	}

	std::wstring TextFieldControl::getLabel() const
	{
		return Label;
	}

	void TextFieldControl::setLabel(const std::wstring &value)
	{
		Label = value;
	}

	std::wstring TextFieldControl::getPlaceholder() const
	{
		return Placeholder;
	}

	void TextFieldControl::setPlaceholder(const std::wstring &value)
	{
		Placeholder = value;
	}

	std::wstring TextFieldControl::getValue() const
	{
		return _inputText->toString();
	}

	void TextFieldControl::setValue(const std::wstring &value)
	{
		_inputText->clear();
		_inputText->append((value != nullptr) ? value : L"");
		UpdateScrollOffset();
		MoveCursorToEnd();
	}

	bool TextFieldControl::getMaskValue() const
	{
		return MaskValue;
	}

	void TextFieldControl::setMaskValue(bool value)
	{
		MaskValue = value;
	}

	TextFieldControl::TextFieldControl()
	{
		setAutoViewSize(false);
		Point tempVar(176, 14);
		setViewSize(&tempVar);
		setInteractive(true);
		setIsFocused(false);
	}

	std::vector<std::wstring> TextFieldControl::GetPreloadTexturePaths()
	{
		if (getSkin() != TextFieldSkin::NineSlice)
		{
//C# TO C++ CONVERTER TODO TASK: C++ does not have an equivalent to the C# 'yield' keyword:
			yield break;
		}

		for (int i = 0; i < s_nineSliceSuffixes.size(); i++)
		{
//C# TO C++ CONVERTER TODO TASK: C++ does not have an equivalent to the C# 'yield' keyword:
			yield return StringHelper::formatSimple(L"Interface/GFx/textbg{0}.ozd", s_nineSliceSuffixes[i]);
		}
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *TextFieldControl::Load()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await UIControl::Load();

		if (getSkin() == TextFieldSkin::NineSlice)
		{
			for (int i = 0; i < s_nineSliceSuffixes.size(); i++)
			{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
				_nineSlice[i] = await TextureLoader::getInstance()->PrepareAndGetTexture(StringHelper::formatSimple(L"Interface/GFx/textbg{0}.ozd", s_nineSliceSuffixes[i]));
			}
		}
	}

	void TextFieldControl::OnFocus()
	{
		if (getIsFocused())
		{
			return;
		}
		UIControl::OnFocus();
		setIsFocused(true);
		_showCursor = true;
		_cursorBlinkTimer = 0;
		if (getScene() != nullptr)
		{
			getScene()->setFocusControl(this);
		}

		_logger == nullptr ? nullptr : _logger->LogDebug(L"TextFieldControl: OnFocus called. Subscribing to TextInput.");
	}

	void TextFieldControl::OnBlur()
	{
		if (!getIsFocused())
		{
			return;
		}
		UIControl::OnBlur();
		setIsFocused(false);
		_showCursor = false;
		_cursorBlinkTimer = 0;

		_logger == nullptr ? nullptr : _logger->LogDebug(L"TextFieldControl: OnBlur called. Unsubscribing from TextInput.");

	#if defined(ANDROID)
		AndroidKeyboard::TextInput -= OnTextInput;
		AndroidKeyboard->Hide();
	#endif
	}

	void TextFieldControl::Focus()
	{
		OnFocus();
	}

	void TextFieldControl::Blur()
	{
		OnBlur();
	}

	void TextFieldControl::MoveCursorToEnd()
	{
		UpdateScrollOffset();
		if (getIsFocused())
		{
			_showCursor = true;
			_cursorBlinkTimer = 0;
		}
	}

	void TextFieldControl::UpdateScrollOffset()
	{
		if (GraphicsManager::getInstance() == nullptr ? nullptr : GraphicsManager::getInstance()->getFont() == nullptr)
		{
			return;
		}

		float scaleFactor = getFontSize() / Constants::BASE_FONT_SIZE;
		auto textToDisplay = getMaskValue() ? std::wstring(L'*', _inputText->length()) : _inputText->toString();
		auto textWidth = GraphicsManager::getInstance()->getFont()->MeasureString(textToDisplay).X * scaleFactor;

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
