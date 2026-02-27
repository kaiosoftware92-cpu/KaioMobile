#pragma once

#include <string>
#include <unordered_set>
#include <vector>
#include <algorithm>
#include <stdexcept>
#include <any>

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Scenes { class GameScene; }

using namespace Client::Main::Controllers;
using namespace Client::Main::Core::Models;
using namespace Client::Main::Core::Utilities;
using namespace Client::Main::Models;
using namespace Client::Main::Objects;
using namespace Client::Main::Objects::Effects;
using namespace Client::Main::Objects::Player;
using namespace Client::Main::Networking::PacketHandling::Handlers;
using namespace Client::Main::Worlds;
using namespace Microsoft::Extensions::Logging;
using namespace Microsoft::Extensions::Logging::Abstractions;
using namespace Microsoft::Xna::Framework;
using namespace Client::Main::Controls;

namespace Client::Main::Scenes
{
	class GameSceneScopeImportController final
	{
	private:
		GameScene *const _scene;
		ILogger *const _logger;
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private readonly HashSet<ushort> _activePlayerIds = new();
		std::unordered_set<unsigned short> _activePlayerIds = std::unordered_set<unsigned short>();
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private readonly HashSet<ushort> _activeMonsterIds = new();
		std::unordered_set<unsigned short> _activeMonsterIds = std::unordered_set<unsigned short>();
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private readonly HashSet<ushort> _activeNpcIds = new();
		std::unordered_set<unsigned short> _activeNpcIds = std::unordered_set<unsigned short>();
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private readonly HashSet<ushort> _activeItemIds = new();
		std::unordered_set<unsigned short> _activeItemIds = std::unordered_set<unsigned short>();

	public:
		virtual ~GameSceneScopeImportController()
		{
			delete _scene;
			delete _logger;
		}

//C# TO C++ CONVERTER TODO TASK: Throw expressions are not converted by C# to C++ Converter:
//ORIGINAL LINE: public GameSceneScopeImportController(GameScene scene, ILogger logger)
		GameSceneScopeImportController(GameScene *scene, ILogger *logger);

		Task *ImportPendingNpcsMonstersAsync();

		Task *ImportPendingRemotePlayersAsync();

		Task *ImportPendingDroppedItemsAsync();

		void ClearObjectTracking();

		void RemoveObjectFromTracking(unsigned short networkId);

		void EnsureHeroNetworkId(unsigned short expectedId, const std::wstring &context = L"");

		void EnsureWalkerNetworkId(WalkableWorldControl *walkable, unsigned short expectedId, const std::wstring &context = L"");
	};
}
