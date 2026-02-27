#pragma once

//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "BaseScene.h"
#include "../MuGame.h"
#include <string>
#include <unordered_map>
#include <vector>
#include <stdexcept>
#include <any>
#include <typeinfo>
#include <functional>
#include <optional>
#include <type_traits>
#include "stringhelper.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Scenes { class GameSceneMapController; }
namespace Client::Main::Controls::UI { class NotificationManager; }
namespace Client::Main::Controls::UI::Game::Skills { class SkillQuickSlot; }
namespace Client::Main::Controls::UI::Game::Skills { class SkillSelectionPanel; }
namespace Client::Main::Scenes { class GameSceneSkillController; }
namespace Client::Main::Scenes { class GameSceneNotificationController; }
namespace Client::Main::Scenes { class GameScenePlayerMenuController; }
namespace Client::Main::Scenes { class GameSceneHotkeys; }
namespace Client::Main::Scenes { class GameSceneScopeImportController; }
namespace Client::Main::Scenes { class GameSceneObjectEditorController; }
namespace Client::Main::Scenes { class GameSceneDuelController; }
namespace Client::Main::Scenes { class GameSceneChatController; }
namespace Client::Main::Scenes { class GameSceneUiPreloadController; }
namespace Client::Main::Scenes { class GameSceneWindowCloseController; }

// GameScene.cs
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
using namespace Client::Main::Networking::PacketHandling::Handlers; // For CharacterClassNumber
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
	class GameScene : public BaseScene
	{
		// ──────────────────────────── Fields ────────────────────────────
	private:
		HeroObject *const _hero;
		MainControl *const _main;
		GameSceneMapController *_mapController;
		MapListControl *_mapListControl;
		ChatLogWindow *_chatLog;
		MoveCommandWindow *_moveCommandWindow;
		ChatInputBoxControl *_chatInput;
		InventoryControl *_inventoryControl;
		Controls::UI::NotificationManager *_notificationManager;
		PartyPanelControl *_partyPanel;
		readonly(std::wstring getName(), CharacterClassNumber Class, unsigned short Level, unsigned char[] Appearance) _characterInfo;
		CharacterInfoWindowControl *_characterInfoWindow;
		ILogger *_logger = MuGame::getAppLoggerFactory() == nullptr ? nullptr : ((MuGame::getAppLoggerFactory()->CreateLogger<GameScene*>()) != nullptr) ? MuGame::getAppLoggerFactory()->CreateLogger<GameScene*>() : NullLogger<GameScene*>::Instance;
		LabelControl *_pingLabel; // Displays current ping
		double _pingTimer = 0;
		std::optional<int> _lastPingValue;
		PauseMenuControl *_pauseMenu; // ESC menu
		Controls::UI::Game::Skills::SkillQuickSlot *_skillQuickSlot; // Skill quick slot
		Controls::UI::Game::Skills::SkillSelectionPanel *_skillSelectionPanel; // Skill selection panel (independent)
		ActiveBuffsPanel *_activeBuffsPanel; // Active buffs display (top-left corner)
		Texture2D *_backgroundTexture;
		ProgressBarControl *_progressBar;
		GameSceneSkillController *_skillController;
		GameSceneNotificationController *_notificationController;
		GameScenePlayerMenuController *_playerMenuController;
		GameSceneHotkeys *_hotkeys;
		GameSceneScopeImportController *_scopeImportController;
		GameSceneObjectEditorController *_objectEditorController;
		GameSceneDuelController *_duelController;
		GameSceneChatController *_chatController;
		GameSceneUiPreloadController *_uiPreloadController;
		GameSceneWindowCloseController *_windowCloseController;

		// Performance optimization fields - track object IDs for O(1) lookups
		// ───────────────────────── Properties ─────────────────────────
	public:
		HeroObject *getHero() const;
		ChatLogWindow *getChatLog() const;
		InventoryControl *getInventoryControl() const;
		TradeControl *getTradeControl() const;
		PauseMenuControl *getPauseMenu() const;

		static IReadOnlyDictionary<unsigned char, std::type_info> *const MapWorldRegistry;

	private:
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [UnconditionalSuppressMessage("Trimming", "IL2026", Justification = "World registry uses reflection; trimming is not supported for scene discovery.")] private static IReadOnlyDictionary<byte, Type> DiscoverWorlds()
		static IReadOnlyDictionary<unsigned char, std::type_info> *DiscoverWorlds();

		// ──────────────────────── Constructors ────────────────────────
	public:
//C# TO C++ CONVERTER TODO TASK: Tuple variables are not converted by C# to C++ Converter:
		GameScene(array < (std::wstring Name, CharacterClassNumber Class, unsigned short Level, unsigned char*> *characterInfo);

		GameScene();

//C# TO C++ CONVERTER TODO TASK: Tuple variables are not converted by C# to C++ Converter:
		GameScene(array < (std::wstring Name, CharacterClassNumber Class, unsigned short Level, unsigned char*> *characterInfo, NetworkManager *networkManager);

//C# TO C++ CONVERTER TODO TASK: Methods returning tuples are not converted by C# to C++ Converter:
//		private static(string Name, CharacterClassNumber Class, ushort Level, byte[] Appearance) GetCharacterInfoFromState()
//		{
//			var state = MuGame.Network == nullptr ? nullptr : MuGame.Network.GetCharacterState();
//			if (state != nullptr)
//			{
//				return (state.Name ?? "Unknown", state.Class, state.Level, Array.Empty<byte>());
//			}
//			return ("Unknown", CharacterClassNumber.DarkKnight, 1, Array.Empty<byte>());
//		}

		// ───────────────────── Content Loading (Progressive) ─────────────────────
	private:
		void UpdateLoadProgress(const std::wstring &message, float progress);

	protected:
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: protected override async Task LoadSceneContentWithProgress(System.Action<string, float> progressCallback)
		Task *LoadSceneContentWithProgress(std::function<void(const std::wstring&, float)> progressCallback) override;

	public:
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
