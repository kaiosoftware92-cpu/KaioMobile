//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "GameScene.h"
#include "GameScene/GameSceneMapController.h"
#include "../Controls/UI/NotificationManager.h"
#include "../Controls/UI/Game/Skills/SkillQuickSlot.h"
#include "../Controls/UI/Game/Skills/SkillSelectionPanel.h"
#include "GameScene/GameSceneSkillController.h"
#include "GameScene/GameSceneNotificationController.h"
#include "GameScene/GameScenePlayerMenuController.h"
#include "GameScene/GameSceneHotkeys.h"
#include "GameScene/GameSceneScopeImportController.h"
#include "GameScene/GameSceneObjectEditorController.h"
#include "GameScene/GameSceneDuelController.h"
#include "GameScene/GameSceneChatController.h"
#include "GameScene/GameSceneUiPreloadController.h"
#include "GameScene/GameSceneWindowCloseController.h"

using namespace Client::Main::Controls;
using namespace Client::Main::Controls::UI;
using namespace Client::Main::Controls::UI::Game;
using namespace Client::Main::Models;
using namespace Client::Main::Objects::Player;
using namespace Client::Main::Worlds;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Input;
using namespace MUnique::OpenMU::Network::Packets::ServerToClient;
using namespace Client::Main::Objects;
using namespace Client::Main::Core::Utilities;
using namespace Client::Main::Networking::PacketHandling::Handlers;
using namespace Microsoft::Extensions::Logging;
using namespace Microsoft::Extensions::Logging::Abstractions;
using namespace Client::Main::Controls::UI::Game::Inventory;
using namespace Client::Main::Controls::UI::Game::Map;
using namespace Client::Main::Controls::UI::Game::Party;
using namespace Client::Main::Controls::UI::Game::PauseMenu;
using namespace Client::Main::Controls::UI::Game::Character;
using namespace Client::Main::Controls::UI::Game::Trade;
using namespace Client::Main::Controls::UI::Game::Quest;
using namespace Microsoft::Xna::Framework::Graphics;
using namespace Client::Main::Networking;
using namespace Client::Main::Controls::UI::Game::Buffs;
using namespace Client::Main::Controls::UI::Game::Hud;
using namespace MUnique::OpenMU::Network::Packets;
using namespace Client::Main::Controllers;
using namespace Client::Main::Helpers;

namespace Client::Main::Scenes
{

	HeroObject *GameScene::getHero() const
	{
		return _hero;
	}

	ChatLogWindow *GameScene::getChatLog() const
	{
		return _chatLog;
	}

	InventoryControl *GameScene::getInventoryControl() const
	{
		return _inventoryControl;
	}

	TradeControl *GameScene::getTradeControl() const
	{
		return TradeControl::getInstance();
	}

	PauseMenuControl *GameScene::getPauseMenu() const
	{
		return _pauseMenu;
	}

IReadOnlyDictionary<unsigned char, std::type_info> *const GameScene::MapWorldRegistry = DiscoverWorlds();

	IReadOnlyDictionary<unsigned char, std::type_info> *GameScene::DiscoverWorlds()
	{
		auto registry = std::unordered_map<unsigned char, std::type_info>();
		auto worldTypes = Assembly::GetExecutingAssembly()->GetTypes().Where([&] (std::any t)
		{
			return t::IsClass && !t::IsAbstract && typeof(WalkableWorldControl)->IsAssignableFrom(t);
		});

		for (auto type : *worldTypes)
		{
			auto attr = type->GetCustomAttribute<WorldInfoAttribute*>();
			if (attr != nullptr)
			{
				if (!registry.TryAdd(static_cast<unsigned char>(attr->MapId), type))
				{
					// Optionally log a warning about duplicate MapId
				}
			}
		}
		return registry;
	}

//C# TO C++ CONVERTER TODO TASK: Tuple variables are not converted by C# to C++ Converter:
	GameScene::GameScene(array < (std::wstring Name, CharacterClassNumber Class, unsigned short Level, unsigned char*> *characterInfo) : _hero(new HeroObject(AppearanceData(characterInfo.Appearance))), _main(new MainControl(MuGame::getNetwork()->GetCharacterState()))
	{
		_characterInfo = characterInfo;
		_logger == nullptr ? nullptr : _logger->LogDebug(StringHelper::formatSimple(L"GameScene constructor called for Character: {0} ({1})", _characterInfo->Name, _characterInfo::Class));

		// Create the hero with the appearance data from the character list

		getControls()->Add(_main);
		getControls()->Add(NpcShopControl::getInstance());
		getControls()->Add(VaultControl::getInstance());
		getControls()->Add(ChaosMixControl::getInstance());
		getControls()->Add(getTradeControl()->Instance);
		getControls()->Add(QuestDialogControl::getInstance());
		getControls()->Add(DevilSquareEnterControl::getInstance());
		getControls()->Add(BloodCastleEnterControl::getInstance());
		getControls()->Add(BloodCastleTimeControl::getInstance());
		getControls()->Add(BloodCastleResultControl::getInstance());

		_mapListControl = new MapListControl();
		_mapListControl->setVisible(false);

		_chatLog = new ChatLogWindow();
		_chatLog->setX(5);
		_chatLog->setY(UiScaler::getVirtualSize()->Y - 160 - ChatInputBoxControl::CHATBOX_HEIGHT);
		getControls()->Add(_chatLog);

		_chatInput = new ChatInputBoxControl(_chatLog, MuGame::getAppLoggerFactory());
		_chatInput->setX(5);
		_chatInput->setY(UiScaler::getVirtualSize()->Y - 65 - ChatInputBoxControl::CHATBOX_HEIGHT);
		getControls()->Add(_chatInput);
		_duelController = new GameSceneDuelController(this, _chatLog, _logger);

		_notificationManager = new Controls->UI.NotificationManager();
		getControls()->Add(_notificationManager);
		_notificationManager->BringToFront();
		_notificationController = new GameSceneNotificationController(_notificationManager, _chatLog);
		_notificationController->AddPending(ChatMessageHandler::TakePendingServerMessages());
		_scopeImportController = new GameSceneScopeImportController(this, _logger);

		_inventoryControl = new InventoryControl(MuGame::getNetwork(), MuGame::getAppLoggerFactory());
		getControls()->Add(_inventoryControl);
		_inventoryControl->HookEvents();
		_windowCloseController = new GameSceneWindowCloseController(_inventoryControl, _logger);

		_moveCommandWindow = new MoveCommandWindow(MuGame::getAppLoggerFactory(), MuGame::getNetwork());
		getControls()->Add(_moveCommandWindow);
		_moveCommandWindow->MapWarpRequested->addListener(L"OnMapWarpRequested", [&] (int arg1, std::wstring arg2) {OnMapWarpRequested(arg1, arg2);});

		_characterInfoWindow = new CharacterInfoWindowControl();
		_characterInfoWindow->setX(20);
		_characterInfoWindow->setY(50);
		_characterInfoWindow->setVisible(false);
		getControls()->Add(_characterInfoWindow);

		_partyPanel = new PartyPanelControl();
		getControls()->Add(_partyPanel);

		_pingLabel = new LabelControl();
		_pingLabel->setText(L"Ping: --");
		_pingLabel->setAlign(ControlAlign::Bottom | ControlAlign::Right);
		_pingLabel->setMargin(Margin());
		_pingLabel->getMargin().Bottom = 5;
		_pingLabel->getMargin().Right = 5;

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
