#pragma once

#include <string>
#include <unordered_set>
#include <vector>
#include <stack>
#include <stdexcept>
#include <any>
#include "stringhelper.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Scenes { class GameScene; }

using namespace Client::Main::Content;
using namespace Client::Main::Controls;
using namespace Client::Main::Controls::UI;
using namespace Client::Main::Helpers;
using namespace Microsoft::Extensions::Logging;

namespace Client::Main::Scenes
{
	class GameSceneUiPreloadController final
	{
	private:
		GameScene *const _scene;
		ILogger *const _logger;

	public:
		virtual ~GameSceneUiPreloadController()
		{
			delete _scene;
			delete _logger;
		}

		GameSceneUiPreloadController(GameScene *scene, ILogger *logger);

		Task *StartPreloadAsync();

		/// <summary>
		/// Pre-loads common UI textures in background to prevent freezes when opening windows.
		/// This runs async with low priority to avoid impacting gameplay FPS.
		/// </summary>
	private:
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: private async Task PreloadCommonUIAssetsAsync()
		Task *PreloadCommonUIAssetsAsync();

		std::vector<GameControl*> EnumerateUiControls();
	};
}
