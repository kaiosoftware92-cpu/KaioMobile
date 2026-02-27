//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "PauseMenuControl.h"
#include "../../LabelControl.h"
#include "../../../../Models/ControlAlign.h"
#include "../NpcShop/NpcShopControl.h"
#include "../Vault/VaultControl.h"
#include "../../../../Constants.h"
#include "../../../GameControl.h"

using namespace Microsoft::Xna::Framework;
using namespace Client::Main::Controls::UI::Common;
using namespace Client::Main::Scenes;
using namespace Client::Main::Networking;
using namespace Client::Main::Networking::Services;
using namespace Microsoft::Extensions::Logging;
using namespace Client::Main::Core::Client;
using namespace Client::Main;
using namespace Client::Main::Controllers;
using namespace Client::Main::Controls::UI::Game;
using namespace Client::Main::Graphics;
using namespace Client::Main::Helpers;
using namespace MUnique::OpenMU::Network::Packets;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Controls::UI::Game::PauseMenu
{

	PauseMenuControl::PauseMenuControl()
	{
		setVisible(false);
		setInteractive(true);
		setAutoViewSize(false);
		// Cover the full screen; BaseScene will position us at 0,0
		Point tempVar(UiScaler::getVirtualSize()->X, UiScaler::getVirtualSize()->Y);
		setViewSize(&tempVar);
		setControlSize(getViewSize());
		Color tempVar2(0, 0, 0, 180);
		setBackgroundColor(&tempVar2); // semi-transparent overlay

		// Center panel
		_panel = new PanelControl();
		_panel->setAutoViewSize(false);
		Point tempVar3(360, 400);
		_panel->setControlSize(&tempVar3);
		Point tempVar4(360, 400);
		_panel->setViewSize(&tempVar4);
		_panel->setAlign(Models::ControlAlign::HorizontalCenter | Models::ControlAlign::VerticalCenter);
		Color tempVar5(20, 20, 30, 230);
		_panel->setBackgroundColor(&tempVar5);
		Color tempVar6(80, 80, 120, 255);
		_panel->setBorderColor(&tempVar6);
		_panel->setBorderThickness(1);
		_panel->setInteractive(true);
		getControls()->Add(_panel);

		_titleLabel = new LabelControl();
		_titleLabel->setText(L"Menu");
		_titleLabel->setFontSize(18.0f);
		_titleLabel->setTextColor(Color::White);
		_titleLabel->setX(0);
		_titleLabel->setY(18);
		_titleLabel->setAlign(Models::ControlAlign::HorizontalCenter);
		_panel->getControls()->Add(_titleLabel);

		int btnWidth = 280;
		int btnHeight = 40;
		int x = (_panel->getViewSize()->X - btnWidth) / 2;
		int y = 60;
		int spacing = 18;

		_btnResume = CreateButton(L"Resume", x, y, btnWidth, btnHeight);
		_btnResume->Click->addListener([&] (s, e)
		{
			ResumeClicked +== nullptr ? nullptr : ResumeClicked::Invoke(this, EventArgs::Empty);
			setVisible(false);
			if (_optionsPanel != nullptr)
			{
				_optionsPanel->setVisible(false);
			}
		});
		_panel->getControls()->Add(_btnResume);
		y += btnHeight + spacing;

		_btnCharacterSelect = CreateButton(L"Return to Character Select", x, y, btnWidth, btnHeight);
		_btnCharacterSelect->Click += async[&] (s, e)
		{
			if (_returnInProgress)
			{
				return; // prevent reentrancy / double-requests
			}
			_returnInProgress = true;
			try
			{
				CharacterSelectClicked +== nullptr ? nullptr : CharacterSelectClicked::Invoke(this, EventArgs::Empty);
				await HandleReturnToCharacterSelectAsync();
			}
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the exception 'finally' clause:
			finally
			{
				_returnInProgress = false;
			}
		};
		_panel->getControls()->Add(_btnCharacterSelect);
		y += btnHeight + spacing;

		_btnServerSelect = CreateButton(L"Return to Server Select", x, y, btnWidth, btnHeight);
		_btnServerSelect->Click += async[&] (s, e)
		{
			ServerSelectClicked +== nullptr ? nullptr : ServerSelectClicked::Invoke(this, EventArgs::Empty);
			await HandleReturnToServerSelectAsync();
		};
		_panel->getControls()->Add(_btnServerSelect);
		y += btnHeight + spacing;

		_btnOptions = CreateButton(L"Options", x, y, btnWidth, btnHeight);
		_btnOptions->Click->addListener([&] (s, e)
		{
			OptionsClicked +== nullptr ? nullptr : OptionsClicked::Invoke(this, EventArgs::Empty);
			ToggleOptionsPanel();
		});
		_panel->getControls()->Add(_btnOptions);
		y += btnHeight + spacing;

		_btnExit = CreateButton(L"Exit Game", x, y, btnWidth, btnHeight);
		_btnExit->Click += async[&] (s, e)
		{
			if (_exitInProgress)
			{
				return;
			}
			_exitInProgress = true;
			try
			{
				ExitClicked +== nullptr ? nullptr : ExitClicked::Invoke(this, EventArgs::Empty);
				await HandleExitAsync();
			}
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the exception 'finally' clause:
			finally
			{
				_exitInProgress = false;
			}
		};
		_panel->getControls()->Add(_btnExit);
	}

	ButtonControl *PauseMenuControl::CreateButton(const std::wstring &text, int x, int y, int width, int height)
	{

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
