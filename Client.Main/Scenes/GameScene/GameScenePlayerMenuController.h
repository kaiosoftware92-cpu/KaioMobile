#pragma once

#include <string>
#include <cmath>
#include <functional>
#include <optional>

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Scenes { class GameScene; }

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
	class GameScenePlayerMenuController final
	{
	private:
		static constexpr double PlayerMenuHintCooldownSeconds = 0.3;

		GameScene *const _scene;
		const std::function<void(const std::wstring&)> _whisperRequested;
		const std::function<void(unsigned short, const std::wstring&)> _duelRequested;

		PlayerContextMenu *_playerContextMenu;
		LabelControl *_playerMenuHint;
		double _playerMenuHoverTime = 0;
		std::optional<unsigned short> _playerMenuHoverId;
		double _playerMenuHintCooldown = 0;
		float _playerMenuHintAlpha = 0;

	public:
		virtual ~GameScenePlayerMenuController()
		{
			delete _scene;
			delete _playerContextMenu;
			delete _playerMenuHint;
		}

//C# TO C++ CONVERTER TODO TASK: Throw expressions are not converted by C# to C++ Converter:
//ORIGINAL LINE: public GameScenePlayerMenuController(GameScene scene, System.Action<string> whisperRequested, System.Action<ushort, string> duelRequested)
		GameScenePlayerMenuController(GameScene *scene, std::function<void(const std::wstring&)> whisperRequested, std::function<void(unsigned short, const std::wstring&)> duelRequested);

		void Initialize();

		bool getIsMenuVisible() const;

		void HideMenu();

		void ResetOnWorldUnavailable();

		void Update(GameTime *gameTime, KeyboardState *keyboardState, MouseState *uiMouse, MouseState *prevUiMouse);

	private:
		void ShowPlayerContextMenu(PlayerObject *targetPlayer, Point *mousePos);

		void UpdatePlayerMenuHint(GameTime *gameTime, KeyboardState *keyboardState, PlayerObject *hoveredPlayer, Point *mousePos);

		bool IsPlayerAvailable(unsigned short playerId);
	};
}
