#pragma once

#include <stdexcept>
#include <any>

using namespace Client::Main::Controls::UI::Game;
using namespace Client::Main::Controls::UI::Game::Inventory;
using namespace Client::Main::Controls::UI::Game::Trade;
using namespace Microsoft::Extensions::Logging;

namespace Client::Main::Scenes
{
	class GameSceneWindowCloseController final
	{
	private:
		InventoryControl *const _inventoryControl;
		ILogger *const _logger;

	public:
		virtual ~GameSceneWindowCloseController()
		{
			delete _inventoryControl;
			delete _logger;
		}

		GameSceneWindowCloseController(InventoryControl *inventoryControl, ILogger *logger);

		void OnHeroMoved(std::any sender, EventArgs *e);

		void OnHeroTookDamage(std::any sender, EventArgs *e);

	private:
		void CloseInventoryIfVisible();

		void SendCloseNpcRequestAsync();
	};
}
