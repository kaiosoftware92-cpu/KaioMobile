#pragma once

#include "IGamePacketHandler.h"
#include <string>
#include <vector>
#include <iostream>
#include <stdexcept>
#include <mutex>
#include "stringhelper.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Networking::PacketHandling::Handlers { class ChatDispatch; }

using namespace Client::Main::Controls::UI; // For ChatLogWindow, NotificationManager
using namespace Client::Main::Core::Utilities; // For PacketHandlerAttribute
using namespace Client::Main::Scenes; // For GameScene
using namespace Client::Main::Objects::Effects; // For ChatBubbleObject
using namespace Client::Main::Objects::Player; // For PlayerObject
using namespace Client::Main::Controls; // For WalkableWorldControl
using namespace Microsoft::Extensions::Logging;
using namespace MUnique::OpenMU::Network::Packets::ServerToClient;

namespace Client::Main::Networking::PacketHandling::Handlers
{
	/// <summary>
	/// Implements IGamePacketHandler to process server and chat messages.
	/// </summary>
	class ChatMessageHandler : public IGamePacketHandler
	{
		// ──────────────────────────── Fields ────────────────────────────
	private:
		ILogger<ChatMessageHandler*> *const _logger;
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private static readonly List<(ServerMessage.MessageType Type, string Message)> _pendingServerMessages = new();
		static std::vector<(ServerMessage::MessageType Type, std::wstring Message)*> _pendingServerMessages;
		static std::mutex _pendingServerMessagesLock;
		static Regex *const _leadingZerosRegex;
		static std::mutex _lastMsgLock;
		static(DateTime Time, std::wstring Text) _lastBlueSystemMessage;

		// ───────────────────────── Constructors ─────────────────────────
	public:
		virtual ~ChatMessageHandler()
		{
			delete _logger;
		}

		ChatMessageHandler(ILoggerFactory *loggerFactory);

		// ─────────────────────── Packet Handlers ────────────────────────

//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [PacketHandler(0x0D, PacketRouter.NoSubCode)] public Task HandleServerMessageAsync(Memory<byte> packet)
		Task *HandleServerMessageAsync(Memory<unsigned char> *packet);

//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [PacketHandler(0x01, PacketRouter.NoSubCode)] public Task HandleObjectMessageAsync(Memory<byte> packet)
		Task *HandleObjectMessageAsync(Memory<unsigned char> *packet);

//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [PacketHandler(0x00, PacketRouter.NoSubCode)] public Task HandleChatMessageAsync(Memory<byte> packet)
		Task *HandleChatMessageAsync(Memory<unsigned char> *packet);

	private:
		void ProcessChatOnMainThread(ChatDispatch *dispatch);

		// ───────────────────────── Static API ──────────────────────────

		/// <summary>
		/// Retrieves and clears any queued server messages for processing when the scene is ready.
		/// </summary>
//C# TO C++ CONVERTER TODO TASK: Methods returning tuples are not converted by C# to C++ Converter:
//		public static List<(ServerMessage.MessageType Type, string Message)> TakePendingServerMessages()
//		{
//			lock (_pendingServerMessagesLock)
//			{
//				var copy = new List<(ServerMessage.MessageType, string)>(_pendingServerMessages);
//				_pendingServerMessages.Clear();
//				return copy;
//			}
//		}

		/// <summary>
		/// Returns last BlueNormal message if it's not older than maxAgeMs. Otherwise null.
		/// </summary>
	public:
		static std::wstring TryGetRecentBlueSystemMessage(int maxAgeMs = 1500);

	private:
		class ChatDispatch final
		{
		private:
			GameScene *Scene;
			std::wstring Sender;
			std::wstring RawText;
			ChatMessage::ChatMessageType *Type;

		public:
			GameScene *getScene() const;
			std::wstring getSender() const;
			std::wstring getRawText() const;
			ChatMessage::ChatMessageType *getType() const;

			ChatDispatch(GameScene *scene, const std::wstring &sender, const std::wstring &rawText, ChatMessage::ChatMessageType *type);
		};
	};
}
