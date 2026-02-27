#pragma once

#include <string>
#include <vector>
#include <cmath>
#include <stdexcept>
#include "stringhelper.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Scenes { class GameScene; }

using namespace Client::Main::Controls::UI;
using namespace Client::Main::Models;
using namespace Client::Main::Objects::Player;
using namespace Microsoft::Extensions::Logging;

namespace Client::Main::Scenes
{
	class GameSceneDuelController final
	{
	private:
		GameScene *const _scene;
		ChatLogWindow *const _chatLog;
		ILogger *const _logger;

	public:
		virtual ~GameSceneDuelController()
		{
			delete _scene;
			delete _chatLog;
			delete _logger;
		}

		GameSceneDuelController(GameScene *scene, ChatLogWindow *chatLog, ILogger *logger);

		bool TryHandleDuelChatCommand(const std::wstring &message);

		void OnDuelRequestedFromContextMenu(unsigned short targetPlayerId, const std::wstring &targetPlayerName);

		bool IsDuelAttackTarget(PlayerObject *targetPlayer);

	private:
		void TrySendDuelStopRequest();

		void TrySendDuelStartRequest(const std::wstring &targetName = L"");

		PlayerObject *FindDuelTarget(const std::wstring &targetName);

		bool CanRequestDuelWithTarget(PlayerObject *target, bool explicitTarget, std::wstring &reason);

		bool IsInChaosCastle();
	};
}
