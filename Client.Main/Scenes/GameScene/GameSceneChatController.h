#pragma once

#include <stdexcept>
#include <any>

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Scenes { class GameSceneMapController; }
namespace Client::Main::Scenes { class GameSceneDuelController; }

using namespace Client::Main::Controls::UI;
using namespace Client::Main::Models;
using namespace Microsoft::Extensions::Logging;

namespace Client::Main::Scenes
{
	class GameSceneChatController final
	{
	private:
		GameSceneMapController *const _mapController;
		GameSceneDuelController *const _duelController;
		ChatLogWindow *const _chatLog;
		ILogger *const _logger;

	public:
		virtual ~GameSceneChatController()
		{
			delete _mapController;
			delete _duelController;
			delete _chatLog;
			delete _logger;
		}

		GameSceneChatController(GameSceneMapController *mapController, GameSceneDuelController *duelController, ChatLogWindow *chatLog, ILogger *logger);

		void OnChatMessageSendRequested(std::any sender, ChatMessageEventArgs *e);
	};
}
