//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "GameSceneHotkeys.h"
#include "GameScenePlayerMenuController.h"
#include "GameSceneObjectEditorController.h"
#include "../../MuGame.h"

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

const std::vector<Keys*> GameSceneHotkeys::MoveCommandKeys = {Keys->Up, Keys->Down, Keys->Left, Keys->Right, Keys->Enter, Keys->Escape};

	GameSceneHotkeys::GameSceneHotkeys(GameScene *scene, PauseMenuControl *pauseMenu, GameScenePlayerMenuController *playerMenuController, MoveCommandWindow *moveCommandWindow, InventoryControl *inventoryControl, CharacterInfoWindowControl *characterInfoWindow, ChatInputBoxControl *chatInput, ChatLogWindow *chatLog, GameSceneObjectEditorController *objectEditorController, ILogger *logger) : _scene(scene), _pauseMenu(pauseMenu), _playerMenuController(playerMenuController), _moveCommandWindow(moveCommandWindow), _inventoryControl(inventoryControl), _characterInfoWindow(characterInfoWindow), _chatInput(chatInput), _chatLog(chatLog), _objectEditorController(objectEditorController), _logger((logger != nullptr) ? logger : NullLogger::Instance), _global(new HotkeySet(_logger, L"GameScene.Global")), _inWorld(new HotkeySet(_logger, L"GameScene.InWorld"))
	{


		RegisterGlobalHotkeys(_global);
		RegisterInWorldHotkeys(_inWorld);
	}

	void GameSceneHotkeys::HandleGlobal(KeyboardState *keyboard, KeyboardState *prevKeyboard)
	{
		auto context = CreateContext(keyboard, prevKeyboard);
		_global->Execute(context);
	}

	void GameSceneHotkeys::HandleInWorld(KeyboardState *keyboard, KeyboardState *prevKeyboard)
	{
		auto context = CreateContext(keyboard, prevKeyboard);
		_inWorld->Execute(context);
	}

	GameSceneHotkeys::HotkeyContext GameSceneHotkeys::CreateContext(KeyboardState *keyboard, KeyboardState *prevKeyboard)
	{
		bool isUiInputActive = (dynamic_cast<TextFieldControl*>(_scene->getFocusControl()) != nullptr) || (_scene->getFocusControl() == _moveCommandWindow && _moveCommandWindow->getVisible()) || (_pauseMenu != nullptr && _pauseMenu->getVisible());

		auto modifiers = GetModifiers(keyboard);

		return HotkeyContext(_scene, _moveCommandWindow, _chatLog, keyboard, prevKeyboard, MuGame::getInstance()->getMouse(), MuGame::getInstance()->getPrevMouseState(), modifiers, isUiInputActive);
	}

	GameSceneHotkeys::HotkeyModifiers GameSceneHotkeys::GetModifiers(KeyboardState *keyboard)
	{
		HotkeyModifiers modifiers = HotkeyModifiers::None;

		if (keyboard->IsKeyDown(Keys->LeftShift) || keyboard->IsKeyDown(Keys->RightShift))
		{
			modifiers |= HotkeyModifiers::Shift;
		}

		if (keyboard->IsKeyDown(Keys->LeftControl) || keyboard->IsKeyDown(Keys->RightControl))
		{
			modifiers |= HotkeyModifiers::Control;
		}

		if (keyboard->IsKeyDown(Keys->LeftAlt) || keyboard->IsKeyDown(Keys->RightAlt))
		{
			modifiers |= HotkeyModifiers::Alt;
		}

		return modifiers;
	}

	bool GameSceneHotkeys::WhenEscapeNotConsumed(HotkeyContext context)
	{
		return !context.Scene::IsKeyboardEscapeConsumedThisFrame;
	}

	bool GameSceneHotkeys::WhenMoveCommandFocused(HotkeyContext context)
	{
		return context.Scene->FocusControl == context.MoveCommandWindow && context.MoveCommandWindow->Visible;
	}

	bool GameSceneHotkeys::WhenNotUiInput(HotkeyContext context)
	{
		return !context.IsUiInputActive;
	}

	bool GameSceneHotkeys::WhenMouseNotConsumed(HotkeyContext context)
	{
		return !context.Scene::IsMouseInputConsumedThisFrame;
	}

	bool GameSceneHotkeys::WhenChatLogFrameVisible(HotkeyContext context)
	{
		return context.ChatLog::IsFrameVisible;
	}

	void GameSceneHotkeys::RegisterGlobalHotkeys(HotkeySet *hotkeys)
	{
		hotkeys->OnKeyPressed(Keys->Escape, TogglePauseMenu, when: WhenEscapeNotConsumed, stopPropagation: false);

		for (int i = 0; i < MoveCommandKeys.size(); i++)
		{
			auto key = MoveCommandKeys[i];
			hotkeys->OnKeyPressed(key, [&] (std::any context)
			{
				_moveCommandWindow->ProcessKeyInput(key, false);
			}, when: WhenMoveCommandFocused);
		}

		hotkeys->OnKeyPressed(Keys->I, ToggleInventory, when: WhenNotUiInput);
		hotkeys->OnKeyPressed(Keys->V, ToggleInventory, when: WhenNotUiInput);
		hotkeys->OnKeyPressed(Keys->C, ToggleCharacterInfo, when: WhenNotUiInput);
		hotkeys->OnKeyPressed(Keys->M, ToggleMoveCommand, when: WhenNotUiInput);
		hotkeys->OnKeyPressed(Keys->Enter, OpenChatInput, when: WhenNotUiInput);
	}

	void GameSceneHotkeys::RegisterInWorldHotkeys(HotkeySet *hotkeys)
	{
		// Object editor: "/" + left click
		hotkeys->OnCustom(static [&] (std::any context)
		{
			return context::Keyboard::IsKeyDown(Keys->OemQuestion) && context::IsLeftClickStarted;
		}, ActivateBlendingEditor, WhenMouseNotConsumed);

		// Object editor: DEL + left click
		hotkeys->OnCustom(static [&] (std::any context)
		{
			return context::Keyboard::IsKeyDown(Keys->Delete) && context::IsLeftClickStarted;
		}, DeleteObject, WhenMouseNotConsumed);

		// Chat log hotkeys (as before)
		hotkeys->OnKeyPressed(Keys->F5, ToggleChatLogFrame);
		hotkeys->OnKeyPressed(Keys->F4, CycleChatLogSize);
		hotkeys->OnKeyPressed(Keys->F6, CycleChatLogBackgroundAlpha);
		hotkeys->OnKeyPressed(Keys->F2, CycleChatLogViewType);

		hotkeys->OnKeyPressed(Keys->PageUp, ScrollChatLogPageUp, when: WhenChatLogFrameVisible);
		hotkeys->OnKeyPressed(Keys->PageDown, ScrollChatLogPageDown, when: WhenChatLogFrameVisible);

		// Space bar to pick up nearest item in range
		hotkeys->OnKeyPressed(Keys->Space, PickupNearestItem, when: WhenNotUiInput);
	}

	void GameSceneHotkeys::TogglePauseMenu(HotkeyContext context)
	{
		if (_playerMenuController == nullptr ? nullptr : _playerMenuController->getIsMenuVisible() == true)
		{
			_playerMenuController->HideMenu();
			return;
		}

		if (_pauseMenu == nullptr)
		{
			return;
		}

		_pauseMenu->setVisible(!_pauseMenu->getVisible());
		if (_pauseMenu->getVisible())
		{
			_pauseMenu->BringToFront();
		}
	}

	void GameSceneHotkeys::ToggleInventory(HotkeyContext context)
	{
		bool wasVisible = _inventoryControl->getVisible();
		if (wasVisible)
		{
			_inventoryControl->Hide();
		}
		else
		{
			_inventoryControl->Show();
		}

		if (!wasVisible)
		{
			SoundController::getInstance()->PlayBuffer(L"Sound/iCreateWindow.wav");
		}
	}

	void GameSceneHotkeys::ToggleCharacterInfo(HotkeyContext context)
	{
		if (_characterInfoWindow == nullptr)
		{
			return;
		}

		bool wasVisible = _characterInfoWindow->getVisible();
		if (wasVisible)
		{
			_characterInfoWindow->HideWindow();
		}
		else
		{
			_characterInfoWindow->ShowWindow();
		}

		if (!wasVisible)
		{
			SoundController::getInstance()->PlayBuffer(L"Sound/iCreateWindow.wav");
		}
	}

	void GameSceneHotkeys::ToggleMoveCommand(HotkeyContext context)
	{
		if (NpcShopControl::getInstance()->getVisible())
		{

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
