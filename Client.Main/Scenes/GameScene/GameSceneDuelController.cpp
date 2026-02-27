//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "GameSceneDuelController.h"
#include "../GameScene.h"
#include "../../MuGame.h"
#include "../../Core/Client/CharacterState.h"
#include "../../Models/Direction.h"

using namespace Client::Main::Controls::UI;
using namespace Client::Main::Models;
using namespace Client::Main::Objects::Player;
using namespace Microsoft::Extensions::Logging;

namespace Client::Main::Scenes
{

	GameSceneDuelController::GameSceneDuelController(GameScene *scene, ChatLogWindow *chatLog, ILogger *logger) : _scene(scene), _chatLog(chatLog), _logger(logger)
	{
	}

	bool GameSceneDuelController::TryHandleDuelChatCommand(const std::wstring &message)
	{
		if (StringHelper::isEmptyOrWhiteSpace(message))
		{
			return false;
		}

		std::wstring command = StringHelper::trim(message);
		if (command.length() > 0 && (command[0] == L'~' || command[0] == L'@' || command[0] == L'$'))
		{
			command = StringHelper::trimStart(command.substr(1));
		}

		if (command.StartsWith(L"/duelend", StringComparison::OrdinalIgnoreCase))
		{
			TrySendDuelStopRequest();
			return true;
		}

		if (command.StartsWith(L"/duelstart", StringComparison::OrdinalIgnoreCase))
		{
			std::vector<std::wstring> parts = command.Split(L' ', StringSplitOptions::RemoveEmptyEntries);
			std::wstring targetName = parts.size() >= 2 ? parts[1] : L"";
			TrySendDuelStartRequest(targetName);
			return true;
		}

		return false;
	}

	void GameSceneDuelController::OnDuelRequestedFromContextMenu(unsigned short targetPlayerId, const std::wstring &targetPlayerName)
	{
		if (_scene->World == nullptr || _scene->getHero() == nullptr)
		{
			return;
		}

		PlayerObject *targetPlayer = nullptr;
		auto players = _scene->World.Players;
		for (int i = 0; i < players->Count; i++)
		{
			auto p = players[i];
			if (p != nullptr && p->NetworkId == targetPlayerId)
			{
				targetPlayer = p;
				break;
			}
		}

		if (targetPlayer == nullptr)
		{
			_chatLog == nullptr ? nullptr : _chatLog->AddMessage(L"System", L"Target player is no longer available.", MessageType::Error);
			return;
		}

		string reason;
		if (!CanRequestDuelWithTarget(targetPlayer, true, reason))
		{
			_chatLog == nullptr ? nullptr : _chatLog->AddMessage(L"System", reason, MessageType::Error);
			return;
		}

		auto characterService = MuGame::getNetwork() == nullptr ? nullptr : MuGame::getNetwork()->GetCharacterService();
		if (characterService == nullptr)
		{
			_chatLog == nullptr ? nullptr : _chatLog->AddMessage(L"System", L"CharacterService not available.", MessageType::Error);
			return;
		}

		Task::Run(async[&] ()
		{
			try
			{
				await characterService->SendDuelStartRequestAsync(targetPlayerId, targetPlayerName);
			}
			catch (const std::runtime_error &ex)
			{
				_logger == nullptr ? nullptr : _logger->LogError(ex, L"Failed to send duel request.");
				MuGame::ScheduleOnMainThread([&] ()
				{
						_chatLog == nullptr ? nullptr : _chatLog->AddMessage(L"System", L"Failed to send duel request.", MessageType::Error);
				});
			}
		});
	}

	bool GameSceneDuelController::IsDuelAttackTarget(PlayerObject *targetPlayer)
	{
		auto state = MuGame::getNetwork() == nullptr ? nullptr : MuGame::getNetwork()->GetCharacterState();
		if (state == nullptr || !state->getIsDuelActive() || targetPlayer == nullptr)
		{
			return false;
		}

		unsigned short enemyId = state->GetDuelPlayerId(Core::Client::CharacterState::DuelPlayerType::Enemy);
		if (enemyId == 0)
		{
			return false;
		}

		return targetPlayer->getNetworkId() == enemyId;
	}

	void GameSceneDuelController::TrySendDuelStopRequest()
	{
		if (IsInChaosCastle())
		{
			_chatLog == nullptr ? nullptr : _chatLog->AddMessage(L"System", L"You can't use duel commands in Chaos Castle.", MessageType::System);
			return;
		}

		auto state = MuGame::getNetwork() == nullptr ? nullptr : MuGame::getNetwork()->GetCharacterState();
		if (state == nullptr)
		{
			return;
		}

		if (!state->getIsDuelActive())
		{
			return;
		}

		auto characterService = MuGame::getNetwork() == nullptr ? nullptr : MuGame::getNetwork()->GetCharacterService();
		if (characterService == nullptr)
		{
			_chatLog == nullptr ? nullptr : _chatLog->AddMessage(L"System", L"CharacterService not available.", MessageType::Error);
			return;
		}

		Task::Run(async[&] ()
		{
			try
			{
				await characterService->SendDuelStopRequestAsync();
			}
			catch (const std::runtime_error &ex)
			{
				_logger == nullptr ? nullptr : _logger->LogError(ex, L"Failed to send duel stop request.");
				MuGame::ScheduleOnMainThread([&] ()
				{
						_chatLog == nullptr ? nullptr : _chatLog->AddMessage(L"System", L"Failed to stop duel.", MessageType::Error);
				});
			}
		});
	}

	void GameSceneDuelController::TrySendDuelStartRequest(const std::wstring &targetName)
	{
		if (_scene->getHero() == nullptr || _scene->World == nullptr)
		{
			return;
		}

		if (IsInChaosCastle())
		{
			_chatLog == nullptr ? nullptr : _chatLog->AddMessage(L"System", L"You can't use duel commands in Chaos Castle.", MessageType::System);
			return;
		}

		auto state = MuGame::getNetwork() == nullptr ? nullptr : MuGame::getNetwork()->GetCharacterState();
		if (state == nullptr)
		{
			return;
		}

		if (state->getIsDuelActive())
		{
			_chatLog == nullptr ? nullptr : _chatLog->AddMessage(L"System", L"You are already in a duel.", MessageType::System);
			return;
		}

		if (state->getLevel() < 30)
		{
			_chatLog == nullptr ? nullptr : _chatLog->AddMessage(L"System", L"You must be at least level 30 to start a duel.", MessageType::Error);
			return;
		}

		auto targetPlayer = FindDuelTarget(targetName);
		if (targetPlayer == nullptr)
		{
			_chatLog == nullptr ? nullptr : _chatLog->AddMessage(L"System", L"No valid duel target found nearby.", MessageType::Error);
			return;
		}


//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
