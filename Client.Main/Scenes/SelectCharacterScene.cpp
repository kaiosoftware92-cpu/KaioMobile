//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "SelectCharacterScene.h"
#include "../MuGame.h"
#include "../Constants.h"

using namespace Client::Main::Controls::UI;
using namespace Client::Main::Controls::UI::Common;
using namespace Client::Main::Controls::UI::Game;
using namespace Client::Main::Controls::UI::SelectCharacter;
using namespace Client::Main::Controllers;
using namespace Client::Main::Core::Client;
using namespace Client::Main::Graphics;
using namespace Client::Main::Helpers;
using namespace Client::Main::Models;
using namespace Client::Main::Networking;
using namespace Client::Main::Objects::Player;
using namespace Client::Main::Worlds;
using namespace Client::Main::Scenes::SelectCharacter;
using namespace Microsoft::Extensions::Logging;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;
using namespace MUnique::OpenMU::Network::Packets;

namespace Client::Main::Scenes
{

Color *const SelectCharacterScene::Theme::BgDarkest = new Color(8, 10, 14, 252);
Color *const SelectCharacterScene::Theme::BgDark = new Color(16, 20, 26, 250);
Color *const SelectCharacterScene::Theme::BgMid = new Color(24, 30, 38, 248);
Color *const SelectCharacterScene::Theme::BgLight = new Color(35, 42, 52, 245);
Color *const SelectCharacterScene::Theme::BgLighter = new Color(48, 56, 68, 240);
Color *const SelectCharacterScene::Theme::Accent = new Color(212, 175, 85);
Color *const SelectCharacterScene::Theme::AccentBright = new Color(255, 215, 120);
Color *const SelectCharacterScene::Theme::AccentDim = new Color(140, 115, 55);
Color *const SelectCharacterScene::Theme::AccentGlow = new Color(255, 200, 80, 40);
Color *const SelectCharacterScene::Theme::Secondary = new Color(90, 140, 200);
Color *const SelectCharacterScene::Theme::SecondaryBright = new Color(130, 180, 240);
Color *const SelectCharacterScene::Theme::SecondaryDim = new Color(50, 80, 120);
Color *const SelectCharacterScene::Theme::BorderOuter = new Color(5, 6, 8, 255);
Color *const SelectCharacterScene::Theme::BorderInner = new Color(60, 70, 85, 200);
Color *const SelectCharacterScene::Theme::BorderHighlight = new Color(100, 110, 130, 120);
Color *const SelectCharacterScene::Theme::TextWhite = new Color(240, 240, 245);
Color *const SelectCharacterScene::Theme::TextGold = new Color(255, 220, 130);
Color *const SelectCharacterScene::Theme::TextGray = new Color(160, 165, 175);
Color *const SelectCharacterScene::Theme::TextDark = new Color(100, 105, 115);
Color *const SelectCharacterScene::Theme::Success = new Color(80, 200, 120);
Color *const SelectCharacterScene::Theme::Warning = new Color(240, 180, 60);
Color *const SelectCharacterScene::Theme::Danger = new Color(220, 80, 80);

//C# TO C++ CONVERTER TODO TASK: Throw expressions are not converted by C# to C++ Converter:
//ORIGINAL LINE: _characters = characters ? characters : new List<(string getName(), CharacterClassNumber Class, ushort Level, byte[] Appearance)*>();
	SelectCharacterScene::SelectCharacterScene(std::vector<(std::wstring Name, CharacterClassNumber Class, unsigned short Level, unsigned char[] Appearance)*> &characters, NetworkManager *networkManager) : _characters(characters ? characters : std::vector<(std::wstring getName(), CharacterClassNumber Class, unsigned short Level, unsigned char[] Appearance)*>()), _networkManager((networkManager != nullptr) ? networkManager : throw std::invalid_argument("networkManager"))
	{
		_logger = MuGame::getAppLoggerFactory()->CreateLogger<SelectCharacterScene*>();

		_loadingScreen = new LoadingScreenControl();
		_loadingScreen->setVisible(true);
		_loadingScreen->setMessage(L"Loading Characters...");
		getControls()->Add(_loadingScreen);
		_loadingScreen->BringToFront();

		InitializeModernUI();

		try
		{
			_backgroundTexture = MuGame::getInstance()->Content->Load<Texture2D*>(L"Background");
		}
		catch (const std::runtime_error &ex)
		{
			_logger == nullptr ? nullptr : _logger->LogDebug(StringHelper::formatSimple(L"[SelectCharacterScene] Background load failed: {0}", ex.what()));
		}

		_progressBar = new ProgressBarControl();
		getControls()->Add(_progressBar);

		SubscribeToNetworkEvents();
	}

	void SelectCharacterScene::DisableDayNightCycleForScene()
	{
		if (_dayNightPatched)
		{
			return;
		}

		_dayNightPatched = true;
		_previousDayNightEnabled = Constants::ENABLE_DAY_NIGHT_CYCLE;
		_previousSunDirection = Constants::SUN_DIRECTION;
		Constants::ENABLE_DAY_NIGHT_CYCLE = false;
		SunCycleManager::ResetToDefault();
	}

	void SelectCharacterScene::RestoreDayNightCycle()
	{
		if (!_dayNightPatched)
		{
			return;
		}

		Constants::ENABLE_DAY_NIGHT_CYCLE = _previousDayNightEnabled;
		Constants::SUN_DIRECTION = _previousSunDirection;
		_dayNightPatched = false;
	}

	void SelectCharacterScene::UpdateLoadProgress(const std::wstring &message, float progress)
	{
		MuGame::ScheduleOnMainThread([&] ()
		{
			if (_loadingScreen != nullptr && _loadingScreen->getVisible())
			{
				_loadingScreen->setMessage(message);
				_loadingScreen->setProgress(progress);
			}
		});
	}

	void SelectCharacterScene::InitializeModernUI()
	{
		// Previous/Next character arrows (disabled)
		_previousCharacterButton = CreateModernNavigationButton(L"<");
		_previousCharacterButton->Click->addListener([&] (s, e)
		{
			MoveSelection(-1);
		});
		_previousCharacterButton->setEnabled(false);
		_previousCharacterButton->setVisible(false);
		getControls()->Add(_previousCharacterButton);

		_nextCharacterButton = CreateModernNavigationButton(L">");
		_nextCharacterButton->Click->addListener([&] (s, e)
		{
			MoveSelection(1);
		});
		_nextCharacterButton->setEnabled(false);
		_nextCharacterButton->setVisible(false);
		getControls()->Add(_nextCharacterButton);

		// Action buttons
		_enterGameButton = CreateModernButton(L"ENTER GAME", Theme::Success);
		_enterGameButton->Click->addListener(L"OnEnterGameButtonClick", [&] (std::any sender, System::EventArgs e) {OnEnterGameButtonClick(sender, e);});
		getControls()->Add(_enterGameButton);

		_createCharacterButton = CreateModernButton(L"CREATE CHARACTER", Theme::Secondary);
		_createCharacterButton->Click->addListener(L"OnCreateCharacterButtonClick", [&] (std::any sender, System::EventArgs e) {OnCreateCharacterButtonClick(sender, e);});
		getControls()->Add(_createCharacterButton);

		_deleteCharacterButton = CreateModernButton(L"DELETE CHARACTER", Theme::Danger);
		_deleteCharacterButton->Click->addListener(L"OnDeleteCharacterButtonClick", [&] (std::any sender, System::EventArgs e) {OnDeleteCharacterButtonClick(sender, e);});
		getControls()->Add(_deleteCharacterButton);

		_exitButton = CreateModernButton(L"EXIT", Theme::BgLight);

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
