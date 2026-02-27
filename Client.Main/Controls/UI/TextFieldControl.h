#pragma once

#include "IUiTexturePreloadable.h"
#include "UIControl.h"
#include <string>
#include <vector>
#include <cctype>
#include <any>
#include <typeinfo>
#include "stringhelper.h"
#include "stringbuilder.h"
#include "tangible_event.h"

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
	enum class TextFieldSkin
	{
		Flat,
		NineSlice
	};

	class TextFieldControl : public UIControl, public IUiTexturePreloadable
	{
	private:
		TextFieldSkin Skin = TextFieldSkin::Flat;
		Color *TextColor = Color::White;
		float FontSize = 12.0f;
		bool IsFocused = false;
		std::wstring Label;
		std::wstring Placeholder;
		bool MaskValue = false;

	public:
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
		static std::type_info ControlType;

		virtual ~TextFieldControl()
		{
			delete _inputText;
		}

		static TextFieldControl *Create();

	protected:
		StringBuilder *const _inputText = new StringBuilder();
	private:
		double _cursorBlinkTimer = 0;
		bool _showCursor = false;
		float _scrollOffset = 0;

		static constexpr int TextMargin = 5;
		static constexpr int CursorBlinkInterval = 500;

		std::vector<Texture2D*> _nineSlice = std::vector<Texture2D*>(9);
		static const std::vector<std::wstring> s_nineSliceSuffixes;

		static ILogger *const _logger;

	public:
		TextFieldSkin getSkin() const;
		void setSkin(TextFieldSkin value);
		Color *getTextColor() const;
		void setTextColor(Color *value);
		float getFontSize() const;
		void setFontSize(float value);
		bool getIsFocused() const;
		void setIsFocused(bool value);
		std::wstring getLabel() const;
		void setLabel(const std::wstring &value);
		std::wstring getPlaceholder() const;
		void setPlaceholder(const std::wstring &value);

		std::wstring getValue() const;
		void setValue(const std::wstring &value);

		bool getMaskValue() const;
		void setMaskValue(bool value);
		TangibleEvent<EventHandler> *ValueChanged = new TangibleEvent<EventHandler>();
		TangibleEvent<EventHandler> *EnterKeyPressed = new TangibleEvent<EventHandler>();

	protected:
		TextFieldControl();

	public:
		std::vector<std::wstring> GetPreloadTexturePaths() override;

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
		Task *Load() override;

		void OnFocus() override;

		void OnBlur() override;

		void Focus();
		void Blur();

		void MoveCursorToEnd();

	protected:
		void UpdateScrollOffset();

		void OnEnterKeyPressed();

		void OnValueChanged();

		/// <summary>
		/// Handles text input on Android (from soft keyboard or scrcpy).
		/// </summary>
#if defined(ANDROID)
	private:
		void OnTextInput(std::any sender, Platform::Android::TextInputEventArgs *e);
#endif

	public:
		void Update(GameTime *gameTime) override;

#if !defined(ANDROID)
		// Keyboard input processing for Windows/Desktop platforms
	private:
		void ProcessKey(Keys *key, bool shift, bool capsLock);

		wchar_t KeyToChar(Keys *key, bool shift, bool capsLock);
#endif

	public:
		void Draw(GameTime *gameTime) override;

	private:
		void DrawFlatBackground(SpriteBatch *spriteBatch);

		void DrawNineSliceBackground(SpriteBatch *spriteBatch);

		void DrawTextAndCursor(SpriteBatch *spriteBatch);
	};
}
