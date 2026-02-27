#pragma once

#include "BaseScene.h"
#include <string>
#include <vector>
#include <stdexcept>
#include <any>
#include <functional>
#include "stringhelper.h"

using namespace Client::Main::Controllers; // Needed for SoundController
using namespace Client::Main::Controls::UI;
using namespace Client::Main::Controls::UI::Login;
using namespace Client::Main::Core::Client;
using namespace Client::Main::Core::Models; // For ServerInfo
using namespace Client::Main::Models;
using namespace Client::Main::Networking;
using namespace Client::Main::Worlds;
using namespace Client::Main::Graphics;
using namespace Microsoft::Extensions::Logging;
using namespace Microsoft::Xna::Framework;
using namespace MUnique::OpenMU::Network::Packets; // Needed for CharacterClassNumber
using namespace MUnique::OpenMU::Network::Packets::ServerToClient;

namespace Client::Main::Scenes
{
	class LoginScene : public BaseScene
	{
		// Fields
	private:
		LoginDialog *_loginDialog;
		ServerGroupSelector *_nonEventGroup;
		ServerGroupSelector *_eventGroup;
		ServerList *_serverList;
		LabelControl *_statusLabel;
		ClientConnectionState _previousStateHandled = ClientConnectionState::Initial;

		bool _previousDayNightEnabled = false;
		Vector3 *_previousSunDirection;
		bool _dayNightPatched = false;

		NetworkManager *_networkManager;
		ILogger<LoginScene*> *_logger;
		bool _uiInitialized = false; // Flag for one-time UI initialization

		// Constructors
	public:
		LoginScene();

	private:
		void DisableDayNightCycleForScene();

		void RestoreDayNightCycle();

		// This method is now part of the new progress reporting system
	protected:
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: protected override async Task LoadSceneContentWithProgress(System.Action<string, float> progressCallback)
		Task *LoadSceneContentWithProgress(std::function<void(const std::wstring&, float)> progressCallback) override;

		// Public Methods
	public:
		Task *Load() override;

		virtual ~LoginScene();

		// Private Methods
	private:
		void InitializeServerSelectionUI();

		void SubscribeToNetworkEvents();

		void UnsubscribeFromNetworkEvents();

		// --- Network Event Handlers ---
		void HandleConnectionStateChange(std::any sender, ClientConnectionState newState);

		void UpdateUIVisibility(bool showServerSelectionUi, bool showLoginDialog, bool hideAll);

		void ResetServerSelectionUI();

		void LoginDialog_LoginAttempt(std::any sender, EventArgs *e);

		void HandleServerListReceived(std::any sender, std::vector<ServerInfo*> &servers);

		void EnsureServerListPopulatedFromCache();

		void PopulateServerList(std::vector<ServerInfo*> &servers);

		void HandleCharacterListReceived(std::any sender, std::vector<(std::wstring Name, CharacterClassNumber Class, unsigned short Level, unsigned char[] Appearance)*> &characters);

		void HandleLoginSuccess(std::any sender, EventArgs *e);

		void HandleLoginFailed(std::any sender, LoginResponse::LoginResult *reason);

		void HandleNetworkError(std::any sender, const std::wstring &errorMessage);

		// --- UI Event Handlers ---
		void NonEventGroup_SelectedIndexChanged(std::any sender, EventArgs *e);

		void EventGroup_SelectedIndexChanged(std::any sender, EventArgs *e);

		void ServerList_ServerClick(std::any sender, ServerSelectEventArgs *e);

		// --- Helper Methods ---
		void UpdateStatusLabel(ClientConnectionState state);
	};
}
