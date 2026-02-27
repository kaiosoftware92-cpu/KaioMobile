//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "ChatMessageHandler.h"
#include "../../../MuGame.h"
#include "../../../Models/Chat/MessageType.h"
#include "../../../Controllers/SoundController.h"

using namespace Client::Main::Controls::UI;
using namespace Client::Main::Core::Utilities;
using namespace Client::Main::Scenes;
using namespace Client::Main::Objects::Effects;
using namespace Client::Main::Objects::Player;
using namespace Client::Main::Controls;
using namespace Microsoft::Extensions::Logging;
using namespace MUnique::OpenMU::Network::Packets::ServerToClient;

namespace Client::Main::Networking::PacketHandling::Handlers
{

std::vector<(ServerMessage::MessageType Type, std::wstring Message)*> ChatMessageHandler::_pendingServerMessages;
Regex *const ChatMessageHandler::_leadingZerosRegex = new Regex(LR"(^0+(?=\S))", RegexOptions::Compiled);

	ChatMessageHandler::ChatMessageHandler(ILoggerFactory *loggerFactory) : _logger(loggerFactory->CreateLogger<ChatMessageHandler*>())
	{
	}

	Task *ChatMessageHandler::HandleServerMessageAsync(Memory<unsigned char> *packet)
	{
		auto serverMsg = new ServerMessage(packet);
		std::wstring original = serverMsg->Message;
		std::wstring cleaned = _leadingZerosRegex->Replace(original, L"");

		auto scene = MuGame::getInstance() == nullptr ? nullptr : dynamic_cast<GameScene*>(MuGame::getInstance()->getActiveScene());
		if (scene == nullptr)
		{
			_logger->LogWarning(L"GameScene is null when handling ServerMessage (0x0D). Queuing message: Type={Type}, Content='{Message}'", serverMsg->Type, cleaned);

			{
				std::scoped_lock<std::mutex> lock(_pendingServerMessagesLock);
				_pendingServerMessages.push_back((serverMsg->Type, cleaned));
			}

			delete serverMsg;
			return Task::CompletedTask;
		}

		try
		{
			_logger->LogInformation(L"Received ServerMessage (0x0D): Type={Type}, Original='{Original}', Cleaned='{Cleaned}'", serverMsg->Type, original, cleaned);

			// for contextual popups (e.g., buy failed reason), remember last BlueNormal
			if (serverMsg->Type == ServerMessage::MessageType::BlueNormal && !StringHelper::isEmptyOrWhiteSpace(cleaned))
			{
				{
					std::scoped_lock<std::mutex> lock(_lastMsgLock);
					_lastBlueSystemMessage = (DateTime::UtcNow, cleaned);
				}

				// Check if this message is from a recently talked-to NPC
				auto characterState = MuGame::getNetwork() == nullptr ? nullptr : MuGame::getNetwork()->GetCharacterState();
				if (characterState != nullptr && characterState->getLastNpcNetworkId() != 0)
				{
					unsigned short npcId = characterState->getLastNpcNetworkId();
					unsigned short npcType = characterState->getLastNpcTypeNumber();

					// Try to show chat bubble above the NPC
					MuGame::ScheduleOnMainThread([&] ()
					{
						if (scene == nullptr ? nullptr : scene->World == nullptr)
						{
					delete serverMsg;
							return;
						}
    
						auto world = scene->World;
						std::any npc;
						if (world->TryGetWalkerById(npcId, npc) && npc != nullptr)
						{
							std::wstring npcName = NpcDatabase::GetNpcName(npcType);
							auto bubble = new ChatBubbleObject(cleaned, npcId, npcName);
							world->Objects->Add(bubble);
    
							_logger->LogDebug(L"Created chat bubble for NPC {NpcId} ({NpcName}): '{Message}'", npcId, npcName, cleaned);

//C# TO C++ CONVERTER TODO TASK: A 'delete bubble' statement was not added since bubble was passed to a method or constructor. Handle memory management manually.
						}
					});
				}
			}

			// Queue for UI-thread processing in GameScene
			if (serverMsg->Type != ServerMessage::MessageType::BlueNormal)
			{
				scene->ShowNotificationMessage(serverMsg->Type, cleaned);
			}

			// Also print to console with prefix based on message type
	//C# TO C++ CONVERTER TODO TASK: 'switch expressions' are not converted by C# to C++ Converter:
	//				string prefix = serverMsg.Type switch
	//				{
	//					ServerMessage.MessageType.GoldenCenter => "[GOLDEN]: ",
	//					ServerMessage.MessageType.BlueNormal => "[SYSTEM]: ",
	//					ServerMessage.MessageType.GuildNotice => "[GUILD_NOTICE]: ",
	//					_ => "[SERVER]: "
	//				};
			std::wcout << StringHelper::formatSimple(L"{0}{1}", prefix, cleaned) << std::endl;
		}
		catch (const std::runtime_error &ex)
		{
			_logger->LogError(ex, L"Error processing ServerMessage (0x0D).");
		}

		delete serverMsg;
		return Task::CompletedTask;
	}

	Task *ChatMessageHandler::HandleObjectMessageAsync(Memory<unsigned char> *packet)
	{
		try
		{
			auto msg = new ObjectMessage(packet);
			unsigned short targetId = static_cast<unsigned short>(msg->ObjectId & 0x7FFF);
			std::wstring text = (msg->Message != nullptr) ? msg->Message : L"";

			_logger->LogInformation(L"Received ObjectMessage (0x01): Target={TargetId:X4}, Text='{Text}'", targetId, text);

			MuGame::ScheduleOnMainThread([&] ()
			{
				auto scene = MuGame::getInstance() == nullptr ? nullptr : dynamic_cast<GameScene*>(MuGame::getInstance()->getActiveScene());
				if (scene == nullptr ? nullptr : scene->World == nullptr)
				{
			delete msg;
					return;
				}
    
				auto world = scene->World;
				std::any target;
				if (world->TryGetWalkerById(targetId, target) && target != nullptr)
				{
					// Reuse chat bubble UI to show NPC/player overhead messages.
					auto bubble = new ChatBubbleObject(text, targetId, target::DisplayName);
					world->Objects->Add(bubble);

//C# TO C++ CONVERTER TODO TASK: A 'delete bubble' statement was not added since bubble was passed to a method or constructor. Handle memory management manually.
				}
    
				scene->getChatLog() == nullptr ? nullptr : scene->getChatLog()->AddMessage(L"System", text, Client::Main::Models::MessageType::System);
			});

			delete msg;
		}
		catch (const std::runtime_error &ex)
		{
			_logger->LogError(ex, L"Error parsing ObjectMessage (0x01).");
		}

		return Task::CompletedTask;
	}

	Task *ChatMessageHandler::HandleChatMessageAsync(Memory<unsigned char> *packet)
	{
		auto scene = MuGame::getInstance() == nullptr ? nullptr : dynamic_cast<GameScene*>(MuGame::getInstance()->getActiveScene());
		if (scene == nullptr)
		{
			_logger->LogWarning(L"GameScene is null when handling ChatMessage (0x00). Cannot display message.");
			return Task::CompletedTask;
		}

		try
		{
			auto chatMsg = new ChatMessage(packet);
			_logger->LogInformation(L"Received ChatMessage (0x00): From={Sender}, Type={Type}, Message='{Message}'", chatMsg->Sender, chatMsg->Type, chatMsg->Message);

			std::wstring sender = chatMsg->Sender;
			std::wstring rawText = chatMsg->Message;
			auto type = chatMsg->Type;

			auto dispatch = new ChatDispatch(scene, sender, rawText, type);
			MuGame::ScheduleOnMainThread(ProcessChatOnMainThread, dispatch);

	//C# TO C++ CONVERTER TODO TASK: 'switch expressions' are not converted by C# to C++ Converter:
	//				string prefix = type switch
	//				{
	//					ChatMessage.ChatMessageType.Whisper => $"Whisper [{sender}]: ",
	//					ChatMessage.ChatMessageType.Normal => $"[{sender}]: ",
	//					_ => $"[{sender} ({type})]: "
	//				};
			std::wcout << StringHelper::formatSimple(L"{0}{1}", prefix, rawText) << std::endl;

//C# TO C++ CONVERTER TODO TASK: A 'delete dispatch' statement was not added since dispatch was passed to a method or constructor. Handle memory management manually.
			delete chatMsg;
		}
		catch (const std::runtime_error &ex)
		{
			_logger->LogError(ex, L"Error parsing ChatMessage (0x00).");
		}

		return Task::CompletedTask;
	}

	void ChatMessageHandler::ProcessChatOnMainThread(ChatDispatch *dispatch)
	{
		auto scene = dispatch->getScene();
		if (scene == nullptr)
		{
			_logger->LogWarning(L"ChatLogWindow not found for ChatMessage from {Sender}.", dispatch->getSender());
			return;
		}

		auto chatLog = scene->getChatLog();
		if (chatLog == nullptr)
		{
			_logger->LogWarning(L"ChatLogWindow not found for ChatMessage from {Sender}.", dispatch->getSender());
			return;
		}


//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
