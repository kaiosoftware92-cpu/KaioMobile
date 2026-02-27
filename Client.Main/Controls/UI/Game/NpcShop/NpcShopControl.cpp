//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "NpcShopControl.h"
#include "../Inventory/InventoryItem.h"
#include "../../../../MuGame.h"
#include "../Vault/VaultControl.h"
#include "../../DialogControl.h"
#include "../../../../Constants.h"

using namespace Client::Main;
using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Core::Client;
using namespace Client::Main::Core::Utilities;
using namespace Client::Main::Controls::UI::Common;
using namespace Client::Main::Controls::UI::Game::Common;
using namespace Client::Main::Controls::UI::Game::Inventory;
using namespace Client::Main::Controls::UI;
using namespace Client::Main::Models;
using namespace Client::Main::Helpers;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;
using namespace Microsoft::Xna::Framework::Input;

namespace Client::Main::Controls::UI::Game
{

	int NpcShopControl::getWindowHeight() const
	{
		return HEADER_HEIGHT + SECTION_HEADER_HEIGHT + GRID_PADDING * 2 + GRID_HEIGHT + (_isRepairShop ? BUTTON_AREA_HEIGHT : 0) + FOOTER_HEIGHT + WINDOW_MARGIN;
	}

Color *const NpcShopControl::Theme::BgDarkest = new Color(8, 10, 14, 252);
Color *const NpcShopControl::Theme::BgDark = new Color(16, 20, 26, 250);
Color *const NpcShopControl::Theme::BgMid = new Color(24, 30, 38, 248);
Color *const NpcShopControl::Theme::BgLight = new Color(35, 42, 52, 245);
Color *const NpcShopControl::Theme::Accent = new Color(212, 175, 85);
Color *const NpcShopControl::Theme::AccentBright = new Color(255, 215, 120);
Color *const NpcShopControl::Theme::AccentDim = new Color(140, 115, 55);
Color *const NpcShopControl::Theme::AccentGlow = new Color(255, 200, 80, 40);
Color *const NpcShopControl::Theme::BorderOuter = new Color(5, 6, 8, 255);
Color *const NpcShopControl::Theme::BorderInner = new Color(60, 70, 85, 200);
Color *const NpcShopControl::Theme::BorderHighlight = new Color(100, 110, 130, 120);
Color *const NpcShopControl::Theme::SlotBg = new Color(12, 15, 20, 240);
Color *const NpcShopControl::Theme::SlotBorder = new Color(45, 52, 65, 180);
Color *const NpcShopControl::Theme::SlotHover = new Color(70, 85, 110, 150);
Color *const NpcShopControl::Theme::SlotSelected = new Color(212, 175, 85, 100);
Color *const NpcShopControl::Theme::GlowNormal = new Color(150, 150, 150, 25);
Color *const NpcShopControl::Theme::GlowMagic = new Color(100, 150, 255, 50);
Color *const NpcShopControl::Theme::GlowExcellent = new Color(120, 255, 120, 60);
Color *const NpcShopControl::Theme::GlowAncient = new Color(80, 200, 255, 70);
Color *const NpcShopControl::Theme::GlowLegendary = new Color(255, 180, 80, 70);
Color *const NpcShopControl::Theme::TextWhite = new Color(240, 240, 245);
Color *const NpcShopControl::Theme::TextGold = new Color(255, 220, 130);
Color *const NpcShopControl::Theme::TextGray = new Color(160, 165, 175);
const ItemGlowPalette NpcShopControl::GlowPalette = ItemGlowPalette(Theme::GlowNormal, Theme::GlowMagic, Theme::GlowExcellent, Theme::GlowAncient, Theme::GlowLegendary);
NpcShopControl *NpcShopControl::_instance;

	NpcShopControl::NpcShopControl()
	{
		BuildLayoutMetrics();

		Point tempVar(WINDOW_WIDTH, getWindowHeight());
		setControlSize(&tempVar);
		setViewSize(getControlSize());
		setAutoViewSize(false);
		setInteractive(true);
		setVisible(false);
		setAlign(ControlAlign::VerticalCenter | ControlAlign::Left);

		EnsureCharacterState();
	}

	bool NpcShopControl::getNonDisposable() const
	{
		return true;
	}

	NpcShopControl *NpcShopControl::getInstance()
	{
		return _instance = return (_instance != nullptr) ? _instance : new NpcShopControl();
	}

	bool NpcShopControl::getIsOpen()
	{
		return _instance == nullptr ? nullptr : _instance->getVisible() == true;
	}

	void NpcShopControl::ForceAlignNow()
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

	void NpcShopControl::BuildLayoutMetrics()
	{
		int buttonAreaHeight = _isRepairShop ? BUTTON_AREA_HEIGHT : 0;

		_headerRect = new Rectangle(0, 0, WINDOW_WIDTH, HEADER_HEIGHT);

		int gridFrameX = WINDOW_MARGIN;
		int gridFrameY = HEADER_HEIGHT;
		int gridFrameWidth = GRID_WIDTH + GRID_PADDING * 2;
		int gridFrameHeight = SECTION_HEADER_HEIGHT + GRID_PADDING * 2 + GRID_HEIGHT;
		_gridFrameRect = new Rectangle(gridFrameX, gridFrameY, gridFrameWidth, gridFrameHeight);

		_gridRect = new Rectangle(gridFrameX + GRID_PADDING, gridFrameY + SECTION_HEADER_HEIGHT + GRID_PADDING, GRID_WIDTH, GRID_HEIGHT);

		_buttonAreaRect = new Rectangle(WINDOW_MARGIN, _gridFrameRect->Bottom + 2, _gridFrameRect->Width, buttonAreaHeight);
		_footerRect = new Rectangle(WINDOW_MARGIN, _buttonAreaRect->Bottom + 4, _gridFrameRect->Width, FOOTER_HEIGHT - 8);
		_closeButtonRect = new Rectangle(WINDOW_WIDTH - 30, 10, 20, 20);

		// Repair buttons in button area
		int buttonWidth = 100;
		int buttonHeight = 29;
		int buttonSpacing = 10;
		int buttonY = _buttonAreaRect->Y + (_buttonAreaRect->Height - buttonHeight) / 2;
		int startX = _buttonAreaRect->X + 10;

		_repairButtonRect = new Rectangle(startX, buttonY, buttonWidth, buttonHeight);
		_repairAllButtonRect = new Rectangle(startX + buttonWidth + buttonSpacing, buttonY, buttonWidth, buttonHeight);
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async System.Threading.Tasks.Task Load()
	System::Threading::Tasks::Task *NpcShopControl::Load()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await UIControl::Load();
		_font = GraphicsManager::getInstance()->getFont();
		InvalidateStaticSurface();
	}

	void NpcShopControl::Update(GameTime *gameTime)
	{
		UIControl::Update(gameTime);
		EnsureCharacterState();

		// Handle deferred show - wait one frame after warmup to avoid black screen

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
