#pragma once

#include <string>
#include <unordered_map>
#include <vector>
#include <mutex>

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Controls::UI { class NotificationManager; }

using namespace Client::Main::Controls::UI;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;
using namespace MUnique::OpenMU::Network::Packets::ServerToClient;

namespace Client::Main::Scenes
{
	class GameSceneNotificationController final
	{
	private:
		Controls::UI::NotificationManager *const _notificationManager;
		ChatLogWindow *const _chatLog;
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private readonly List<(ServerMessage.MessageType Type, string Message)> _pendingNotifications = new();
		std::vector<(ServerMessage::MessageType Type, std::wstring Message)*> _pendingNotifications = std::vector<(ServerMessage::MessageType Type, std::wstring Message)*>();
		static readonly std::unordered_map<ServerMessage::MessageType*, Color*> NotificationColors = new()
		{
			{
				ServerMessage::MessageType::GoldenCenter, Color::Goldenrod
			}
		   ,
		   {
				ServerMessage::MessageType::BlueNormal, new Color(100, 150, 255)
		   }
		   ,
		   {
				ServerMessage::MessageType::GuildNotice, new Color(144, 238, 144) }
		   }

	public:
		virtual ~GameSceneNotificationController()
		{
			delete _notificationManager;
			delete _chatLog;
		}

		GameSceneNotificationController(Controls::UI::NotificationManager *notificationManager, ChatLogWindow *chatLog);

		void AddPending(std::vector<(ServerMessage::MessageType Type, std::wstring Message)*> &messages);

		void Enqueue(ServerMessage::MessageType *messageType, const std::wstring &message);

		void ProcessPending();
		}
	};
