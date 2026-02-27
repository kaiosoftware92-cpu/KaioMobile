//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "TradeControl.h"
#include "../Inventory/InventoryItem.h"
#include "../../../../MuGame.h"
#include "../../../../Constants.h"

using namespace Client::Main;
using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Core::Client;
using namespace Client::Main::Core::Utilities;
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
using namespace MUnique::OpenMU::Network::Packets::ServerToClient;

namespace Client::Main::Controls::UI::Game::Trade
{

Color *const TradeControl::Theme::BgDarkest = new Color(8, 10, 14, 252);
Color *const TradeControl::Theme::BgDark = new Color(16, 20, 26, 250);
Color *const TradeControl::Theme::BgMid = new Color(24, 30, 38, 248);
Color *const TradeControl::Theme::BgLight = new Color(35, 42, 52, 245);
Color *const TradeControl::Theme::Accent = new Color(212, 175, 85);
Color *const TradeControl::Theme::AccentBright = new Color(255, 215, 120);
Color *const TradeControl::Theme::AccentDim = new Color(140, 115, 55);
Color *const TradeControl::Theme::AccentGlow = new Color(255, 200, 80, 40);
Color *const TradeControl::Theme::Secondary = new Color(90, 140, 200);
Color *const TradeControl::Theme::BorderOuter = new Color(5, 6, 8, 255);
Color *const TradeControl::Theme::BorderInner = new Color(60, 70, 85, 200);
Color *const TradeControl::Theme::BorderHighlight = new Color(100, 110, 130, 120);
Color *const TradeControl::Theme::SlotBg = new Color(12, 15, 20, 240);
Color *const TradeControl::Theme::SlotBorder = new Color(45, 52, 65, 180);
Color *const TradeControl::Theme::SlotHover = new Color(70, 85, 110, 150);
Color *const TradeControl::Theme::SlotSelected = new Color(212, 175, 85, 100);
Color *const TradeControl::Theme::GlowNormal = new Color(150, 150, 150, 25);
Color *const TradeControl::Theme::GlowMagic = new Color(100, 150, 255, 50);
Color *const TradeControl::Theme::GlowExcellent = new Color(120, 255, 120, 60);
Color *const TradeControl::Theme::GlowAncient = new Color(80, 200, 255, 70);
Color *const TradeControl::Theme::GlowLegendary = new Color(255, 180, 80, 70);
Color *const TradeControl::Theme::TextWhite = new Color(240, 240, 245);
Color *const TradeControl::Theme::TextGold = new Color(255, 220, 130);
Color *const TradeControl::Theme::TextGray = new Color(160, 165, 175);
Color *const TradeControl::Theme::Success = new Color(80, 200, 120);
Color *const TradeControl::Theme::Warning = new Color(240, 180, 60);
Color *const TradeControl::Theme::Danger = new Color(220, 80, 80);
Color *const TradeControl::Theme::LevelRed = new Color(220, 80, 80);
Color *const TradeControl::Theme::LevelOrange = new Color(240, 160, 60);
Color *const TradeControl::Theme::LevelGreen = new Color(80, 200, 120);
Color *const TradeControl::Theme::LevelWhite = new Color(240, 240, 245);
const ItemGlowPalette TradeControl::GlowPalette = ItemGlowPalette(Theme::GlowNormal, Theme::GlowMagic, Theme::GlowExcellent, Theme::GlowAncient, Theme::GlowLegendary);
TradeControl *TradeControl::_instance;

	bool TradeControl::getIsMyTradeLocked() const
	{
		return _myButtonState == TradeButtonStateChanged::TradeButtonState->Checked;
	}

	bool TradeControl::getIsPartnerTradeLocked() const
	{
		return _partnerButtonState == TradeButtonStateChanged::TradeButtonState->Checked;
	}

	bool TradeControl::getIsMyButtonCoolingDown() const
	{
		return _myButtonState == TradeButtonStateChanged::TradeButtonState::Red && _myLockEndTime > DateTime::UtcNow;
	}

	TradeControl::TradeControl(NetworkManager *networkManager, ILoggerFactory *loggerFactory) : _networkManager((networkManager != nullptr) ? networkManager : MuGame::getNetwork()), _logger(factory == nullptr ? nullptr : factory->CreateLogger<TradeControl*>())
	{
		auto factory = (loggerFactory != nullptr) ? loggerFactory : MuGame::getAppLoggerFactory();

		BuildLayoutMetrics();

		Point tempVar(WINDOW_WIDTH, WINDOW_HEIGHT);
		setControlSize(&tempVar);
		setViewSize(getControlSize());
		setAutoViewSize(false);
		setInteractive(true);
		setVisible(false);
		setAlign(ControlAlign::VerticalCenter | ControlAlign::HorizontalCenter);

		EnsureCharacterState();
	}

	TradeControl *TradeControl::getInstance()
	{
		return _instance = return (_instance != nullptr) ? _instance : new TradeControl();
	}

	InventoryItem *TradeControl::GetDraggedItem()
	{
		return _draggedItem;
	}

	Point *TradeControl::GetSlotAtScreenPosition(Point *screenPos)
	{
		return ItemGridRenderHelper::GetSlotAtScreenPosition(getDisplayRectangle(), _myGridRect, TRADE_COLUMNS, TRADE_ROWS, TRADE_SQUARE_WIDTH, TRADE_SQUARE_HEIGHT, screenPos);
	}

	bool TradeControl::CanPlaceAt(Point *gridSlot, InventoryItem *item)
	{
		return CanPlaceAt(_myGrid, gridSlot, item);
	}

	void TradeControl::AcceptItemFromInventory(InventoryItem *item, Point *dropSlot, unsigned char inventorySlot)
	{
		if (item == nullptr || !CanPlaceAt(dropSlot, item))
		{
			return;
		}

		UnacceptTradeIfNeeded();

		// Calculate trade slot (0-31 for 8x4 grid)
		unsigned char tradeSlot = static_cast<unsigned char>(dropSlot->Y * TRADE_COLUMNS + dropSlot->X);

		// Add to my grid (visual feedback)
		PlaceItemOnGrid(_myGrid, item, dropSlot);
		_myItems.push_back(item);

		// Send to server using ItemMoveRequest (0x24) with ItemStorageKind.Trade
		auto svc = _networkManager == nullptr ? nullptr : _networkManager->GetCharacterService();
		auto state = _networkManager == nullptr ? nullptr : _networkManager->GetCharacterState();
		if (svc != nullptr && state != nullptr)
		{
			std::vector<unsigned char> tempVar = item.getRawData();
			auto raw = tempVar ? tempVar : Array::Empty<unsigned char>();
			state->AddOrUpdateMyTradeItem(tradeSlot, raw);

			// Mark inventory item as pending to prevent visual duplication
			state->StashPendingInventoryMove(inventorySlot, inventorySlot);

			EnqueueTradeSend(async[&] ()
			{
				await svc->SendStorageItemMoveAsync(ItemStorageKind::Inventory, inventorySlot, ItemStorageKind::Trade, tradeSlot, _networkManager->getTargetVersion(), raw);
			});

			MuGame::ScheduleOnMainThread([&] ()
			{
				state->RaiseInventoryChanged();
			});
		}
	}

	void TradeControl::DrawPickedPreview(SpriteBatch *spriteBatch, GameTime *gameTime)
	{
		if (_draggedItem == nullptr || spriteBatch == nullptr)
		{
			return;
		}

		int w = _draggedItem->getDefinition()->getWidth() * TRADE_SQUARE_WIDTH;

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
