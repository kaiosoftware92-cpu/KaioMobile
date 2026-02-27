#include "PartyPanelControl.h"
#include "../../../../MuGame.h"
#include "PartyMemberControl.h"

using namespace Client::Main::Core::Client;
using namespace Client::Main::Models;
using namespace Microsoft::Extensions::Logging;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Controls::UI::Game::Party
{

	PartyPanelControl::PartyPanelControl() : _logger(MuGame::getAppLoggerFactory()->CreateLogger<PartyPanelControl*>())
	{
		setAlign(ControlAlign::Top | ControlAlign::Left);
		setMargin(Margin());
		getMargin().Top = 10;
		getMargin().Left = 10;
		setVisible(false);
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *PartyPanelControl::Load()
	{
		_partyManager = MuGame::getNetwork()->GetPartyManager();
		_characterState = MuGame::getNetwork()->GetCharacterState();

		if (_partyManager != nullptr)
		{
			_partyManager->PartyUpdated->addListener(L"OnPartyUpdated", [&] () {OnPartyUpdated();});
		}
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await UIControl::Load();
	}

	void PartyPanelControl::OnPartyUpdated()
	{
		_logger->LogDebug(L"PartyPanelControl.OnPartyUpdated fired.");
		// Clear previous controls to rebuild the list
		for (auto control : getControls())
		{
			delete control;
		}
		getControls()->Clear();

		auto members = _partyManager->GetPartyMembers();
		_logger->LogDebug(L"Party contains {Count} members.", members->Count);

		if (members->Count <= 1)
		{
			setVisible(false);
			_logger->LogDebug(L"Party empty, hiding panel.");
			return;
		}

		setVisible(true);
		_logger->LogDebug(L"Party not empty, showing panel.");
		int currentY = 0;
		for (auto member : *members)
		{
			auto memberControl = new PartyMemberControl();
			memberControl->setY(currentY);

			bool isCurrentPlayer = IsCurrentPlayer(member);

			memberControl->UpdateData(member, isCurrentPlayer);
			getControls()->Add(memberControl);
			// Initialize is needed so child controls (labels, etc.) can load their resources.
			_ = memberControl->Initialize();
			currentY += memberControl->getViewSize()->Y + VerticalSpacing;

//C# TO C++ CONVERTER TODO TASK: A 'delete memberControl' statement was not added since memberControl was passed to a method or constructor. Handle memory management manually.
		}
	}

	bool PartyPanelControl::IsCurrentPlayer(PartyMemberInfo *member)
	{
		if (_characterState == nullptr)
		{
			return false;
		}

		if (!member->getName().empty() && !_characterState->getName().empty())
		{
//C# TO C++ CONVERTER TODO TASK: The following .NET 'String.Equals' reference is not converted:
			return std::wstring::Equals(member->getName(), _characterState->getName(), System::StringComparison::OrdinalIgnoreCase);
		}

		if (member->getId() != 0 && _characterState->getId() != 0)
		{
			return member->getId() == _characterState->getId();
		}

		return false;
	}

	void PartyPanelControl::Update(GameTime *gameTime)
	{
		UIControl::Update(gameTime);

		if (!getVisible())
		{
			_timeSinceLastUpdate = 0;
			return;
		}

		_timeSinceLastUpdate += gameTime->ElapsedGameTime.TotalSeconds;

		if (_timeSinceLastUpdate >= UpdateIntervalSeconds)
		{
			_timeSinceLastUpdate = 0;
			_logger->LogTrace(L"PartyPanel timer elapsed. Requesting party list update.");

			auto characterService = MuGame::getNetwork() == nullptr ? nullptr : MuGame::getNetwork()->GetCharacterService();
			if (characterService != nullptr)
			{
				_ = characterService->RequestPartyListAsync();
			}
		}
	}

	PartyPanelControl::~PartyPanelControl()
	{
		delete _partyManager;
		delete _logger;
		delete _characterState;
		if (_partyManager != nullptr)
		{
			_partyManager->PartyUpdated->removeListener(L"OnPartyUpdated");
		}
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//		base.Dispose();
	}
}
