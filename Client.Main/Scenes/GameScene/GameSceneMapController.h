#pragma once

#include <string>
#include <any>
#include <typeinfo>
#include "stringhelper.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Scenes { class GameScene; }
class CursorControl;
namespace Client::Main::Scenes { class GameSceneScopeImportController; }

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
	class GameSceneMapController final
	{
	private:
		GameScene *const _scene;
		MainControl *const _main;
		ProgressBarControl *const _progressBar;
		ChatLogWindow *const _chatLog;
		ChatInputBoxControl *const _chatInput;
		MapListControl *const _mapListControl;
		DebugPanel *const _debugPanel;
		CursorControl *const _cursor;
		GameSceneScopeImportController *const _scopeImportController;
		ILogger *const _logger;

		LoadingScreenControl *_loadingScreen;
		bool _isChangingWorld = false;
		MapNameControl *_currentMapNameControl;

	public:
		virtual ~GameSceneMapController()
		{
			delete _scene;
			delete _main;
			delete _progressBar;
			delete _chatLog;
			delete _chatInput;
			delete _mapListControl;
			delete _debugPanel;
			delete _cursor;
			delete _scopeImportController;
			delete _logger;
			delete _loadingScreen;
			delete _currentMapNameControl;
		}

		GameSceneMapController(GameScene *scene, MainControl *main, ProgressBarControl *progressBar, ChatLogWindow *chatLog, ChatInputBoxControl *chatInput, MapListControl *mapListControl, DebugPanel *debugPanel, CursorControl *cursor, GameSceneScopeImportController *scopeImportController, ILogger *logger);

		bool getIsChangingWorld() const;
		LoadingScreenControl *getLoadingScreen() const;

		void EnsureLoadingScreen(const std::wstring &message = L"Loading Game...");

		void DisposeLoadingScreen();

		void UpdateLoadProgress(const std::wstring &message, float progress);

		void UpdateLoading(GameTime *gameTime);

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task ChangeMap([DynamicallyAccessedMembers(DynamicallyAccessedMemberTypes.PublicParameterlessConstructor)] Type worldType)
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
		Task *ChangeMap(std::type_info worldType);

		void UpdateMapName();
	};
}
