//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "ChaosMixControl.h"
#include "../Inventory/InventoryItem.h"
#include "../../../../MuGame.h"
#include "../../RequestDialog.h"
#include "../../../../Constants.h"

using namespace Client::Main;
using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Core::Client;
using namespace Client::Main::Core::Utilities;
using namespace Client::Main::Controls::UI;
using namespace Client::Main::Controls::UI::Common;
using namespace Client::Main::Controls::UI::Game::Common;
using namespace Client::Main::Controls::UI::Game::Inventory;
using namespace Client::Main::Helpers;
using namespace Client::Main::Networking;
using namespace Client::Main::Models;
using namespace Microsoft::Extensions::Logging;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;
using namespace Microsoft::Xna::Framework::Input;
using namespace MUnique::OpenMU::Network::Packets;
using namespace MUnique::OpenMU::Network::Packets::ClientToServer;
using namespace MUnique::OpenMU::Network::Packets::ServerToClient;

namespace Client::Main::Controls::UI::Game
{

Color *const ChaosMixControl::Theme::BgDarkest = new Color(8, 10, 14, 252);
Color *const ChaosMixControl::Theme::BgDark = new Color(16, 20, 26, 250);
Color *const ChaosMixControl::Theme::BgMid = new Color(24, 30, 38, 248);
Color *const ChaosMixControl::Theme::BgLight = new Color(35, 42, 52, 245);
Color *const ChaosMixControl::Theme::BgLighter = new Color(48, 56, 68, 240);
Color *const ChaosMixControl::Theme::Accent = new Color(212, 175, 85);
Color *const ChaosMixControl::Theme::AccentBright = new Color(255, 215, 120);
Color *const ChaosMixControl::Theme::AccentDim = new Color(140, 115, 55);
Color *const ChaosMixControl::Theme::AccentGlow = new Color(255, 200, 80, 40);
Color *const ChaosMixControl::Theme::Secondary = new Color(90, 140, 200);
Color *const ChaosMixControl::Theme::SecondaryBright = new Color(130, 180, 240);
Color *const ChaosMixControl::Theme::SecondaryDim = new Color(50, 80, 120);
Color *const ChaosMixControl::Theme::BorderOuter = new Color(5, 6, 8, 255);
Color *const ChaosMixControl::Theme::BorderInner = new Color(60, 70, 85, 200);
Color *const ChaosMixControl::Theme::BorderHighlight = new Color(100, 110, 130, 120);
Color *const ChaosMixControl::Theme::SlotBg = new Color(12, 15, 20, 240);
Color *const ChaosMixControl::Theme::SlotBorder = new Color(45, 52, 65, 180);
Color *const ChaosMixControl::Theme::SlotHover = new Color(70, 85, 110, 150);
Color *const ChaosMixControl::Theme::SlotSelected = new Color(212, 175, 85, 100);
Color *const ChaosMixControl::Theme::GlowNormal = new Color(150, 150, 150, 25);
Color *const ChaosMixControl::Theme::GlowMagic = new Color(100, 150, 255, 50);
Color *const ChaosMixControl::Theme::GlowExcellent = new Color(120, 255, 120, 60);
Color *const ChaosMixControl::Theme::GlowAncient = new Color(80, 200, 255, 70);
Color *const ChaosMixControl::Theme::GlowLegendary = new Color(255, 180, 80, 70);
Color *const ChaosMixControl::Theme::TextWhite = new Color(240, 240, 245);
Color *const ChaosMixControl::Theme::TextGold = new Color(255, 220, 130);
Color *const ChaosMixControl::Theme::TextGray = new Color(160, 165, 175);
Color *const ChaosMixControl::Theme::TextDark = new Color(100, 105, 115);
Color *const ChaosMixControl::Theme::Success = new Color(80, 200, 120);
Color *const ChaosMixControl::Theme::Warning = new Color(240, 180, 60);
Color *const ChaosMixControl::Theme::Danger = new Color(220, 80, 80);
const ItemGlowPalette ChaosMixControl::GlowPalette = ItemGlowPalette(Theme::GlowNormal, Theme::GlowMagic, Theme::GlowExcellent, Theme::GlowAncient, Theme::GlowLegendary);
ChaosMixControl *ChaosMixControl::_instance;
std::unordered_map<int, std::wstring> ChaosMixControl::s_mixTypeNames;

	ChaosMixControl::ChaosMixControl(NetworkManager *networkManager, ILoggerFactory *loggerFactory) : _networkManager((networkManager != nullptr) ? networkManager : MuGame::getNetwork()), _logger(factory == nullptr ? nullptr : factory->CreateLogger<ChaosMixControl*>())
	{
		auto factory = (loggerFactory != nullptr) ? loggerFactory : MuGame::getAppLoggerFactory();

		BuildLayoutMetrics();

		setAutoViewSize(false);
		Point tempVar(WINDOW_WIDTH, _mixButtonRect->Bottom + WINDOW_MARGIN);
		setControlSize(&tempVar);
		setViewSize(getControlSize());
		setInteractive(true);
		setVisible(false);
		setAlign(ControlAlign::VerticalCenter | ControlAlign::Left);

		EnsureCharacterState();
	}

	bool ChaosMixControl::getNonDisposable() const
	{
		return true;
	}

	ChaosMixControl *ChaosMixControl::getInstance()
	{
		return _instance = return (_instance != nullptr) ? _instance : new ChaosMixControl();
	}

	bool ChaosMixControl::getIsOpen()
	{
		return _instance == nullptr ? nullptr : _instance->getVisible() == true;
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *ChaosMixControl::Load()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await UIControl::Load();
		_font = GraphicsManager::getInstance()->getFont();
		InvalidateStaticSurface();
	}

	void ChaosMixControl::Show()
	{
		ForceAlignNow();
		setAlign(ControlAlign::None);

		setVisible(true);
		BringToFront();
		getScene()->setFocusControl(this);

		_closeRequestSent = false;
		_mixInProgress = false;
		EnsureCharacterState();
		RefreshChaosMachineContent();

		InvalidateStaticSurface();
	}

	bool ChaosMixControl::CloseWindow()
	{
		string blockReason;
		if (!CanCloseWindow(blockReason))
		{
			if (!StringHelper::isEmptyOrWhiteSpace(blockReason))
			{
				RequestDialog::ShowInfo(blockReason);
			}
			return false;
		}

		Hide();
		SendCraftingDialogCloseRequest();
		return true;
	}

	void ChaosMixControl::Hide()
	{
		if (_draggedItem != nullptr && _draggedOriginalSlot->X >= 0)
		{
			PlaceItemOnGrid(_draggedItem, _draggedOriginalSlot);
			_draggedItem = nullptr;
			_draggedOriginalSlot = new Point(-1, -1);
		}


//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
