//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "ChatInputBoxControl.h"
#include "../../TextureControl.h"
#include "../../TextFieldControl.h"
#include "../../SpriteControl.h"
#include "ChatLogWindow.h"
#include "../../../../MuGame.h"

using namespace Client::Main::Controllers;
using namespace Client::Main::Core::Client;
using namespace Client::Main::Models;
using namespace Microsoft::Extensions::Logging;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;
using namespace Microsoft::Xna::Framework::Input;

namespace Client::Main::Controls::UI
{

const std::vector<std::wstring> ChatInputBoxControl::s_typeButtonTextures = {L"Interface/newui_chat_normal_on.jpg", L"Interface/newui_chat_party_on.jpg", L"Interface/newui_chat_guild_on.jpg", L"Interface/newui_chat_gens_on.jpg"};
const std::vector<std::wstring> ChatInputBoxControl::s_toggleButtonTextures = {L"Interface/newui_chat_whisper_on.jpg", L"Interface/newui_chat_system_on.jpg", L"Interface/newui_chat_chat_on.jpg", L"Interface/newui_chat_frame_on.jpg", L"Interface/newui_chat_btn_size.jpg", L"Interface/newui_chat_btn_alpha.jpg"};
const std::vector<std::wstring> ChatInputBoxControl::s_baseChatTextures = {L"Interface/newui_chat_back.jpg"};

	InputMessageType ChatInputBoxControl::getCurrentInputType() const
	{
		return _currentInputType;
	}

	bool ChatInputBoxControl::getIsWhisperLocked() const
	{
		return _isWhisperLocked;
	}

//C# TO C++ CONVERTER TODO TASK: Throw expressions are not converted by C# to C++ Converter:
//ORIGINAL LINE: public ChatInputBoxControl(ChatLogWindow chatLogWindow, ILoggerFactory loggerFactory)
	ChatInputBoxControl::ChatInputBoxControl(ChatLogWindow *chatLogWindow, ILoggerFactory *loggerFactory) : _chatLogWindowRef((chatLogWindow != nullptr) ? chatLogWindow : throw std::invalid_argument("chatLogWindow")), _logger(loggerFactory->CreateLogger<ChatInputBoxControl*>())
	{
		if (loggerFactory == nullptr)
		{
			throw std::invalid_argument("loggerFactory");
		}

		setAutoViewSize(false);
		Point tempVar(CHATBOX_WIDTH, CHATBOX_HEIGHT);
		setViewSize(&tempVar);
		setControlSize(getViewSize());
		setVisible(false); // Start hidden.
		setInteractive(true); // Needs mouse interaction.
	}

	std::vector<std::wstring> ChatInputBoxControl::GetPreloadTexturePaths()
	{
		for (auto texture : s_baseChatTextures)
		{
//C# TO C++ CONVERTER TODO TASK: C++ does not have an equivalent to the C# 'yield' keyword:
			yield return texture;
		}

		for (auto texture : s_typeButtonTextures)
		{
//C# TO C++ CONVERTER TODO TASK: C++ does not have an equivalent to the C# 'yield' keyword:
			yield return texture;
		}

		for (auto texture : s_toggleButtonTextures)
		{
//C# TO C++ CONVERTER TODO TASK: C++ does not have an equivalent to the C# 'yield' keyword:
			yield return texture;
		}
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *ChatInputBoxControl::Load()
	{
		// 1. Background
		_background = new TextureControl();
		_background->setTexturePath(L"Interface/newui_chat_back.jpg");
		_background->setBlendState(BlendState::AlphaBlend);
		_background->setViewSize(getViewSize());
		_background->setAutoViewSize(false);
		getControls()->Add(_background);

		// 2. Text Input Fields
		_chatInput = TextFieldControl::Create();
		_chatInput->setX(72);
		_chatInput->setY(30);
		Point tempVar(176, 14);
		_chatInput->setViewSize(&tempVar);
		_chatInput->setFontSize(10.0f);
		_chatInput->setBackgroundColor(Color::Black * 0.1f);
		Color tempVar2(230, 210, 255);
		_chatInput->setTextColor(&tempVar2);

		_whisperIdInput = TextFieldControl::Create();
		_whisperIdInput->setX(5);
		_whisperIdInput->setY(30);
		Point tempVar3(60, 14);
		_whisperIdInput->setViewSize(&tempVar3);
		_whisperIdInput->setFontSize(10.0f);
		_whisperIdInput->setBackgroundColor(Color::Black * 0.1f);
		Color tempVar4(200, 200, 200, 255);
		_whisperIdInput->setTextColor(&tempVar4);
		_whisperIdInput->setVisible(false);

		getControls()->Add(_chatInput);
		getControls()->Add(_whisperIdInput);

		// --- Buttons --------------------------------------------------------------

		// Type Buttons (Normal, Party, Guild, Gens)
		for (int i = 0; i < _typeButtons.size(); i++)
		{
			_typeButtons[i] = CreateButton(INPUT_TYPE_START_X + i * BUTTON_WIDTH, 0, s_typeButtonTextures[i], StringHelper::formatSimple(L"TypeBtn_{0}", i));
			int typeIdx = i;
			_typeButtons[i]->Click->addListener([&] (s, e)
			{
				SetInputType(static_cast<InputMessageType>(typeIdx));
				SoundController::getInstance()->PlayBuffer(L"Sound/iButtonClick.wav"); // Play sound on click.
			});
			getControls()->Add(_typeButtons[i]);
		}

		// Whisper-Lock
		_whisperToggleButton = CreateButton(BLOCK_WHISPER_START_X, 0, s_toggleButtonTextures[0], L"WhisperToggle");
		_whisperToggleButton->Click->addListener([&] (s, e)
		{
			ToggleWhisperLock();
			SoundController::getInstance()->PlayBuffer(L"Sound/iButtonClick.wav"); // Play sound on click.
		});
		getControls()->Add(_whisperToggleButton);

		// System-Messages ON/OFF
		_systemToggleButton = CreateButton(SYSTEM_ON_START_X, 0, s_toggleButtonTextures[1], L"SystemToggle");
		_systemToggleButton->Click->addListener([&] (s, e)
		{
			ToggleSystemMessages();
			SoundController::getInstance()->PlayBuffer(L"Sound/iButtonClick.wav"); // Play sound on click.
		});
		getControls()->Add(_systemToggleButton);

		// Chat-Log ON/OFF
		_chatLogToggleButton = CreateButton(CHATLOG_ON_START_X, 0, s_toggleButtonTextures[2], L"ChatLogToggle");
		_chatLogToggleButton->Click->addListener([&] (s, e)
		{
			ToggleChatLogVisibility();
			SoundController::getInstance()->PlayBuffer(L"Sound/iButtonClick.wav"); // Play sound on click.
		});
		getControls()->Add(_chatLogToggleButton);

		// Show / hide frame (scrollbar, resize etc.)
		_frameToggleButton = CreateButton(FRAME_ON_START_X, 0, s_toggleButtonTextures[3], L"FrameToggle");
		_frameToggleButton->Click->addListener([&] (s, e)
		{
			_chatLogWindowRef->ToggleFrame();
			SoundController::getInstance()->PlayBuffer(L"Sound/iButtonClick.wav"); // Play sound on click.
		});
		getControls()->Add(_frameToggleButton);

		// Size-cycle (F4)
		_sizeButton = CreateButton(FRAME_RESIZE_START_X, 0, s_toggleButtonTextures[4], L"SizeButton");
		_sizeButton->Click->addListener([&] (s, e)
		{
			_chatLogWindowRef->CycleSize();
			SoundController::getInstance()->PlayBuffer(L"Sound/iButtonClick.wav"); // Play sound on click.
		});
		getControls()->Add(_sizeButton);

		// Transparency-cycle
		_transparencyButton = CreateButton(TRANSPARENCY_START_X, 0, s_toggleButtonTextures[5], L"AlphaButton");
		_transparencyButton->Click->addListener([&] (s, e)
		{
			_chatLogWindowRef->CycleBackgroundAlpha();

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
