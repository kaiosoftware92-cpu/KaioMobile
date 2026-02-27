//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "VaultControl.h"
#include "../Inventory/InventoryItem.h"
#include "../../../../MuGame.h"
#include "../../../../Constants.h"
#include "../../RequestDialog.h"

using namespace Client::Main;
using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Core::Client;
using namespace Client::Main::Core::Utilities;
using namespace Client::Main::Controls::UI;
using namespace Client::Main::Controls::UI::Common;
using namespace Client::Main::Controls::UI::Game::Common;
using namespace Client::Main::Controls::UI::Game::Inventory;
using namespace Client::Main::Networking;
using namespace Client::Main::Models;
using namespace Client::Main::Helpers;
using namespace Microsoft::Extensions::Logging;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;
using namespace Microsoft::Xna::Framework::Input;
using namespace MUnique::OpenMU::Network::Packets;
using namespace MUnique::OpenMU::Network::Packets::ClientToServer;

namespace Client::Main::Controls::UI::Game
{

Color *const VaultControl::Theme::BgDarkest = new Color(8, 10, 14, 252);
Color *const VaultControl::Theme::BgDark = new Color(16, 20, 26, 250);
Color *const VaultControl::Theme::BgMid = new Color(24, 30, 38, 248);
Color *const VaultControl::Theme::BgLight = new Color(35, 42, 52, 245);
Color *const VaultControl::Theme::Accent = new Color(212, 175, 85);
Color *const VaultControl::Theme::AccentBright = new Color(255, 215, 120);
Color *const VaultControl::Theme::AccentDim = new Color(140, 115, 55);
Color *const VaultControl::Theme::AccentGlow = new Color(255, 200, 80, 40);
Color *const VaultControl::Theme::Secondary = new Color(90, 140, 200);
Color *const VaultControl::Theme::BorderOuter = new Color(5, 6, 8, 255);
Color *const VaultControl::Theme::BorderInner = new Color(60, 70, 85, 200);
Color *const VaultControl::Theme::BorderHighlight = new Color(100, 110, 130, 120);
Color *const VaultControl::Theme::SlotBg = new Color(12, 15, 20, 240);
Color *const VaultControl::Theme::SlotBorder = new Color(45, 52, 65, 180);
Color *const VaultControl::Theme::SlotHover = new Color(70, 85, 110, 150);
Color *const VaultControl::Theme::SlotSelected = new Color(212, 175, 85, 100);
Color *const VaultControl::Theme::GlowNormal = new Color(150, 150, 150, 25);
Color *const VaultControl::Theme::GlowMagic = new Color(100, 150, 255, 50);
Color *const VaultControl::Theme::GlowExcellent = new Color(120, 255, 120, 60);
Color *const VaultControl::Theme::GlowAncient = new Color(80, 200, 255, 70);
Color *const VaultControl::Theme::GlowLegendary = new Color(255, 180, 80, 70);
Color *const VaultControl::Theme::TextWhite = new Color(240, 240, 245);
Color *const VaultControl::Theme::TextGold = new Color(255, 220, 130);
Color *const VaultControl::Theme::TextGray = new Color(160, 165, 175);
Color *const VaultControl::Theme::Success = new Color(80, 200, 120);
Color *const VaultControl::Theme::Danger = new Color(220, 80, 80);
const ItemGlowPalette VaultControl::GlowPalette = ItemGlowPalette(Theme::GlowNormal, Theme::GlowMagic, Theme::GlowExcellent, Theme::GlowAncient, Theme::GlowLegendary);
VaultControl *VaultControl::_instance;

	VaultControl::VaultControl(NetworkManager *networkManager, ILoggerFactory *loggerFactory) : _networkManager((networkManager != nullptr) ? networkManager : MuGame::getNetwork()), _logger(factory == nullptr ? nullptr : factory->CreateLogger<VaultControl*>())
	{
		auto factory = (loggerFactory != nullptr) ? loggerFactory : MuGame::getAppLoggerFactory();

		BuildLayoutMetrics();

		Point tempVar(WINDOW_WIDTH, WINDOW_HEIGHT);
		setControlSize(&tempVar);
		setViewSize(getControlSize());
		setAutoViewSize(false);
		setInteractive(true);
		setVisible(false);
		setAlign(ControlAlign::VerticalCenter | ControlAlign::Left);

		EnsureCharacterState();
	}

	bool VaultControl::getNonDisposable() const
	{
		return true;
	}

	VaultControl *VaultControl::getInstance()
	{
		return _instance = return (_instance != nullptr) ? _instance : new VaultControl();
	}

	void VaultControl::ForceAlignNow()
	{
		if (getParent() == nullptr || getAlign() == ControlAlign::None)
		{
			return;
		}

		constexpr int padding = 20;

		if (getAlign()::HasFlag(ControlAlign::Top))
		{
			setY(padding);
		}
		else if (getAlign()::HasFlag(ControlAlign::Bottom))
		{
			setY(getParent()->getDisplaySize()->Y - getDisplaySize()->Y - padding);
		}
		else if (getAlign()::HasFlag(ControlAlign::VerticalCenter))
		{
			setY((getParent()->getDisplaySize()->Y / 2) - (getDisplaySize()->Y / 2));
		}

		if (getAlign()::HasFlag(ControlAlign::Left))
		{
			setX(padding);
		}
		else if (getAlign()::HasFlag(ControlAlign::Right))
		{
			setX(getParent()->getDisplaySize()->X - getDisplaySize()->X - padding);
		}
		else if (getAlign()::HasFlag(ControlAlign::HorizontalCenter))
		{
			setX((getParent()->getDisplaySize()->X / 2) - (getDisplaySize()->X / 2));
		}
	}

	void VaultControl::BuildLayoutMetrics()
	{
		_headerRect = new Rectangle(0, 0, WINDOW_WIDTH, HEADER_HEIGHT);

		int gridFrameX = WINDOW_MARGIN;
		int gridFrameY = HEADER_HEIGHT;
		int gridFrameWidth = GRID_WIDTH + GRID_PADDING * 2;
		int gridFrameHeight = SECTION_HEADER_HEIGHT + GRID_PADDING * 2 + GRID_HEIGHT;
		_gridFrameRect = new Rectangle(gridFrameX, gridFrameY, gridFrameWidth, gridFrameHeight);

		_gridRect = new Rectangle(gridFrameX + GRID_PADDING, gridFrameY + SECTION_HEADER_HEIGHT + GRID_PADDING, GRID_WIDTH, GRID_HEIGHT);

		_footerRect = new Rectangle(WINDOW_MARGIN, _gridFrameRect->Bottom + 4, _gridFrameRect->Width, FOOTER_HEIGHT - 8);

		constexpr int buttonWidth = 44;
		constexpr int buttonGap = 6;
		constexpr int fieldHeight = 28;
		int fieldX = _footerRect->X + 36;
		int fieldWidth = _footerRect->Width - (fieldX - _footerRect->X) - (buttonWidth * 2 + buttonGap * 2);
		_zenFieldRect = new Rectangle(fieldX, _footerRect->Y + 8, fieldWidth, fieldHeight);
		_depositButtonRect = new Rectangle(_zenFieldRect->Right + buttonGap, _zenFieldRect->Y, buttonWidth, fieldHeight);
		_withdrawButtonRect = new Rectangle(_depositButtonRect->Right + buttonGap, _zenFieldRect->Y, buttonWidth, fieldHeight);
		_closeButtonRect = new Rectangle(WINDOW_WIDTH - 30, 10, 20, 20);
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *VaultControl::Load()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await UIControl::Load();
		_font = GraphicsManager::getInstance()->getFont();
		InvalidateStaticSurface();
	}


//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
