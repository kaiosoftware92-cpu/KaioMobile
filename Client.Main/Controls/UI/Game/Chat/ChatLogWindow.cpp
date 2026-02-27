//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "ChatLogWindow.h"
#include "../../../../MuGame.h"

using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;
using namespace Microsoft::Xna::Framework::Input;

namespace Client::Main::Controls::UI
{

const std::vector<std::wstring> ChatLogWindow::s_chatLogTexturePaths = {L"Interface/newui_scrollbar_up.tga", L"Interface/newui_scrollbar_m.tga", L"Interface/newui_scrollbar_down.tga", L"Interface/newui_scroll_on.tga", L"Interface/newui_scrollbar_stretch.jpg"};

	int ChatLogWindow::getWidth() const
	{
		return Width;
	}

	void ChatLogWindow::setWidth(int value)
	{
		Width = value;
	}

	MessageType ChatLogWindow::getCurrentViewType() const
	{
		return _currentViewType;
	}

	int ChatLogWindow::getNumberOfShowingLines() const
	{
		return _showingLines;
	}

	bool ChatLogWindow::getIsFrameVisible() const
	{
		return _showFrame; // Read-only public accessor
	}

	bool ChatLogWindow::getIsSysMsgVisible() const
	{
		return _isSysMsgVisible; // Read-only public accessor
	}

	bool ChatLogWindow::getIsChatLogVisible() const
	{
		return _isChatLogVisible; // Read-only public accessor
	}

	ChatLogWindow::ChatLogWindow(int width) : _messages(std::unordered_map<MessageType, std::vector<ChatMessage*>>())
	{
		setWidth(width);
		// _filters = new List<string>(); // Omitted filters

		// Initialize lists for all message types
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
		for (auto type : Enum::GetValues(typeof(MessageType)))
		{
			if (type != MessageType::Unknown)
			{
				_messages[type] = std::vector<ChatMessage*>();
			}
		}

		_showingLines = DEFAULT_SHOWING_LINES;
		_scrollOffset = 0;
		_currentViewType = MessageType::All;
		_showFrame = false;
		_backgroundAlpha = DEFAULT_BACK_ALPHA;
		setInteractive(true); // Enable mouse interaction

		UpdateLayout(); // Initial layout calculation
	}

	std::vector<std::wstring> ChatLogWindow::GetPreloadTexturePaths()
	{
		return s_chatLogTexturePaths;
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *ChatLogWindow::Load()
	{
		_font = GraphicsManager::getInstance()->getFont(); // Use default font
		// TODO: Load the bold font if available
		// _fontBold = MuGame.Instance.Content.Load<SpriteFont>("Fonts/YourBoldFont");
		_fontBold = _font; // Fallback to default

		CalculateLineHeight(); // Calculate line height after loading font

		// --- Loading Textures ---
		try
		{
			TextureLoader *tl = TextureLoader::getInstance();

			Task<Texture2D*> tempVar = tl.PrepareAndGetTexture(L"Interface/newui_scrollbar_up.tga");
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
			_texScrollTop = await (tempVar != nullptr) ? tempVar : GraphicsManager::getInstance()->getPixel();
			Task<Texture2D*> tempVar2 = tl.PrepareAndGetTexture(L"Interface/newui_scrollbar_m.tga");
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
			_texScrollMiddle = await (tempVar2 != nullptr) ? tempVar2 : GraphicsManager::getInstance()->getPixel();
			Task<Texture2D*> tempVar3 = tl.PrepareAndGetTexture(L"Interface/newui_scrollbar_down.tga");
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
			_texScrollBottom = await (tempVar3 != nullptr) ? tempVar3 : GraphicsManager::getInstance()->getPixel();
			Task<Texture2D*> tempVar4 = tl.PrepareAndGetTexture(L"Interface/newui_scroll_on.tga");
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
			_texScrollThumb = await (tempVar4 != nullptr) ? tempVar4 : GraphicsManager::getInstance()->getPixel();
			Task<Texture2D*> tempVar5 = tl.PrepareAndGetTexture(L"Interface/newui_scrollbar_stretch.jpg");
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
			_texResizeHandle = await (tempVar5 != nullptr) ? tempVar5 : GraphicsManager::getInstance()->getPixel();
		}
		catch (const std::runtime_error &ex)
		{
			std::wcout << StringHelper::formatSimple(L"[ChatLogWindow] Error loading textures: {0}", ex.what()) << std::endl;
			// Use default pixel as fallback
			_texScrollTop = _texScrollMiddle = _texScrollBottom = _texScrollThumb = _texResizeHandle = GraphicsManager::getInstance()->getPixel();
		}
		// --- End of Texture Loading ---

		UpdateLayout(); // Recalculate layout after resources are loaded
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await UIControl::Load();
	}

	void ChatLogWindow::AddMessage(const std::wstring &senderId, const std::wstring &text, MessageType type)
	{
		if (text.empty() && senderId.empty())
		{
			return;
		}
		if (_messages.find(type) == _messages.end())
		{
			return; // Ignore unknown types
		}

		// TODO: In future, filtering logic will go here (CheckFilterText)
		// C++ plays whisper sound for incoming chat messages that match a filter.
		// For now, we'll play it for incoming whisper messages if the option is enabled.
		// Adjust this logic if you implement filters and want the C++ behavior.
		if (type == MessageType::Whisper) // && (MuGame.Instance.GameOptions?.IsWhisperSoundEnabled ?? false)) // Assuming GameOptions exists and has this property
		{
			SoundController::getInstance()->PlayBuffer(L"Sound/iWhisper.wav");
		}


		// Split text into lines if too long
		std::vector<ChatMessage*> splitLines = SplitText(senderId, text, type);
		if (splitLines.empty())
		{
			return; // Nothing to add
		}

		// Add to specific list (if not 'All')
		if (type != MessageType::All)
		{
			AddSplitLinesInternal(_messages[type], splitLines, MAX_MESSAGES_PER_TYPE);
			// Update scroll only if this type is active
			if (_currentViewType == type)
			{
				if (_scrollOffset == 0)
				{
					ScrollToBottom(); // Auto-scroll if at bottom
				}
				UpdateScrollbar();
			}
		}

		// Always add to 'All'
		AddSplitLinesInternal(_messages[MessageType::All], splitLines, MAX_TOTAL_MESSAGES);
		// Update scroll if 'All' is active
		if (_currentViewType == MessageType::All && type != MessageType::All)
		{
			if (_scrollOffset == 0)
			{
				ScrollToBottom();
			}
			UpdateScrollbar();
		}
		else if (_currentViewType == MessageType::All && type == MessageType::All)
		{
			if (_scrollOffset == 0)
			{
				ScrollToBottom();
			}
			UpdateScrollbar();
		}

	}

	void ChatLogWindow::ShowSystemMessages(bool show)
	{
		if (_isSysMsgVisible != show)
		{
			_isSysMsgVisible = show;
			// TODO: Add logic here if system messages are actually filtered/hidden based on this flag
			std::wcout << StringHelper::formatSimple(L"[ChatLog] System Messages Visible set to: {0}", show) << std::endl;
		}
	}

	void ChatLogWindow::ShowChatLogMessages(bool show)
	{
		if (_isChatLogVisible != show)
		{
			_isChatLogVisible = show;
			// TODO: Add logic here if chat messages are actually filtered/hidden based on this flag
			std::wcout << StringHelper::formatSimple(L"[ChatLog] Chat Log Messages Visible set to: {0}", show) << std::endl;
		}
	}

	void ChatLogWindow::ChangeViewType(MessageType newType)
	{
		if (_messages.find(newType) != _messages.end() && _currentViewType != newType)
		{
			_currentViewType = newType;
			ScrollToBottom(); // Reset scroll when changing type
			UpdateScrollbar();
		}
	}

	void ChatLogWindow::CycleSize()
	{
		int newLines = _showingLines + 3;
		if (newLines > MAX_SHOWING_LINES)
		{
			newLines = MIN_SHOWING_LINES;
		}
		SetShowingLines(newLines);
	}


//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
