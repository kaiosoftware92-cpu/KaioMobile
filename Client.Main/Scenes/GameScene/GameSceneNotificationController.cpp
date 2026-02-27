#include "GameSceneNotificationController.h"
#include "../../Controls/UI/NotificationManager.h"
#include "../../MuGame.h"

using namespace Client::Main::Controls::UI;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;
using namespace MUnique::OpenMU::Network::Packets::ServerToClient;

namespace Client::Main::Scenes
{

	GameSceneNotificationController::GameSceneNotificationController(Controls::UI::NotificationManager *notificationManager, ChatLogWindow *chatLog) : _notificationManager(notificationManager), _chatLog(chatLog)
	{
	}

	void GameSceneNotificationController::AddPending(std::vector<(ServerMessage::MessageType Type, std::wstring Message)*> &messages)
	{
		if (messages.empty())
		{
			return;
		}

		{
			std::scoped_lock<std::mutex> lock(_pendingNotifications);
			_pendingNotifications.insert(_pendingNotifications.end(), messages.begin(), messages.end());
		}
	}

	void GameSceneNotificationController::Enqueue(ServerMessage::MessageType *messageType, const std::wstring &message)
	{
		MuGame::ScheduleOnMainThread([&] ()
		{
			{
				std::scoped_lock<std::mutex> lock(_pendingNotifications);
				_pendingNotifications.push_back((messageType, message));
			}
		});
	}

	void GameSceneNotificationController::ProcessPending()
	{
		if (_notificationManager == nullptr)
		{
			return;
		}

		std::vector<(ServerMessage::MessageType Type, std::wstring Message)*> currentBatch;
		{
			std::scoped_lock<std::mutex> lock(_pendingNotifications);
			if (_pendingNotifications.empty())
			{
				return;
			}

			currentBatch = std::vector<(ServerMessage::MessageType Type, std::wstring Message)*>(_pendingNotifications);
			_pendingNotifications.clear();
		}

		for (auto pending : currentBatch)
		{
			Color notificationColor;
			if (NotificationColors::TryGetValue(pending->Type, notificationColor))
			{
				if (pending->Type != ServerMessage::MessageType::BlueNormal)
				{
					_notificationManager->AddNotification(pending->Message, notificationColor);
				}
			}
			else
			{
				_chatLog == nullptr ? nullptr : _chatLog->AddMessage(L"", pending->Message, MessageType::System);
			}

			if (pending->Type == ServerMessage::MessageType::BlueNormal)
			{
				_chatLog == nullptr ? nullptr : _chatLog->AddMessage(L"", pending->Message, MessageType::System);
			}
		}
	}
