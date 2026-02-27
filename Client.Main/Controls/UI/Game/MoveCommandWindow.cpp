//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "MoveCommandWindow.h"
#include "../LabelControl.h"
#include "../../../MuGame.h"

using namespace Client::Main::Controls::UI::Common;
using namespace Client::Main::Data;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Input;
using namespace Microsoft::Extensions::Logging;
using namespace Client::Main::Core::Client;
using namespace Client::Main::Networking;
using namespace MUnique::OpenMU::Network::Packets;
using namespace Client::Main::Scenes;

namespace Client::Main::Controls::UI::Game
{

//C# TO C++ CONVERTER TODO TASK: Throw expressions are not converted by C# to C++ Converter:
//ORIGINAL LINE: public MoveCommandWindow(ILoggerFactory loggerFactory, NetworkManager networkManager)
	MoveCommandWindow::MoveCommandWindow(ILoggerFactory *loggerFactory, NetworkManager *networkManager) : _logger(loggerFactory->CreateLogger<MoveCommandWindow*>()), _networkManager((networkManager != nullptr) ? networkManager : throw std::invalid_argument("networkManager"))
	{

		_mapNameLabels = std::vector<LabelControl*>();
		_mapLevelLabels = std::vector<LabelControl*>();
		_mapZenLabels = std::vector<LabelControl*>();
		_mapClickAreas = std::vector<Rectangle*>();

		_availableMapsFullList = std::vector<MoveCommandInfo>();
		_currentlyDisplayableMaps = std::vector<MoveCommandInfo>();

		setVisible(false);
		setInteractive(true);
		setAutoViewSize(false);

		Point tempVar(WINDOW_TARGET_WIDTH, WINDOW_TARGET_HEIGHT);
		setControlSize(&tempVar);
		setViewSize(getControlSize());
		setX(WINDOW_X_OFFSET);
		setY(WINDOW_Y_OFFSET_FROM_TOP);
		Color tempVar2(15, 15, 25, 220);
		setBackgroundColor(&tempVar2);
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *MoveCommandWindow::Load()
	{

		_titleLabel = new LabelControl();
		_titleLabel->setText(L"Warp Command Window");
		_titleLabel->setAlign(ControlAlign::Top | ControlAlign::HorizontalCenter);
		_titleLabel->setX(0);
		_titleLabel->setY(PADDING_TITLE_TOP);
		_titleLabel->setFontSize(13.0f);
		Color tempVar(255, 230, 190);
		_titleLabel->setTextColor(&tempVar);
		Point tempVar2(getControlSize()->X - (PADDING_GENERAL * 2), TITLE_AREA_HEIGHT - PADDING_TITLE_TOP);
		_titleLabel->setControlSize(&tempVar2);
		getControls()->Add(_titleLabel);

		int listAreaY = PADDING_TITLE_TOP + (TITLE_AREA_HEIGHT - PADDING_TITLE_TOP) + PADDING_LIST_TOP_FROM_TITLE;
		int listAvailableHeight = getControlSize()->Y - listAreaY - CLOSE_BUTTON_AREA_HEIGHT - PADDING_BOTTOM;
		_maxVisibleItems = std::max(1, listAvailableHeight / ITEM_HEIGHT);

		_scrollBar = new ScrollBarControl();
		_scrollBar->setX(getControlSize()->X - SCROLLBAR_THUMB_WIDTH - PADDING_SCROLLBAR_RIGHT);
		_scrollBar->setY(listAreaY);
		_scrollBar->setHeight(listAvailableHeight);
		_scrollBar->setWidth(SCROLLBAR_THUMB_WIDTH);
		_scrollBar->setVisible(false);
		_scrollBar->setThumbHeightAdjustmentFactor(0.2f);
		_scrollBar->ValueChanged->addListener([&] (s, e)
		{
			OnScrollChanged();
		});
		getControls()->Add(_scrollBar);

		_closeButton = new ButtonControl();
		_closeButton->setText(L"Close");
		_closeButton->setX((getControlSize()->X - 60) / 2);
		_closeButton->setY(getControlSize()->Y - PADDING_BOTTOM - (ITEM_HEIGHT + 2));
		Point tempVar3(60, ITEM_HEIGHT + 2);
		_closeButton->setViewSize(&tempVar3);
		Point tempVar4(60, ITEM_HEIGHT + 2);
		_closeButton->setControlSize(&tempVar4);
		_closeButton->setFontSize(9.5f);
		_closeButton->setTextColor(Color::WhiteSmoke);
		Color tempVar5(0.1f, 0.1f, 0.2f, 0.8f);
		_closeButton->setBackgroundColor(&tempVar5);
		Color tempVar6(0.2f, 0.2f, 0.35f, 0.9f);
		_closeButton->setHoverBackgroundColor(&tempVar6);
		Color tempVar7(0.05f, 0.05f, 0.15f, 0.9f);
		_closeButton->setPressedBackgroundColor(&tempVar7);
		Color tempVar8(100, 100, 120);
		_closeButton->setBorderColor(&tempVar8);
		_closeButton->setBorderThickness(1);
		_closeButton->Click->addListener([&] (s, e)
		{
			ToggleVisibility();
		});
		getControls()->Add(_closeButton);

//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await UIControl::Load();
		LoadMapData();
	}

	void MoveCommandWindow::LoadMapData()
	{
		_logger->LogDebug(L"Loading map data...");
		_availableMapsFullList = MoveCommandDataManager::getInstance()->GetMoveCommandDataList();
		_logger->LogDebug(StringHelper::formatSimple(L"Loaded {0} maps from data manager.", _availableMapsFullList.size()));
		FilterAndSortMaps();
		RefreshMapListUI();
		UpdateScrollbarState();
	}

	void MoveCommandWindow::FilterAndSortMaps()
	{
		auto playerState = _networkManager->GetCharacterState();
		_currentlyDisplayableMaps = _availableMapsFullList.Select([&] (std::any map)
		{
			map->CanMove = CanPlayerMoveTo(map, playerState);
			return map;
		})->ToList();
		_currentlyDisplayableMaps = _currentlyDisplayableMaps.OrderBy([&] (std::any m)
		{
			m::Index;
		})->ToList();
	}

	bool MoveCommandWindow::CanPlayerMoveTo(MoveCommandInfo mapInfo, CharacterState *playerState)
	{
		if (playerState == nullptr)
		{
			return false;
		}
		int playerLevel = playerState->getLevel();
		unsigned int playerZen = playerState->getInventoryZen();

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
