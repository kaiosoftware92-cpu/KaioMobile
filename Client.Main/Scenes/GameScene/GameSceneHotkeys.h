#pragma once

//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "../GameScene.h"
#include <string>
#include <vector>
#include <iostream>
#include <stdexcept>
#include "stringhelper.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Scenes { class HotkeyBinding; }
namespace Client::Main::Scenes { class GameScenePlayerMenuController; }
namespace Client::Main::Scenes { class GameSceneObjectEditorController; }
namespace Client::Main::Scenes { class HotkeySet; }
namespace Client::Main::Scenes { class HotkeyContext; }

using namespace Client::Main::Controls::UI;
using namespace Client::Main::Controls::UI::Game;
using namespace Client::Main::Controllers;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework::Input;
using namespace Client::Main::Controls::UI::Game::PauseMenu;
using namespace Client::Main::Controls::UI::Game::Inventory;
using namespace Client::Main::Controls::UI::Game::Character;
using namespace Microsoft::Extensions::Logging;
using namespace Microsoft::Extensions::Logging::Abstractions;
using namespace Client::Main::Core::Models;

namespace Client::Main::Scenes
{
	class GameSceneHotkeys final
	{
	private:
		static const std::vector<Keys*> MoveCommandKeys;

		GameScene *const _scene;
		PauseMenuControl *const _pauseMenu;
		GameScenePlayerMenuController *const _playerMenuController;
		MoveCommandWindow *const _moveCommandWindow;
		InventoryControl *const _inventoryControl;
		CharacterInfoWindowControl *const _characterInfoWindow;
		ChatInputBoxControl *const _chatInput;
		ChatLogWindow *const _chatLog;
		GameSceneObjectEditorController *const _objectEditorController;
		ILogger *const _logger;

		HotkeySet *const _global;
		HotkeySet *const _inWorld;

	public:
		virtual ~GameSceneHotkeys()
		{
			delete _scene;
			delete _pauseMenu;
			delete _playerMenuController;
			delete _moveCommandWindow;
			delete _inventoryControl;
			delete _characterInfoWindow;
			delete _chatInput;
			delete _chatLog;
			delete _objectEditorController;
			delete _logger;
			delete _global;
			delete _inWorld;
		}

		GameSceneHotkeys(GameScene *scene, PauseMenuControl *pauseMenu, GameScenePlayerMenuController *playerMenuController, MoveCommandWindow *moveCommandWindow, InventoryControl *inventoryControl, CharacterInfoWindowControl *characterInfoWindow, ChatInputBoxControl *chatInput, ChatLogWindow *chatLog, GameSceneObjectEditorController *objectEditorController, ILogger *logger = nullptr);

		void HandleGlobal(KeyboardState *keyboard, KeyboardState *prevKeyboard);

		void HandleInWorld(KeyboardState *keyboard, KeyboardState *prevKeyboard);

	private:
		HotkeyContext CreateContext(KeyboardState *keyboard, KeyboardState *prevKeyboard);

		static HotkeyModifiers GetModifiers(KeyboardState *keyboard);

		static bool WhenEscapeNotConsumed(HotkeyContext context);

		static bool WhenMoveCommandFocused(HotkeyContext context);

		static bool WhenNotUiInput(HotkeyContext context);

		static bool WhenMouseNotConsumed(HotkeyContext context);

		static bool WhenChatLogFrameVisible(HotkeyContext context);

		void RegisterGlobalHotkeys(HotkeySet *hotkeys);

		void RegisterInWorldHotkeys(HotkeySet *hotkeys);

		void TogglePauseMenu(HotkeyContext context);

		void ToggleInventory(HotkeyContext context);

		void ToggleCharacterInfo(HotkeyContext context);

		void ToggleMoveCommand(HotkeyContext context);

		void OpenChatInput(HotkeyContext context);

		void ActivateBlendingEditor(HotkeyContext context);

		void DeleteObject(HotkeyContext context);

		void ToggleChatLogFrame(HotkeyContext context);

		void CycleChatLogSize(HotkeyContext context);

		void CycleChatLogBackgroundAlpha(HotkeyContext context);

		void CycleChatLogViewType(HotkeyContext context);

		void ScrollChatLogPageUp(HotkeyContext context);

		void ScrollChatLogPageDown(HotkeyContext context);

		void PickupNearestItem(HotkeyContext context);

	private:
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to the C# readonly struct:
//ORIGINAL LINE: private readonly record struct HotkeyContext(GameScene Scene, MoveCommandWindow MoveCommandWindow, ChatLogWindow ChatLog, KeyboardState Keyboard, KeyboardState PreviousKeyboard, MouseState Mouse, MouseState PreviousMouse, HotkeyModifiers Modifiers, bool IsUiInputActive)
		record class HotkeyContext(GameScene Scene, MoveCommandWindow MoveCommandWindow, ChatLogWindow ChatLog, KeyboardState Keyboard, KeyboardState PreviousKeyboard, MouseState Mouse, MouseState PreviousMouse, HotkeyModifiers Modifiers, bool IsUiInputActive)
		{
		public:
			bool getIsLeftClickStarted() const;
		};

		using HotkeyPredicate = std::function<bool (HotkeyContext context)>;

		using HotkeyAction = std::function<void (HotkeyContext context)>;

	private:
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [System.Flags] private enum HotkeyModifiers : byte
		enum class HotkeyModifiers : unsigned char
		{
			None = 0,
			Shift = 1,
			Control = 2,
			Alt = 4
		};

	private:
		enum class HotkeyTrigger : unsigned char
		{
			KeyDown = 0,
			Pressed = 1,
			Released = 2
		};

	private:
		class HotkeySet final
		{
		private:
			ILogger *const _logger;
			const std::wstring _name;
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private readonly List<HotkeyBinding> _bindings = new();
			std::vector<HotkeyBinding> _bindings = std::vector<HotkeyBinding>();


//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
