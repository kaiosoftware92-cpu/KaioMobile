#include "GameSceneWindowCloseController.h"
#include "../../MuGame.h"

using namespace Client::Main::Controls::UI::Game;
using namespace Client::Main::Controls::UI::Game::Inventory;
using namespace Client::Main::Controls::UI::Game::Trade;
using namespace Microsoft::Extensions::Logging;

namespace Client::Main::Scenes
{

	GameSceneWindowCloseController::GameSceneWindowCloseController(InventoryControl *inventoryControl, ILogger *logger) : _inventoryControl(inventoryControl), _logger(logger)
	{
	}

	void GameSceneWindowCloseController::OnHeroMoved(std::any sender, EventArgs *e)
	{
		if (NpcShopControl::getInstance()->getVisible())
		{
			_logger == nullptr ? nullptr : _logger->LogInformation(L"Hero moved, closing NPC shop window.");
			NpcShopControl::getInstance()->setVisible(false);
			CloseInventoryIfVisible();
			SendCloseNpcRequestAsync();
		}

		if (VaultControl::getInstance()->getVisible())
		{
			_logger == nullptr ? nullptr : _logger->LogInformation(L"Hero moved, closing Vault (storage) window.");
			VaultControl::getInstance()->CloseWindow();
			CloseInventoryIfVisible();
			SendCloseNpcRequestAsync();
		}

		if (ChaosMixControl::getInstance()->getVisible())
		{
			_logger == nullptr ? nullptr : _logger->LogInformation(L"Hero moved, closing Chaos Mix window.");
			bool closed = ChaosMixControl::getInstance()->CloseWindow();
			if (closed)
			{
				CloseInventoryIfVisible();
			}
		}

		if (TradeControl::getInstance()->getVisible())
		{
			_logger == nullptr ? nullptr : _logger->LogInformation(L"Hero moved, cancelling trade.");
			TradeControl::getInstance()->Hide();
			auto svc = MuGame::getNetwork() == nullptr ? nullptr : MuGame::getNetwork()->GetCharacterService();
			if (svc != nullptr)
			{
				_ = svc->SendTradeCancelAsync();
			}
		}
	}

	void GameSceneWindowCloseController::OnHeroTookDamage(std::any sender, EventArgs *e)
	{
		if (VaultControl::getInstance()->getVisible())
		{
			_logger == nullptr ? nullptr : _logger->LogInformation(L"Hero took damage, closing Vault (storage) window.");
			VaultControl::getInstance()->CloseWindow();
			CloseInventoryIfVisible();
			SendCloseNpcRequestAsync();
		}

		if (ChaosMixControl::getInstance()->getVisible())
		{
			_logger == nullptr ? nullptr : _logger->LogInformation(L"Hero took damage, closing Chaos Mix window.");
			bool closed = ChaosMixControl::getInstance()->CloseWindow();
			if (closed)
			{
				CloseInventoryIfVisible();
			}
		}

		if (TradeControl::getInstance()->getVisible())
		{
			_logger == nullptr ? nullptr : _logger->LogInformation(L"Hero took damage, cancelling trade.");
			TradeControl::getInstance()->Hide();
			auto svc = MuGame::getNetwork() == nullptr ? nullptr : MuGame::getNetwork()->GetCharacterService();
			if (svc != nullptr)
			{
				_ = svc->SendTradeCancelAsync();
			}
		}
	}

	void GameSceneWindowCloseController::CloseInventoryIfVisible()
	{
		if (_inventoryControl == nullptr ? nullptr : _inventoryControl->getVisible() == true)
		{
			_inventoryControl->Hide();
		}
	}

	void GameSceneWindowCloseController::SendCloseNpcRequestAsync()
	{
		auto svc = MuGame::getNetwork() == nullptr ? nullptr : MuGame::getNetwork()->GetCharacterService();
		if (svc == nullptr)
		{
			return;
		}

		Task::Run(async[&] ()
		{
			try
			{
				await svc->SendCloseNpcRequestAsync();
			}
			catch (const std::runtime_error &ex)
			{
				_logger == nullptr ? nullptr : _logger->LogError(ex, L"Failed to send close NPC request");
			}
		});
	}
}
