//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "LoginScene.h"
#include "../MuGame.h"
#include "../Constants.h"

using namespace Client::Main::Controllers;
using namespace Client::Main::Controls::UI;
using namespace Client::Main::Controls::UI::Login;
using namespace Client::Main::Core::Client;
using namespace Client::Main::Core::Models;
using namespace Client::Main::Models;
using namespace Client::Main::Networking;
using namespace Client::Main::Worlds;
using namespace Client::Main::Graphics;
using namespace Microsoft::Extensions::Logging;
using namespace Microsoft::Xna::Framework;
using namespace MUnique::OpenMU::Network::Packets;
using namespace MUnique::OpenMU::Network::Packets::ServerToClient;

namespace Client::Main::Scenes
{

	LoginScene::LoginScene()
	{
//C# TO C++ CONVERTER TODO TASK: Throw expressions are not converted by C# to C++ Converter:
//ORIGINAL LINE: _logger = MuGame.AppLoggerFactory == null ? null : MuGame.AppLoggerFactory.CreateLogger<LoginScene>() ?? throw new InvalidOperationException("LoggerFactory not initialized in MuGame");
		_logger = MuGame::getAppLoggerFactory() == nullptr ? nullptr : ((MuGame::getAppLoggerFactory()->CreateLogger<LoginScene*>()) != nullptr) ? MuGame::getAppLoggerFactory()->CreateLogger<LoginScene*>() : throw InvalidOperationException("LoggerFactory not initialized in MuGame");
		_logger->LogInformation(L"LoginScene constructor called.");

		_statusLabel = new LabelControl();
		_statusLabel->setText(L"Status: Initializing...");
		_statusLabel->setX(10);
		_statusLabel->setY(10);
		_statusLabel->setFontSize(14);
		_statusLabel->setTextColor(Color::Yellow);
		_statusLabel->setVisible(true);
		getControls()->Add(_statusLabel);

		_loginDialog = new LoginDialog();
		_loginDialog->setVisible(false);
		_loginDialog->setAlign(ControlAlign::HorizontalCenter | ControlAlign::VerticalCenter);
		_loginDialog->LoginAttempt->addListener(L"LoginDialog_LoginAttempt", [&] (std::any sender, System::EventArgs e) {LoginDialog_LoginAttempt(sender, e);});
		getControls()->Add(_loginDialog);

		// Server selection UI elements are initialized later in InitializeServerSelectionUI
		_nonEventGroup = nullptr;
		_eventGroup = nullptr;
		_serverList = nullptr;
	}

	void LoginScene::DisableDayNightCycleForScene()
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

	void LoginScene::RestoreDayNightCycle()
	{
		if (!_dayNightPatched)
		{
			return;
		}

		Constants::ENABLE_DAY_NIGHT_CYCLE = _previousDayNightEnabled;
		Constants::SUN_DIRECTION = _previousSunDirection;
		_dayNightPatched = false;
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: protected override async Task LoadSceneContentWithProgress(System.Action<string, float> progressCallback)
	Task *LoginScene::LoadSceneContentWithProgress(std::function<void(const std::wstring&, float)> progressCallback)
	{
		// Overall LoginScene progress: 0.0 to 1.0
		// Let's say Network Init is 0% to 20% (0.0 to 0.2 progress)
		// World Loading is 20% to 70% (0.2 to 0.7 progress)
		// Sound & UI checks are 70% to 90% (0.7 to 0.9 progress)

		DisableDayNightCycleForScene();
		progressCallback == nullptr ? nullptr : progressCallback->Invoke(L"Initializing Network Manager...", 0.05f);
		Client.Main.Networking.NetworkManager tempVar = MuGame.getNetwork();
//C# TO C++ CONVERTER TODO TASK: Throw expressions are not converted by C# to C++ Converter:
//ORIGINAL LINE: _networkManager = MuGame.Network ?? throw new InvalidOperationException("NetworkManager not initialized in MuGame");
		_networkManager = (tempVar != nullptr) ? tempVar : throw InvalidOperationException("NetworkManager not initialized in MuGame");
		SubscribeToNetworkEvents();
		progressCallback == nullptr ? nullptr : progressCallback->Invoke(L"Network Manager Ready.", 0.20f);

		progressCallback == nullptr ? nullptr : progressCallback->Invoke(L"Loading Login World...", 0.21f);

		getWorld() == nullptr ? nullptr : getWorld()->Dispose();
		auto loginWorld = new NewLoginWorld();
		getControls()->Add(loginWorld);
		// Assuming NewLoginWorld.Initialize() is relatively fast.
		// If it were slow, it would need its own progress reporting that this method would scale.
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await loginWorld->Initialize();
		setWorld(loginWorld);

		progressCallback == nullptr ? nullptr : progressCallback->Invoke(L"Login World Loaded.", 0.70f);

		if (loginWorld->getTerrain() != nullptr)
		{
			loginWorld->getTerrain()->setAmbientLight(0.2f);
		}

		progressCallback == nullptr ? nullptr : progressCallback->Invoke(L"Playing Login Theme...", 0.75f);
		SoundController::getInstance()->PlayBackgroundMusic(L"Music/login_theme.mp3");

		UpdateStatusLabel(_networkManager->getCurrentState());

		progressCallback == nullptr ? nullptr : progressCallback->Invoke(L"Checking Connection State...", 0.80f);
		if (_networkManager->getCurrentState() == ClientConnectionState::Initial || _networkManager->getCurrentState() == ClientConnectionState::Disconnected)
		{
			_logger->LogInformation(L"LoginScene loaded, initiating connection to Connect Server...");
			_ = _networkManager->ConnectToConnectServerAsync(); // Fire and forget
		}
		else if (_networkManager->getCurrentState() >= ClientConnectionState::ConnectedToConnectServer)
		{
			_logger->LogInformation(L"LoginScene loaded, NetworkManager already connected or connecting. State: {State}", _networkManager->getCurrentState());

			if (!_uiInitialized && _networkManager->getCurrentState() >= ClientConnectionState::ReceivedServerList)
			{
				InitializeServerSelectionUI(); // Ensure UI exists before applying visibility rules
			}

			HandleConnectionStateChange(this, _networkManager->getCurrentState());

			EnsureServerListPopulatedFromCache();
		}
		progressCallback == nullptr ? nullptr : progressCallback->Invoke(L"Login Scene Setup Complete.", 0.90f);

//C# TO C++ CONVERTER TODO TASK: A 'delete loginWorld' statement was not added since loginWorld was passed to a method or constructor. Handle memory management manually.
	}

	Task *LoginScene::Load()
	{
		// This will be called by base.InitializeWithProgressReporting if LoadSceneContentWithProgress isn't overridden
		// or if super.Load() is called. For our new structure, direct work is in LoadSceneContentWithProgress.
		_logger->LogDebug(L"LoginScene.Load() was called (likely by base). Main work in LoadSceneContentWithProgress.");
		return Task::CompletedTask;
	}

	LoginScene::~LoginScene()
	{
		delete _loginDialog;
		delete _nonEventGroup;
		delete _eventGroup;
		delete _serverList;
		delete _statusLabel;
		delete _previousSunDirection;
		delete _networkManager;
		delete _logger;
		_logger == nullptr ? nullptr : _logger->LogDebug(L"Disposing LoginScene, unsubscribing from network events.");
		UnsubscribeFromNetworkEvents();
		RestoreDayNightCycle();
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//		base.Dispose();
	}

	void LoginScene::InitializeServerSelectionUI()
	{
		if (_uiInitialized)
		{
			return;
		}
		_logger->LogInformation(L"Initializing Server Selection UI...");

		_nonEventGroup = new ServerGroupSelector(false);
		_nonEventGroup->setAlign(ControlAlign::HorizontalCenter | ControlAlign::VerticalCenter);
		_nonEventGroup->setMargin(Margin());
		_nonEventGroup->getMargin().Left = -220;

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
