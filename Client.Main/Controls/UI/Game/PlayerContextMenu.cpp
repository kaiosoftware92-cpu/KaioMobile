#include "PlayerContextMenu.h"
#include "../../../MuGame.h"

using namespace Client::Main;
using namespace Client::Main::Controls::UI::Common;
using namespace Client::Main::Controllers;
using namespace Microsoft::Extensions::Logging;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Controls::UI::Game
{

ILogger *const PlayerContextMenu::_logger = MuGame::getAppLoggerFactory() == nullptr ? nullptr : MuGame::getAppLoggerFactory()->CreateLogger<PlayerContextMenu*>();

	PlayerContextMenu::PlayerContextMenu() : _partyButton(buttons::party), _tradeButton(buttons::trade), _duelButton(buttons::duel), _storeButton(buttons::store), _whisperButton(buttons::whisper)
	{
		setAutoViewSize(false);
		Point tempVar(170, 150);
		setControlSize(&tempVar);
		setViewSize(getControlSize());
		Color tempVar2(30, 30, 50, 240);
		setBackgroundColor(&tempVar2);
		Color tempVar3(100, 100, 150, 255);
		setBorderColor(&tempVar3);
		setBorderThickness(1);
		setInteractive(true);
		setVisible(false);

		auto buttons = CreateButtons();

		_partyButton->Click->addListener(L"OnPartyInviteClicked", [&] (std::any sender, System::EventArgs e) {OnPartyInviteClicked(sender, e);});
		_tradeButton->Click->addListener(L"OnTradeRequestClicked", [&] (std::any sender, System::EventArgs e) {OnTradeRequestClicked(sender, e);});
		_duelButton->Click->addListener(L"OnDuelRequestClicked", [&] (std::any sender, System::EventArgs e) {OnDuelRequestClicked(sender, e);});
		_storeButton->Click->addListener(L"OnStoreRequestClicked", [&] (std::any sender, System::EventArgs e) {OnStoreRequestClicked(sender, e);});
		_whisperButton->Click->addListener(L"OnWhisperClicked", [&] (std::any sender, System::EventArgs e) {OnWhisperClicked(sender, e);});

		getControls()->Add(_partyButton);
		getControls()->Add(_tradeButton);
		getControls()->Add(_duelButton);
		getControls()->Add(_storeButton);
		getControls()->Add(_whisperButton);
	}

	void PlayerContextMenu::SetTarget(unsigned short playerId, const std::wstring &playerName)
	{
		_targetPlayerId = playerId;
		_targetPlayerName = (playerName != nullptr) ? playerName : L"";
	}

	unsigned short PlayerContextMenu::getTargetPlayerId() const
	{
		return _targetPlayerId;
	}

	std::wstring PlayerContextMenu::getTargetPlayerName() const
	{
		return _targetPlayerName;
	}

	void PlayerContextMenu::SetDuelButtonEnabled(bool enabled)
	{
		_duelButton->setEnabled(enabled);
	}

	void PlayerContextMenu::ShowAt(int x, int y)
	{
		setX(x);
		setY(y);

		// Clamp to screen bounds
		int maxX = UiScaler::getVirtualSize()->X - getViewSize()->X;
		int maxY = UiScaler::getVirtualSize()->Y - getViewSize()->Y;
		setX(Math::Clamp(getX(), 0, maxX));
		setY(Math::Clamp(getY(), 0, maxY));

		setVisible(true);
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: private async void OnPartyInviteClicked(Object sender, EventArgs e)
	void PlayerContextMenu::OnPartyInviteClicked(std::any sender, EventArgs *e)
	{
		_logger == nullptr ? nullptr : _logger->LogInformation(StringHelper::formatSimple(L"Party invite requested for player: {0} (ID: {1})", _targetPlayerName, _targetPlayerId));

		auto characterService = MuGame::getNetwork() == nullptr ? nullptr : MuGame::getNetwork()->GetCharacterService();
		if (characterService != nullptr)
		{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
			await characterService->SendPartyInviteAsync(_targetPlayerId);
		}
		else
		{
			_logger == nullptr ? nullptr : _logger->LogWarning(L"CharacterService not available for party invite");
		}

		setVisible(false);
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: private async void OnTradeRequestClicked(Object sender, EventArgs e)
	void PlayerContextMenu::OnTradeRequestClicked(std::any sender, EventArgs *e)
	{
		_logger == nullptr ? nullptr : _logger->LogInformation(StringHelper::formatSimple(L"Trade request sent to player: {0} (ID: {1})", _targetPlayerName, _targetPlayerId));

		auto characterService = MuGame::getNetwork() == nullptr ? nullptr : MuGame::getNetwork()->GetCharacterService();
		if (characterService != nullptr)
		{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
			await characterService->SendTradeRequestAsync(_targetPlayerId);
		}
		else
		{
			_logger == nullptr ? nullptr : _logger->LogWarning(L"CharacterService not available for trade request");
		}

		setVisible(false);
	}

	void PlayerContextMenu::OnDuelRequestClicked(std::any sender, EventArgs *e)
	{
		_logger == nullptr ? nullptr : _logger->LogInformation(L"Duel request clicked for player: {Name} (ID: {Id})", _targetPlayerName, _targetPlayerId);
		DuelRequested +== nullptr ? nullptr : DuelRequested::Invoke(_targetPlayerId, _targetPlayerName);

		setVisible(false);
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: private async void OnStoreRequestClicked(Object sender, EventArgs e)
	void PlayerContextMenu::OnStoreRequestClicked(std::any sender, EventArgs *e)
	{
		_logger == nullptr ? nullptr : _logger->LogInformation(StringHelper::formatSimple(L"Requesting store list from player: {0} (ID: {1})", _targetPlayerName, _targetPlayerId));

		auto characterService = MuGame::getNetwork() == nullptr ? nullptr : MuGame::getNetwork()->GetCharacterService();
		if (characterService != nullptr)
		{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
			await characterService->SendPlayerStoreListRequestAsync(_targetPlayerId, _targetPlayerName);
		}
		else
		{
			_logger == nullptr ? nullptr : _logger->LogWarning(L"CharacterService not available for player store request");
		}

		setVisible(false);
	}

	void PlayerContextMenu::OnWhisperClicked(std::any sender, EventArgs *e)
	{
		_logger == nullptr ? nullptr : _logger->LogInformation(StringHelper::formatSimple(L"Starting whisper to player: {0} (ID: {1})", _targetPlayerName, _targetPlayerId));
		WhisperRequested +== nullptr ? nullptr : WhisperRequested::Invoke(_targetPlayerName);
		setVisible(false);
	}

	bool PlayerContextMenu::OnClick()
	{
		UIControl::OnClick();
		return true;
	}
}
