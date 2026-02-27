#pragma once

//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "../../IUiTexturePreloadable.h"
#include "../../UIControl.h"
#include <string>
#include <unordered_map>
#include <vector>
#include <iostream>
#include <cmath>
#include <stdexcept>
#include "stringhelper.h"

using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;
using namespace Microsoft::Xna::Framework::Input;

namespace Client::Main::Controls::UI
{
	class ChatLogWindow : public UIControl, public IUiTexturePreloadable
	{
	private:
		int Width = 0;

	public:
		static constexpr int CHATLOG_WIDTH = 281;
	private:
		static constexpr int MAX_TOTAL_MESSAGES = 200;
		static constexpr int MAX_MESSAGES_PER_TYPE = 200;
		static constexpr int DEFAULT_SHOWING_LINES = 6;
		static constexpr int MIN_SHOWING_LINES = 3;
		static constexpr int MAX_SHOWING_LINES = 15;
		static constexpr int FONT_LEADING = 4;
		static constexpr int WND_TOP_BOTTOM_EDGE = 2;
		static constexpr int WND_LEFT_RIGHT_EDGE = 4;
		static constexpr int RESIZING_BTN_HEIGHT = 10;
		static constexpr int SCROLL_BAR_WIDTH = 7;
		static constexpr int SCROLL_BTN_WIDTH = 15;
		static constexpr int SCROLL_BTN_HEIGHT = 30;
		static constexpr float DEFAULT_BACK_ALPHA = 0.6f;
		static constexpr int SCROLL_WHEEL_STEP = 120; // standard mouse wheel delta
		static constexpr float LINE_HEIGHT_FALLBACK = 15.0f;

		// --- UI Textures ---
		Texture2D *_texScrollTop;
		Texture2D *_texScrollMiddle;
		Texture2D *_texScrollBottom;
		Texture2D *_texScrollThumb; // SCROLLBAR_ON
		Texture2D *_texResizeHandle; // DRAG_BTN
		static const std::vector<std::wstring> s_chatLogTexturePaths;

		// --- State ---
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private readonly Dictionary<MessageType, List<ChatMessage>> _messages;
		std::unordered_map<MessageType, std::vector<ChatMessage*>> _messages;
		// private readonly List<string> _filters; // Omitted filters for now
		SpriteFont *_font;
		SpriteFont *_fontBold;
		float _fontScale = 0.40f; // Font scale if needed

		int _showingLines = 0;
		int _scrollOffset = 0; // Number of lines scrolled UP from the bottom (0 = at bottom)
		MessageType _currentViewType = static_cast<MessageType>(0);
		float _backgroundAlpha = 0;
		int _hoveredMessageGlobalIndex = -1; // Index in _messages[_currentViewType]
		bool _isDraggingScrollbar = false;
		bool _isDraggingResize = false;
		float _dragStartOffsetY = 0;

		Rectangle *_scrollBarArea;
		Rectangle *_scrollThumbArea;
		Rectangle *_resizeHandleArea;
		float _lineHeight = 0; // Calculated line height from the font

		// --- Public Properties ---
	public:
		virtual ~ChatLogWindow()
		{
			delete _texScrollTop;
			delete _texScrollMiddle;
			delete _texScrollBottom;
			delete _texScrollThumb;
			delete _texResizeHandle;
			delete _font;
			delete _fontBold;
			delete _scrollBarArea;
			delete _scrollThumbArea;
			delete _resizeHandleArea;
		}

		int getWidth() const;
		void setWidth(int value);
		MessageType getCurrentViewType() const;
		int getNumberOfShowingLines() const;
	private:
		bool _showFrame = false; // Internal state for frame visibility
		bool _isSysMsgVisible = true; // Internal state for system messages
		bool _isChatLogVisible = true; // Internal state for chat log messages
	public:
		bool getIsFrameVisible() const;
		bool getIsSysMsgVisible() const;
		bool getIsChatLogVisible() const;

		// --- Constructor ---
		ChatLogWindow(int width = CHATLOG_WIDTH);

		std::vector<std::wstring> GetPreloadTexturePaths() override;

		// --- Loading Resources ---
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
		Task *Load() override;

		// --- Public Control Methods ---

		/// <summary>
		/// Adds a message to the appropriate lists. Future network data will come here.
		/// </summary>
		void AddMessage(const std::wstring &senderId, const std::wstring &text, MessageType type);

		// Add methods to control visibility state if needed (called by ChatInputBoxControl)
		void ShowSystemMessages(bool show);

		void ShowChatLogMessages(bool show);

		/// <summary>
		/// Changes the currently displayed message type.
		/// </summary>
		void ChangeViewType(MessageType newType);

		/// <summary>
		/// Cycles the number of displayed lines (like C++ F4/button).
		/// </summary>
		void CycleSize();

		/// <summary>
		/// Sets a specific number of displayed lines.
		/// </summary>
		void SetShowingLines(int lines);

		/// <summary>
		/// Shows or hides the frame (scrollbar, handle).
		/// </summary>
		void ShowFrame(bool show);

		/// <summary>
		/// Toggles frame visibility.
		/// </summary>
		void ToggleFrame();

		/// <summary>
		/// Cycles background transparency (like C++ button).
		/// </summary>
		void CycleBackgroundAlpha();

		/// <summary>
		/// Sets a specific background transparency.
		/// </summary>
		void SetBackgroundAlpha(float alpha);

		/// <summary>
		/// Scrolls the view by a specified number of lines (e.g., for PageUp/Down).
		/// </summary>
		void ScrollLines(int lineDelta);

		/// <summary>
		/// Clears messages of a given type.
		/// </summary>
		void Clear(MessageType type);

		/// <summary>
		/// Clears all messages from all lists.
		/// </summary>
		void ClearAll();

		// --- Update and Draw ---

		void Update(GameTime *gameTime) override;

		void Draw(GameTime *gameTime) override;

		// --- Private Helper Methods ---

	private:
		void CalculateLineHeight();


//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
