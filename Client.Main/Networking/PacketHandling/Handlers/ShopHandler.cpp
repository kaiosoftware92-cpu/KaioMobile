//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "ShopHandler.h"
#include "../../NetworkManager.h"
#include "../../../MuGame.h"

using namespace Microsoft::Extensions::Logging;
using namespace MUnique::OpenMU::Network::Packets::ServerToClient;
using namespace Client::Main::Core::Client;
using namespace Client::Main::Core::Utilities;
using namespace Client::Main::Networking;
using namespace Client::Main::Controls::UI::Game::Inventory;
using namespace Client::Main::Controls::UI;
using namespace Client::Main::Scenes;
using namespace Client::Main::Controls::UI::Game;

namespace Client::Main::Networking::PacketHandling::Handlers
{

	ShopHandler::ShopHandler(ILoggerFactory *loggerFactory, CharacterState *characterState, NetworkManager *networkManager, TargetProtocolVersion targetVersion) : _logger(loggerFactory->CreateLogger<ShopHandler*>()), _characterState(characterState), _networkManager(networkManager), _targetVersion(targetVersion)
	{
	}

	Task *ShopHandler::HandleNpcWindowResponseAsync(Memory<unsigned char> *packet)
	{
		try
		{
			auto resp = new NpcWindowResponse(packet);
			_lastWindow = resp->Window;

			if (resp->Window == NpcWindowResponse::NpcWindow::Merchant || resp->Window == NpcWindowResponse::NpcWindow::Merchant1)
			{
				_characterState->ClearShopItems();

				// Check if the NPC can repair items using the last NPC type number
				bool canRepair = false;
				if (_characterState->getLastNpcTypeNumber() != 0)
				{
					canRepair = NpcDatabase::CanNpcRepair(_characterState->getLastNpcTypeNumber());
					_logger->LogDebug(L"NPC type {TypeId} CanRepair = {CanRepair}", _characterState->getLastNpcTypeNumber(), canRepair);
				}

				MuGame::ScheduleOnMainThread([&] ()
				{
					auto shop = NpcShopControl::getInstance();
					shop->SetRepairShop(canRepair);
					shop->setVisible(true);
					shop->BringToFront();
    
					// Also open the inventory side-by-side
					auto scene = MuGame::getInstance() == nullptr ? nullptr : dynamic_cast<GameScene*>(MuGame::getInstance()->getActiveScene());
					scene == nullptr ? nullptr : (scene->getInventoryControl() == nullptr ? nullptr : scene->getInventoryControl()->Show());
				});
			}
			else if (resp->Window == NpcWindowResponse::NpcWindow::VaultStorage)
			{
				_characterState->ClearVaultItems();
				MuGame::ScheduleOnMainThread([&] ()
				{
					auto vault = VaultControl::getInstance();
					vault->setVisible(true);
					vault->BringToFront();
					auto scene = MuGame::getInstance() == nullptr ? nullptr : dynamic_cast<GameScene*>(MuGame::getInstance()->getActiveScene());
					scene == nullptr ? nullptr : (scene->getInventoryControl() == nullptr ? nullptr : scene->getInventoryControl()->Show());
				});
			}
			else if (resp->Window == NpcWindowResponse::NpcWindow::ChaosMachine)
			{
				_characterState->ClearChaosMachineItems();
				MuGame::ScheduleOnMainThread([&] ()
				{
					auto chaos = ChaosMixControl::getInstance();
					chaos->Show();
    
					auto scene = MuGame::getInstance() == nullptr ? nullptr : dynamic_cast<GameScene*>(MuGame::getInstance()->getActiveScene());
					scene == nullptr ? nullptr : (scene->getInventoryControl() == nullptr ? nullptr : scene->getInventoryControl()->Show());
				});
			}
			else if (resp->Window == NpcWindowResponse::NpcWindow::DevilSquare)
			{
				MuGame::ScheduleOnMainThread([&] ()
				{
					DevilSquareEnterControl::getInstance()->ShowWindow();
				});
			}
			else if (resp->Window == NpcWindowResponse::NpcWindow::BloodCastle)
			{
				MuGame::ScheduleOnMainThread([&] ()
				{
					BloodCastleEnterControl::getInstance()->ShowWindow();
				});
			}

			delete resp;
		}
		catch (const std::runtime_error &ex)
		{
			_logger->LogError(ex, L"Error parsing NpcWindowResponse packet.");
		}
		return Task::CompletedTask;
	}

	Task *ShopHandler::HandleStoreItemListAsync(Memory<unsigned char> *packet)
	{
		try
		{
			auto span = packet->Span;
			if (span->Length < 7)
			{
				_logger->LogWarning(L"StoreItemList packet too short: {Length}", packet->Length);
				return Task::CompletedTask;
			}

			auto list = new StoreItemList(packet);
			unsigned char count = list->ItemCount;
			int offset = 6;

			// Determine item data size by protocol version (matches inventory parsing)
	//C# TO C++ CONVERTER TODO TASK: 'switch expressions' are not converted by C# to C++ Converter:
	//				int dataSize = _targetVersion switch
	//				{
	//					TargetProtocolVersion.Season6 => 12,
	//					TargetProtocolVersion.Version097 => 11,
	//					TargetProtocolVersion.Version075 => 7,
	//					_ => 12
	//				};

			_logger->LogInformation(L"StoreItemList received: Type={Type}, Count={Count}, DataSize={Size}", list->Type, count, dataSize);

			bool toChaosMachine = _lastWindow == NpcWindowResponse::NpcWindow::ChaosMachine || list->Type == StoreItemList::ItemWindow::ChaosMachine;
			bool toVault = !toChaosMachine && _lastWindow == NpcWindowResponse::NpcWindow::VaultStorage;

			if (toChaosMachine)
			{
				_characterState->ClearChaosMachineItems();
			}
			else if (toVault)
			{
				_characterState->ClearVaultItems();
			}
			else
			{
				_characterState->ClearShopItems();
			}

			int parsedItems = 0;

			if (_targetVersion >= TargetProtocolVersion::Season6)
			{
				int pos = offset;
				int remaining = std::max(0, span->Length - offset);
				bool fixedLength = count > 0 && remaining == count * (1 + 12);

				for (int i = 0; i < count; i++)
				{
					if (pos + 1 > span->Length)
					{
						_logger->LogWarning(L"StoreItemList too short while reading slot at item {Index}.", i);
						break;
					}

					unsigned char slot = span[pos];
					pos += 1;

					ReadOnlySpan<unsigned char> *itemSpan = span->Slice(pos);
					int length = 12;

					if (!fixedLength)
					{
						if (!ItemDataParser::TryGetExtendedItemLength(itemSpan, length) || pos + length > span->Length)
						{
							// Backward compatibility with classic fixed-length store items.
							if (pos + 12 <= span->Length)
							{
								length = 12;
								_logger->LogDebug(L"StoreItemList item {Index}: extended length parse failed, falling back to 12-byte item data.", i);
							}
							else
							{
								_logger->LogWarning(L"StoreItemList item {Index} has invalid data length.", i);
								break;
							}
						}
					}

					if (pos + length > span->Length)
					{
						_logger->LogWarning(L"StoreItemList too short while reading item {Index} data.", i);
						break;
					}


//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
