#include "GameSceneMapController.h"
#include "../GameScene.h"
#include "../../Controls/UI/CursorControl.h"
#include "GameSceneScopeImportController.h"
#include "../../MuGame.h"

using namespace Client::Main::Controls;
using namespace Client::Main::Controls::UI;
using namespace Client::Main::Controls::UI::Game;
using namespace Client::Main::Controls::UI::Game::Map;
using namespace Client::Main::Models;
using namespace Client::Main::Objects;
using namespace Client::Main::Objects::Player;
using namespace Client::Main::Worlds;
using namespace Microsoft::Extensions::Logging;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Scenes
{

	GameSceneMapController::GameSceneMapController(GameScene *scene, MainControl *main, ProgressBarControl *progressBar, ChatLogWindow *chatLog, ChatInputBoxControl *chatInput, MapListControl *mapListControl, DebugPanel *debugPanel, CursorControl *cursor, GameSceneScopeImportController *scopeImportController, ILogger *logger) : _scene(scene), _main(main), _progressBar(progressBar), _chatLog(chatLog), _chatInput(chatInput), _mapListControl(mapListControl), _debugPanel(debugPanel), _cursor(cursor), _scopeImportController(scopeImportController), _logger(logger)
	{
	}

	bool GameSceneMapController::getIsChangingWorld() const
	{
		return _isChangingWorld;
	}

	LoadingScreenControl *GameSceneMapController::getLoadingScreen() const
	{
		return _loadingScreen;
	}

	void GameSceneMapController::EnsureLoadingScreen(const std::wstring &message)
	{
		if (_loadingScreen == nullptr)
		{
			_loadingScreen = new LoadingScreenControl();
			_loadingScreen->setVisible(true);
			_loadingScreen->setMessage(message);
			_scene->getControls()->Add(_loadingScreen);
			_loadingScreen->BringToFront();
		}
		else
		{
			_loadingScreen->setVisible(true);
			_loadingScreen->setMessage(message);
		}
	}

	void GameSceneMapController::DisposeLoadingScreen()
	{
		if (_loadingScreen != nullptr)
		{
			_scene->getControls()->Remove(_loadingScreen);
			delete _loadingScreen;
			_loadingScreen = nullptr;
		}
	}

	void GameSceneMapController::UpdateLoadProgress(const std::wstring &message, float progress)
	{
		MuGame::ScheduleOnMainThread([&] ()
		{
			if (_loadingScreen == nullptr)
			{
				return;
			}
    
			_loadingScreen->setMessage(message);
			_loadingScreen->setProgress(progress);
		});
	}

	void GameSceneMapController::UpdateLoading(GameTime *gameTime)
	{
		_loadingScreen == nullptr ? nullptr : _loadingScreen->Update(gameTime);
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task ChangeMap([DynamicallyAccessedMembers(DynamicallyAccessedMemberTypes.PublicParameterlessConstructor)] Type worldType)
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
	Task *GameSceneMapController::ChangeMap(std::type_info worldType)
	{
		_isChangingWorld = true;

		_scopeImportController == nullptr ? nullptr : _scopeImportController->ClearObjectTracking();

		EnsureLoadingScreen(StringHelper::formatSimple(L"Loading {0}...", worldType.name()));
		_loadingScreen->setProgress(0.0f);
		_main->setVisible(false);

		auto previousWorld = _scene->World;
		previousWorld == nullptr ? nullptr : previousWorld->Objects->Remove(_scene->getHero());
		_scene->getHero()->Reset();

		auto nextWorld = std::any_cast<WorldControl*>(Activator::CreateInstance(worldType));

		WalkableWorldControl *walkable = dynamic_cast<WalkableWorldControl*>(nextWorld);
		if (walkable != nullptr)
		{
			walkable->setWalker(_scene->getHero());
		}

		_scene->getControls()->Add(nextWorld);
		_scene->SetWorldInternal(nextWorld);
		_scene->World.Objects->Add(_scene->getHero());

		_loadingScreen->setProgress(0.1f);
		_logger == nullptr ? nullptr : _logger->LogDebug(StringHelper::formatSimple(L"GameScene.ChangeMap<{0}>: Initializing new world...", worldType.name()));
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await nextWorld->Initialize();
		_logger == nullptr ? nullptr : _logger->LogDebug(StringHelper::formatSimple(L"GameScene.ChangeMap<{0}>: New world initialized. Status: {1}", worldType.name(), nextWorld->Status));
		_loadingScreen->setProgress(0.7f);

		if (previousWorld != nullptr)
		{
			_scene->getControls()->Remove(previousWorld);
			delete previousWorld;
			_logger == nullptr ? nullptr : _logger->LogDebug(L"GameScene.ChangeMap: Disposed previous world.");
		}

		if (_scene->World->Status == GameControlStatus::Ready)
		{
			_loadingScreen->setProgress(0.8f);
			_logger == nullptr ? nullptr : _logger->LogDebug(L"GameScene.ChangeMap: World is Ready. Importing pending objects...");
			Task tempVar = _scopeImportController.ImportPendingRemotePlayersAsync();
			await(_scopeImportController == nullptr ? nullptr : (tempVar != nullptr) ? tempVar : Task::CompletedTask);
			Task tempVar2 = _scopeImportController.ImportPendingNpcsMonstersAsync();
			await(_scopeImportController == nullptr ? nullptr : (tempVar2 != nullptr) ? tempVar2 : Task::CompletedTask);
			Task tempVar3 = _scopeImportController.ImportPendingDroppedItemsAsync();
			await(_scopeImportController == nullptr ? nullptr : (tempVar3 != nullptr) ? tempVar3 : Task::CompletedTask);
		}
		else
		{
			_logger == nullptr ? nullptr : _logger->LogDebug(StringHelper::formatSimple(L"GameScene.ChangeMap: World not ready after Initialize (Status: {0}). Pending objects may not import correctly.", _scene->World.Status));
		}
		_loadingScreen->setProgress(0.95f);

//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await MuGame::getNetwork()->SendClientReadyAfterMapChangeAsync();

		DisposeLoadingScreen();
		if (_progressBar != nullptr)
		{
			_progressBar->setVisible(false);
		}
		_main->setVisible(true);
		_isChangingWorld = false;

		UpdateMapName();
		_logger == nullptr ? nullptr : _logger->LogDebug(StringHelper::formatSimple(L"GameScene.ChangeMap<{0}>: ChangeMap completed.", worldType.name()));
	}

	void GameSceneMapController::UpdateMapName()
	{
		if ((_scene->World == nullptr ? nullptr : _scene->World->Name)->empty())
		{
			return;
		}

		if (_currentMapNameControl != nullptr)
		{
			_scene->getControls()->Remove(_currentMapNameControl);
			_currentMapNameControl = nullptr;
		}

		_currentMapNameControl = new MapNameControl();
		_currentMapNameControl->setLabelText(_scene->World->Name);
		_scene->getControls()->Add(_currentMapNameControl);
		_currentMapNameControl->BringToFront();
		_chatLog == nullptr ? nullptr : _chatLog->BringToFront();
		_chatInput == nullptr ? nullptr : _chatInput->BringToFront();
		_mapListControl == nullptr ? nullptr : _mapListControl->BringToFront();
		_debugPanel == nullptr ? nullptr : _debugPanel->BringToFront();
		_cursor == nullptr ? nullptr : _cursor->BringToFront();
	}
}
