//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "GameScenePlayerMenuController.h"
#include "../GameScene.h"

using namespace Client::Main::Controllers;
using namespace Client::Main::Controls;
using namespace Client::Main::Controls::UI;
using namespace Client::Main::Controls::UI::Game;
using namespace Client::Main::Models;
using namespace Client::Main::Objects::Player;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Input;

namespace Client::Main::Scenes
{

//C# TO C++ CONVERTER TODO TASK: Throw expressions are not converted by C# to C++ Converter:
//ORIGINAL LINE: public GameScenePlayerMenuController(GameScene scene, System.Action<string> whisperRequested, System.Action<ushort, string> duelRequested)
	GameScenePlayerMenuController::GameScenePlayerMenuController(GameScene *scene, std::function<void(const std::wstring&)> whisperRequested, std::function<void(unsigned short, const std::wstring&)> duelRequested) : _scene((scene != nullptr) ? scene : throw std::invalid_argument("scene")), _whisperRequested(whisperRequested), _duelRequested(duelRequested)
	{
	}

	void GameScenePlayerMenuController::Initialize()
	{
		if (_playerMenuHint != nullptr)
		{
			return;
		}

		_playerMenuHint = new LabelControl();
		_playerMenuHint->setText(L"ALT + RMB: player menu");
		_playerMenuHint->setFontSize(11.0f);
		_playerMenuHint->setPadding(Margin());
		_playerMenuHint->getPadding().Left = 6;
		_playerMenuHint->getPadding().Right = 6;
		_playerMenuHint->getPadding().Top = 4;
		_playerMenuHint->getPadding().Bottom = 4;
		Color tempVar(0, 0, 0, 180);
		_playerMenuHint->setBackgroundColor(&tempVar);
		_playerMenuHint->setTextColor(Color::White);
		_playerMenuHint->setHasShadow(true);
		_playerMenuHint->setVisible(false);
		_playerMenuHint->setInteractive(false);
		_scene->getControls()->Add(_playerMenuHint);
		_playerMenuHint->BringToFront();
	}

	bool GameScenePlayerMenuController::getIsMenuVisible() const
	{
		return _playerContextMenu == nullptr ? nullptr : _playerContextMenu->getVisible() == true;
	}

	void GameScenePlayerMenuController::HideMenu()
	{
		if (_playerContextMenu == nullptr ? nullptr : _playerContextMenu->getVisible() == true)
		{
			_playerContextMenu->setVisible(false);
			_playerMenuHintCooldown = PlayerMenuHintCooldownSeconds;
		}
	}

	void GameScenePlayerMenuController::ResetOnWorldUnavailable()
	{
		if (_playerContextMenu == nullptr ? nullptr : _playerContextMenu->getVisible() == true)
		{
			_playerContextMenu->setVisible(false);
		}
		if (_playerMenuHint == nullptr ? nullptr : _playerMenuHint->getVisible() == true)
		{
			_playerMenuHint->setVisible(false);
		}
		_playerMenuHoverTime = 0;
		_playerMenuHoverId = std::nullopt;
		_playerMenuHintCooldown = 0;
		_playerMenuHintAlpha = 0;
	}

	void GameScenePlayerMenuController::Update(GameTime *gameTime, KeyboardState *keyboardState, MouseState *uiMouse, MouseState *prevUiMouse)
	{
		bool contextMenuOpened = false;

		PlayerObject *hoveredPlayer = dynamic_cast<PlayerObject*>(_scene->getMouseHoverObject());
		if (!_scene->getIsMouseInputConsumedThisFrame() && hoveredPlayer != nullptr && hoveredPlayer != _scene->getHero())
		{
			bool altPressed = keyboardState->IsKeyDown(Keys->LeftAlt) || keyboardState->IsKeyDown(Keys->RightAlt);
			bool rightClickReleased = prevUiMouse->RightButton == ButtonState::Pressed && uiMouse->RightButton == ButtonState::Released;

			if (altPressed && rightClickReleased)
			{
				ShowPlayerContextMenu(hoveredPlayer, uiMouse->Position);
				_scene->SetMouseInputConsumed();
				contextMenuOpened = true;
			}
		}

		if (_playerContextMenu == nullptr ? nullptr : _playerContextMenu->getVisible() == true && !contextMenuOpened)
		{
			bool clickReleasedOutside = ((prevUiMouse->LeftButton == ButtonState::Pressed && uiMouse->LeftButton == ButtonState::Released) || (prevUiMouse->RightButton == ButtonState::Pressed && uiMouse->RightButton == ButtonState::Released)) && !_playerContextMenu->getIsMouseOver();

			bool targetMissing = !IsPlayerAvailable(_playerContextMenu->getTargetPlayerId());

			if (clickReleasedOutside || targetMissing)
			{
				_playerContextMenu->setVisible(false);
				_playerMenuHintCooldown = PlayerMenuHintCooldownSeconds;
			}
		}

		UpdatePlayerMenuHint(gameTime, keyboardState, dynamic_cast<PlayerObject*>(_scene->getMouseHoverObject()), uiMouse->Position);
	}

	void GameScenePlayerMenuController::ShowPlayerContextMenu(PlayerObject *targetPlayer, Point *mousePos)
	{
		if (_playerContextMenu == nullptr)
		{
			_playerContextMenu = new PlayerContextMenu();
			_scene->getControls()->Add(_playerContextMenu);
			_playerContextMenu->WhisperRequested->addListener(L"_whisperRequested", _whisperRequested);
			_playerContextMenu->DuelRequested->addListener(L"_duelRequested", _duelRequested);
		}

		_playerContextMenu->SetTarget(targetPlayer->getNetworkId(), targetPlayer->getName());
		_playerContextMenu->SetDuelButtonEnabled(true);
		_playerContextMenu->ShowAt(mousePos->X, mousePos->Y);
		_playerContextMenu->BringToFront();
		_playerMenuHintCooldown = PlayerMenuHintCooldownSeconds;
		_playerMenuHintAlpha = 0;
		if (_playerMenuHint != nullptr)
		{
			_playerMenuHint->setVisible(false);
		}
	}

	void GameScenePlayerMenuController::UpdatePlayerMenuHint(GameTime *gameTime, KeyboardState *keyboardState, PlayerObject *hoveredPlayer, Point *mousePos)
	{
		constexpr double hintDelaySeconds = 0.35;
		double dt = gameTime->ElapsedGameTime.TotalSeconds;

		if (_playerMenuHintCooldown > 0)
		{
			_playerMenuHintCooldown = std::max(0, _playerMenuHintCooldown - dt);
		}

		bool ctrlDown = keyboardState->IsKeyDown(Keys->LeftControl) || keyboardState->IsKeyDown(Keys->RightControl);
		bool menuOpen = _playerContextMenu == nullptr ? nullptr : _playerContextMenu->getVisible() == true;
		bool playerValid = hoveredPlayer != nullptr && hoveredPlayer != _scene->getHero() && hoveredPlayer->getWorld() == _scene->World;
		bool shouldShow = playerValid && !ctrlDown && !menuOpen && _playerMenuHintCooldown <= 0;

		if (!playerValid)
		{
			_playerMenuHoverId = std::nullopt;
			_playerMenuHoverTime = 0;
		}

		if (shouldShow && hoveredPlayer != nullptr && _playerMenuHoverId == hoveredPlayer->getNetworkId())
		{
			_playerMenuHoverTime += gameTime->ElapsedGameTime.TotalSeconds;
		}
		else if (hoveredPlayer != nullptr)
		{
			_playerMenuHoverId = std::make_optional(hoveredPlayer->getNetworkId());
			_playerMenuHoverTime = 0;
		}

		bool pastDelay = _playerMenuHoverTime >= hintDelaySeconds;
		float targetAlpha = (shouldShow && pastDelay) ? 1.0f : 0.0f;
		_playerMenuHintAlpha = MathHelper::Lerp(_playerMenuHintAlpha, targetAlpha, static_cast<float>(std::min(1, dt * 8)));

		if (_playerMenuHint == nullptr)
		{
			return;
		}

		_playerMenuHint->setAlpha(_playerMenuHintAlpha);

		if (_playerMenuHintAlpha < 0.01f)
		{
			_playerMenuHint->setVisible(false);

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
