#pragma once

//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "../../IUiTexturePreloadable.h"
#include "../../UIControl.h"
#include <string>
#include <vector>
#include <iostream>
#include <cmath>
#include <stdexcept>
#include "stringhelper.h"
#include "tangible_event.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Controls::UI { class TextureControl; }
namespace Client::Main::Controls::UI { class TextFieldControl; }
namespace Client::Main::Controls::UI { class SpriteControl; }
namespace Client::Main::Controls::UI { class ChatLogWindow; }

using namespace Client::Main::Controllers;
using namespace Client::Main::Core::Client;
using namespace Client::Main::Models;
using namespace Microsoft::Extensions::Logging;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;
using namespace Microsoft::Xna::Framework::Input;

namespace Client::Main::Controls::UI
{
	class ChatInputBoxControl : public UIControl, public IUiTexturePreloadable
	{
		// Fields
	private:
		static constexpr int CHATBOX_WIDTH = 281;
	public:
		static constexpr int CHATBOX_HEIGHT = 47;
	private:
		static constexpr int BUTTON_WIDTH = 27;
		static constexpr int BUTTON_HEIGHT = 26;
		static constexpr int GROUP_SEPARATING_WIDTH = 6;
		static constexpr int INPUT_MESSAGE_TYPE_COUNT = 4;

		// Button X positions
		static constexpr int INPUT_TYPE_START_X = 0;
		static constexpr int BLOCK_WHISPER_START_X = INPUT_MESSAGE_TYPE_COUNT * BUTTON_WIDTH + GROUP_SEPARATING_WIDTH; // 4 * 27 + 6 = 114
		static constexpr int SYSTEM_ON_START_X = BLOCK_WHISPER_START_X + BUTTON_WIDTH; // 114 + 27 = 141
		static constexpr int CHATLOG_ON_START_X = SYSTEM_ON_START_X + BUTTON_WIDTH; // 141 + 27 = 168
		static constexpr int FRAME_ON_START_X = CHATLOG_ON_START_X + BUTTON_WIDTH + GROUP_SEPARATING_WIDTH; // 168 + 27 + 6 = 201
		static constexpr int FRAME_RESIZE_START_X = FRAME_ON_START_X + BUTTON_WIDTH; // 201 + 27 = 228
		static constexpr int TRANSPARENCY_START_X = FRAME_RESIZE_START_X + BUTTON_WIDTH; // 228 + 27 = 255

		static constexpr int MAX_CHAT_HISTORY = 12;
		static constexpr int MAX_WHISPER_HISTORY = 5;

		static const std::vector<std::wstring> s_typeButtonTextures;

		static const std::vector<std::wstring> s_toggleButtonTextures;

		static const std::vector<std::wstring> s_baseChatTextures;

		// Child Controls
		TextureControl *_background;
		TextFieldControl *_chatInput;
		TextFieldControl *_whisperIdInput;
		std::vector<SpriteControl*> _typeButtons = std::vector<SpriteControl*>(4); // Normal, Party, Guild, Gens
		SpriteControl *_whisperToggleButton;
		SpriteControl *_systemToggleButton;
		SpriteControl *_chatLogToggleButton;
		SpriteControl *_frameToggleButton;
		SpriteControl *_sizeButton;
		SpriteControl *_transparencyButton;

		// State
		InputMessageType _currentInputType = InputMessageType::Chat;
		bool _isWhisperLocked = false; // Corresponds to m_bBlockWhisper
		bool _isWhisperSendMode = true; // Corresponds to m_bWhisperSend (true = show ID box)
		bool _suppressNextEnter = false;
		ChatLogWindow *const _chatLogWindowRef; // Reference to the chat log

		// History
		std::vector<std::wstring> _chatHistory = std::vector<std::wstring>();
		std::vector<std::wstring> _whisperIdHistory = std::vector<std::wstring>();
		int _currentChatHistoryIndex = 0;
		int _currentWhisperHistoryIndex = 0;
		MessageType finalType = static_cast<MessageType>(0);

		// Cooldown for chat messages
		static constexpr long long ChatCooldownMs = 1000; // 1 Second
		long long _lastChatTime = 0;

		ILogger<ChatInputBoxControl*> *const _logger;

		// Properties
	public:
		virtual ~ChatInputBoxControl()
		{
			delete _background;
			delete _chatInput;
			delete _whisperIdInput;
			delete _whisperToggleButton;
			delete _systemToggleButton;
			delete _chatLogToggleButton;
			delete _frameToggleButton;
			delete _sizeButton;
			delete _transparencyButton;
			delete _chatLogWindowRef;
			delete _logger;
		}

		InputMessageType getCurrentInputType() const;
		bool getIsWhisperLocked() const;

		// Event for sending messages
		TangibleEvent<EventHandler<ChatMessageEventArgs>> *MessageSendRequested = new TangibleEvent<EventHandler<ChatMessageEventArgs>>();

		// Constructors
//C# TO C++ CONVERTER TODO TASK: Throw expressions are not converted by C# to C++ Converter:
//ORIGINAL LINE: public ChatInputBoxControl(ChatLogWindow chatLogWindow, ILoggerFactory loggerFactory)
		ChatInputBoxControl(ChatLogWindow *chatLogWindow, ILoggerFactory *loggerFactory);

		// Methods
		std::vector<std::wstring> GetPreloadTexturePaths() override;

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
		Task *Load() override;

	private:
		SpriteControl *CreateButton(int x, int y, const std::wstring &texturePath, const std::wstring &name);

	public:
		void Show();

		void StartWhisperTo(const std::wstring &targetName);

		void Hide();

		void Update(GameTime *gameTime) override;

	private:
		void HandleKeyboardInput();

		void ProcessEnterKey();

		void NavigateHistory(int direction);

		void AddChatHistory(const std::wstring &text);

		void AddWhisperIdHistory(const std::wstring &id);

		void SetInputType(InputMessageType type);

		void ToggleWhisperLock();

		void ToggleWhisperSendMode();

		void ToggleSystemMessages();

		void ToggleChatLogVisibility();

		void UpdateVisualStates();

		// Helper to get all buttons for visibility toggling.
		std::vector<SpriteControl*> GetAllButtons();

		static void DrawDisabledOverlay(SpriteControl *btn);

	public:

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
