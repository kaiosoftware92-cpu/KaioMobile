#include "GameSceneChatController.h"
#include "GameSceneMapController.h"
#include "GameSceneDuelController.h"
#include "../../MuGame.h"

using namespace Client::Main::Controls::UI;
using namespace Client::Main::Models;
using namespace Microsoft::Extensions::Logging;

namespace Client::Main::Scenes
{

	GameSceneChatController::GameSceneChatController(GameSceneMapController *mapController, GameSceneDuelController *duelController, ChatLogWindow *chatLog, ILogger *logger) : _mapController(mapController), _duelController(duelController), _chatLog(chatLog), _logger(logger)
	{
	}

	void GameSceneChatController::OnChatMessageSendRequested(std::any sender, ChatMessageEventArgs *e)
	{
		if (_mapController == nullptr ? nullptr : _mapController->getIsChangingWorld() == true || MuGame::getNetwork() == nullptr || !MuGame::getNetwork()->getIsConnected())
		{
			_chatLog->AddMessage(L"System", L"Cannot send message while disconnected or changing maps.", MessageType::Error);
			return;
		}

		if (e->getMessageType() != MessageType::Whisper && _duelController == nullptr ? nullptr : _duelController->TryHandleDuelChatCommand(e->getMessage()) == true)
		{
			return;
		}
		if (e->getMessageType() == MessageType::Whisper)
		{
			Task::Run(async[&] ()
			{
				try
				{
					await MuGame::getNetwork()->SendWhisperMessageAsync(e->getReceiver(), e->getMessage());
				}
				catch (const std::runtime_error &ex)
				{
					_logger == nullptr ? nullptr : _logger->LogError(ex, L"Failed to send whisper message");
					MuGame::ScheduleOnMainThread([&] ()
					{
							_chatLog == nullptr ? nullptr : _chatLog->AddMessage(L"System", L"Failed to send whisper message.", MessageType::Error);
					});
				}
			});
		}
		else
		{
			Task::Run(async[&] ()
			{
				try
				{
					await MuGame::getNetwork()->SendPublicChatMessageAsync(e->getMessage());
				}
				catch (const std::runtime_error &ex)
				{
					_logger == nullptr ? nullptr : _logger->LogError(ex, L"Failed to send chat message");
					MuGame::ScheduleOnMainThread([&] ()
					{
							_chatLog == nullptr ? nullptr : _chatLog->AddMessage(L"System", L"Failed to send message.", MessageType::Error);
					});
				}
			});
		}
	}
}
