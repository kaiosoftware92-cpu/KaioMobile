//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "MiscGamePacketHandler.h"
#include "../../NetworkManager.h"
#include "../../../MuGame.h"
#include "../../../Core/Client/CharacterState.h"

using namespace Microsoft::Extensions::Logging;
using namespace MUnique::OpenMU::Network::Packets;
using namespace MUnique::OpenMU::Network::Packets::ServerToClient;
using namespace Client::Main::Core::Utilities;
using namespace Client::Main::Networking::Services;
using namespace Client::Main::Core::Client;
using namespace Client::Main::Controls::UI;
using namespace Client::Main::Controls::UI::Game;
using namespace Client::Main::Scenes;
using namespace Client::Main::Models;
using namespace Client::Main::Controls::UI::Game::Hud;

namespace Client::Main::Networking::PacketHandling::Handlers
{

	MiscGamePacketHandler::MiscGamePacketHandler(ILoggerFactory *loggerFactory, NetworkManager *networkManager, CharacterService *characterService, CharacterState *characterState, ScopeManager *scopeManager, TargetProtocolVersion targetVersion) : _logger(loggerFactory->CreateLogger<MiscGamePacketHandler*>()), _networkManager(networkManager), _characterService(characterService), _characterState(characterState), _targetVersion(targetVersion), _scopeManager(scopeManager)
	{
	}

	Task *MiscGamePacketHandler::HandleGuildJoinRequestAsync(Memory<unsigned char> *packet)
	{
		try
		{
			auto request = new MUnique::OpenMU::Network::Packets::ServerToClient::GuildJoinRequest(packet);
			unsigned short requesterId = request->RequesterId;
			string requesterName;
			if (!_scopeManager->TryGetScopeObjectName(requesterId, requesterName))
			{
				requesterName = StringHelper::formatSimple(L"Player (ID: {0})", requesterId & 0x7FFF);
			}
			_logger->LogInformation(L"Received guild join request from {Name} ({Id}).", requesterName, requesterId);

			MuGame::ScheduleOnMainThread([&] ()
			{
				RequestDialog::Show(StringHelper::formatSimple(L"{0} has invited you to their guild.", requesterName), onAccept: [&] ()
				{
							_ = _characterService->SendGuildJoinResponseAsync(true, requesterId);
							_logger->LogInformation(L"Accepted guild join invite from {Name} ({Id}).", requesterName, requesterId);
				}, onReject: [&] ()
				{
							_ = _characterService->SendGuildJoinResponseAsync(false, requesterId);
							_logger->LogInformation(L"Rejected guild join invite from {Name} ({Id}).", requesterName, requesterId);
						});
			});

			delete request;
		}
		catch (const std::runtime_error &ex)
		{
			_logger->LogError(ex, L"Error parsing GuildJoinRequest packet.");
		}
		return Task::CompletedTask;
	}

	Task *MiscGamePacketHandler::HandleTradeRequestAsync(Memory<unsigned char> *packet)
	{
		try
		{
			auto request = new TradeRequest(packet); // fallback to TradeRequest if TradeRequested does not exist
			std::wstring requesterName = request->Name;
			_logger->LogInformation(L"Received trade request from {Name}.", requesterName);

			MuGame::ScheduleOnMainThread([&] ()
			{
				RequestDialog::Show(StringHelper::formatSimple(L"{0} has requested a trade.", requesterName), onAccept: [&] ()
				{
							_ = _characterService->SendTradeResponseAsync(true);
							_logger->LogInformation(L"Accepted trade request from {Name}.", requesterName);
				}, onReject: [&] ()
				{
							_ = _characterService->SendTradeResponseAsync(false);
							_logger->LogInformation(L"Rejected trade request from {Name}.", requesterName);
						});
			});

			delete request;
		}
		catch (const std::runtime_error &ex)
		{
			_logger->LogError(ex, L"Error parsing TradeRequest packet.");
		}
		return Task::CompletedTask;
	}

	Task *MiscGamePacketHandler::HandleDuelStartRequestAsync(Memory<unsigned char> *packet)
	{
		try
		{
			auto request = new DuelStartRequest(packet);
			unsigned short requesterId = request->RequesterId;
			std::wstring requesterName = request->RequesterName;
			_logger->LogInformation(L"Received duel request from {Name} ({Id}).", requesterName, requesterId);

			_characterState->SetDuelPlayer(CharacterState::DuelPlayerType::Enemy, requesterId, requesterName);

			MuGame::ScheduleOnMainThread([&] ()
			{
				RequestDialog::Show(StringHelper::formatSimple(L"{0} has challenged you to a duel.", requesterName), onAccept: [&] ()
				{
							_ = _characterService->SendDuelResponseAsync(true, requesterId, requesterName);
							_logger->LogInformation(L"Accepted duel challenge from {Name} ({Id}).", requesterName, requesterId);
				}, onReject: [&] ()
				{
							_ = _characterService->SendDuelResponseAsync(false, requesterId, requesterName);
							_logger->LogInformation(L"Rejected duel challenge from {Name} ({Id}).", requesterName, requesterId);
						});
			});

			delete request;
		}
		catch (const std::runtime_error &ex)
		{
			_logger->LogError(ex, L"Error parsing DuelRequested packet.");
		}
		return Task::CompletedTask;
	}

	Task *MiscGamePacketHandler::HandleDuelStartResultAsync(Memory<unsigned char> *packet)
	{
		try
		{
			auto resultPacket = new DuelStartResult(packet);
			auto result = resultPacket->Result;
			unsigned short opponentId = resultPacket->OpponentId;
			std::wstring opponentName = resultPacket->OpponentName;

			_logger->LogInformation(L"Received DuelStartResult: {Result} vs {Opponent} ({OpponentId})", result, opponentName, opponentId);

			if (result == DuelStartResult::DuelStartResultType::Success)
			{
				_characterState->EnableDuel(true);
				_characterState->SetHeroAsDuelPlayer(CharacterState::DuelPlayerType::Hero);
				_characterState->SetDuelPlayer(CharacterState::DuelPlayerType::Enemy, opponentId, opponentName);

				ShowSystemMessage(StringHelper::formatSimple(L"Duel started with {0}.", opponentName), MessageType::System);
			}
			else
			{
				// Mirror SourceMain5.2 behavior: store enemy and show an error/system message.
				_characterState->SetDuelPlayer(CharacterState::DuelPlayerType::Enemy, opponentId, opponentName);

	//C# TO C++ CONVERTER TODO TASK: 'switch expressions' are not converted by C# to C++ Converter:
	//					string msg = result switch
	//					{
	//						DuelStartResult.DuelStartResultType.FailedByTooLowLevel => "Duel failed: minimum level is 30.",
	//						DuelStartResult.DuelStartResultType.Refused => $"{opponentName} refused your duel request.",
	//						DuelStartResult.DuelStartResultType.FailedByNoFreeRoom => "Duel failed: no free duel room.",
	//						DuelStartResult.DuelStartResultType.FailedByNotEnoughMoney => "Duel failed: not enough money.",
	//						DuelStartResult.DuelStartResultType.FailedByError => "Duel failed due to an error.",
	//						_ => $"Duel failed: {result}.",
	//					};

				ShowSystemMessage(msg, MessageType::Error);
			}

			delete resultPacket;
		}
		catch (const std::runtime_error &ex)
		{
			_logger->LogError(ex, L"Error parsing DuelStartResult packet.");
		}

		return Task::CompletedTask;
	}

	Task *MiscGamePacketHandler::HandleDuelEndAsync(Memory<unsigned char> *packet)
	{
		try
		{
			auto duelEnd = new DuelEnd(packet);
			_logger->LogInformation(L"Received DuelEnd: Result={Result}, Opponent={OpponentName} ({OpponentId})", duelEnd->Result, duelEnd->OpponentName, duelEnd->OpponentId);

			if (duelEnd->Result == 0)
			{
				_characterState->EnableDuel(false);
				_characterState->EnablePetDuel(false);
				ShowSystemMessage(L"Duel ended.", MessageType::System);
			}

			delete duelEnd;
		}

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
