#include "BloodCastleHandler.h"
#include "../../NetworkManager.h"
#include "../../../MuGame.h"

using namespace Microsoft::Extensions::Logging;
using namespace MUnique::OpenMU::Network::Packets::ServerToClient;
using namespace Client::Main::Core::Client;
using namespace Client::Main::Networking;
using namespace Client::Main::Controls::UI;
using namespace Client::Main::Controls::UI::Game;
using namespace Client::Main::Core::Utilities;

namespace Client::Main::Networking::PacketHandling::Handlers
{

	BloodCastleHandler::BloodCastleHandler(ILoggerFactory *loggerFactory, CharacterState *characterState, NetworkManager *networkManager) : _logger(loggerFactory->CreateLogger<BloodCastleHandler*>()), _characterState(characterState), _networkManager(networkManager)
	{
	}

	Task *BloodCastleHandler::HandleMatchGameStateAsync(Memory<unsigned char> *packet)
	{
		try
		{
			if (packet->Length < 12)
			{
				_logger->LogWarning(L"MatchGameState packet too short: {Length}", packet->Length);
				return Task::CompletedTask;
			}

			auto span = packet->Span;
			unsigned char playState = span[3];
			unsigned short remainSec = static_cast<unsigned short>((span[5] << 8) | span[4]);
			unsigned short maxKillMonster = static_cast<unsigned short>((span[7] << 8) | span[6]);
			unsigned short curKillMonster = static_cast<unsigned short>((span[9] << 8) | span[8]);
			unsigned short questItemCarrierIndex = static_cast<unsigned short>((span[11] << 8) | span[10]);
			unsigned char questItemType = span->Length > 12 ? span[12] : static_cast<unsigned char>(0xFF);

			_logger->LogInformation(L"Blood Castle State: PlayState={PlayState}, Time={Time}s, Monsters={Cur}/{Max}, Carrier={Carrier}, ItemType={ItemType}", playState, remainSec, curKillMonster, maxKillMonster, questItemCarrierIndex, questItemType);

			MuGame::ScheduleOnMainThread([&] ()
			{
				switch (playState)
				{
					case 0: // Event start
						_logger->LogInformation(L"Blood Castle event started!");
						// Play sound, set animations, etc.
						break;
    
					case 1: // Playing - phase 1
					case 4: // Playing - phase 2
					{
						auto timeControl = BloodCastleTimeControl::getInstance();
						if (timeControl != nullptr)
						{
							if (!timeControl->getVisible())
							{
								timeControl->ShowWindow();
							}
							timeControl->SetTime(remainSec);
							timeControl->SetKillMonsterStatus(curKillMonster, maxKillMonster);
						}
    
						// Handle quest item carrier display
						if (questItemCarrierIndex != 0xFFFF && questItemType != 0xFF)
						{
							unsigned short maskedIndex = static_cast<unsigned short>(questItemCarrierIndex & 0x7FFF);
							_logger->LogDebug(L"Quest item carrier: Index={Index}, Type={Type}", maskedIndex, questItemType);
							// TODO: Display quest item on character model (EtcPart)
						}
						break;
    
					}
					case 2: // Event end
						_logger->LogInformation(L"Blood Castle event ended.");
						BloodCastleTimeControl::getInstance() == nullptr ? nullptr : BloodCastleTimeControl::getInstance()->HideWindow();
						// Stop background music, etc.
						break;
    
					case 3: // Special state (bridge activation?)
						_logger->LogInformation(L"Blood Castle special state (bridge activation?).");
						break;
    
					default:
						_logger->LogWarning(L"Unknown Blood Castle play state: {PlayState}", playState);
						break;
				}
			});
		}
		catch (const std::runtime_error &ex)
		{
			_logger->LogError(ex, L"Error parsing MatchGameState packet.");
		}

		return Task::CompletedTask;
	}

	Task *BloodCastleHandler::HandleBloodCastleEnterResponseAsync(Memory<unsigned char> *packet)
	{
		try
		{
			if (packet->Length < 4)
			{
				_logger->LogWarning(L"BloodCastleEnterResponse packet too short: {Length}", packet->Length);
				return Task::CompletedTask;
			}

			auto span = packet->Span;
			unsigned char result = span[3];

			_logger->LogInformation(L"Blood Castle Enter Response: Result={Result}", result);

			MuGame::ScheduleOnMainThread([&] ()
			{
	//C# TO C++ CONVERTER TODO TASK: 'switch expressions' are not converted by C# to C++ Converter:
	//					string message = result switch
	//					{
	//						0 => "Successfully entered Blood Castle!",
	//						1 => "Failed to enter Blood Castle.",
	//						2 => "Blood Castle ticket not found or invalid level.",
	//						3 => "You cannot enter at this time.",
	//						4 => "Blood Castle is full.",
	//						5 => "Your level is too low.",
	//						6 => "Your level is too high.",
	//						_ => $"Failed to enter Blood Castle (code: {result})."
	//					};
    
				if (result == 0)
				{
					_logger->LogInformation(L"Player successfully entered Blood Castle.");
					// Success - player will be teleported by server
				}
				else
				{
					_logger->LogWarning(L"Blood Castle entry failed: {Message}", message);
					RequestDialog::ShowInfo(message);
				}
			});
		}
		catch (const std::runtime_error &ex)
		{
			_logger->LogError(ex, L"Error parsing BloodCastleEnterResponse packet.");
		}

		return Task::CompletedTask;
	}

	void BloodCastleHandler::HandleBloodCastleResult(bool success, unsigned long long experience, int zen, int score)
	{
		_logger->LogInformation(L"Blood Castle Result: Success={Success}, Exp={Exp}, Zen={Zen}, Score={Score}", success, experience, zen, score);

		MuGame::ScheduleOnMainThread([&] ()
		{
			BloodCastleResultControl::getInstance() == nullptr ? nullptr : BloodCastleResultControl::getInstance()->ShowResult(success, experience, zen, score);
		});
	}
}
