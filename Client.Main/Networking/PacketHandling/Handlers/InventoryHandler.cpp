//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "InventoryHandler.h"
#include "../../NetworkManager.h"
#include "../../../MuGame.h"

using namespace Microsoft::Extensions::Logging;
using namespace MUnique::OpenMU::Network::Packets::ServerToClient;
using namespace Client::Main::Core::Utilities;
using namespace Client::Main::Core::Client;
using namespace Client::Main::Controllers;
using namespace Client::Main::Controls::UI;
using namespace Client::Main::Models;
using namespace Client::Main::Controls;
using namespace Client::Main::Controls::UI::Game;
using namespace Client::Main::Objects;
using namespace MUnique::OpenMU::Network::Packets;

namespace Client::Main::Networking::PacketHandling::Handlers
{

	InventoryHandler::InventoryHandler(ILoggerFactory *loggerFactory, CharacterState *characterState, NetworkManager *networkManager, TargetProtocolVersion targetVersion) : _logger(loggerFactory->CreateLogger<InventoryHandler*>()), _characterState(characterState), _networkManager(networkManager), _targetVersion(targetVersion)
	{
	}

	Task *InventoryHandler::HandleCharacterInventoryAsync(Memory<unsigned char> *packet)
	{
		try
		{
			UpdateInventoryFromPacket(packet->Span);
		}
		catch (const std::runtime_error &ex)
		{
			_logger->LogError(ex, L"Error processing CharacterInventory packet.");
		}
		return Task::CompletedTask;
	}

	Task *InventoryHandler::HandleInventoryMoneyUpdateAsync(Memory<unsigned char> *packet)
	{
		try
		{
			if (packet->Length < InventoryMoneyUpdate->Length)
			{
				_logger->LogWarning(L"InventoryMoneyUpdate packet too short: {Length}", packet->Length);
				return Task::CompletedTask;
			}
			auto moneyUpdate = new InventoryMoneyUpdate(packet);
			_logger->LogInformation(L"Inventory Zen Updated: {Amount}", moneyUpdate->Money);
			_characterState->UpdateInventoryZen(moneyUpdate->Money);

			delete moneyUpdate;
		}
		catch (const std::runtime_error &ex)
		{
			_logger->LogError(ex, L"Error parsing InventoryMoneyUpdate packet.");
		}
		return Task::CompletedTask;
	}

	Task *InventoryHandler::HandleVaultMoneyUpdateAsync(Memory<unsigned char> *packet)
	{
		try
		{
			if (packet->Length < VaultMoneyUpdate->Length)
			{
				_logger->LogWarning(L"VaultMoneyUpdate packet too short: {Length}", packet->Length);
				return Task::CompletedTask;
			}

			auto update = new VaultMoneyUpdate(packet);
			_logger->LogInformation(L"VaultMoneyUpdate: Success={Success}, Vault={Vault}, Inventory={Inventory}", update->Success, update->VaultMoney, update->InventoryMoney);

			_characterState->UpdateInventoryZen(update->InventoryMoney);

			MuGame::ScheduleOnMainThread([&] ()
			{
				VaultControl::getInstance()->SetVaultZen(update->VaultMoney);
    
				if (!update->Success)
				{
					RequestDialog::ShowInfo(L"Vault money transfer failed.");
				}
			});

			delete update;
		}
		catch (const std::runtime_error &ex)
		{
			_logger->LogError(ex, L"Error parsing VaultMoneyUpdate packet.");
		}

		return Task::CompletedTask;
	}

	Task *InventoryHandler::HandleItemAddedToInventoryAsync(Memory<unsigned char> *packet)
	{
		if (_targetVersion >= TargetProtocolVersion::Season6)
		{
			// Season 6 extended client uses 0x22 without subcodes (slot is in header value).
			return Task::CompletedTask;
		}

		unsigned char headerType = packet->Span[0];
		try
		{
			int minLength = (headerType == 0xC1 || headerType == 0xC3) ? 4 : 5;
			if (packet->Length < minLength + 1)
			{
				_logger->LogWarning(L"ItemAddedToInventory packet too short: {Length}", packet->Length);
				return Task::CompletedTask;
			}

			auto itemAdded = new ItemAddedToInventory(packet);
			auto data = itemAdded->ItemData;
			if (data->Length == 0)
			{
				_logger->LogWarning(L"ItemAddedToInventory contains no data.");

				delete itemAdded;
				return Task::CompletedTask;
			}

			_characterState->AddOrUpdateInventoryItem(itemAdded->InventorySlot, data->ToArray());
			std::wstring tempVar = ItemDatabase.GetItemName(data);
			std::wstring itemName = (tempVar != nullptr) ? tempVar : L"Unknown Item";
			_logger->LogInformation(L"Picked up '{ItemName}' into slot {Slot}.", itemName, itemAdded->InventorySlot);
			SoundController::getInstance()->PlayBuffer(L"Sound/pGetItem.wav");

			delete itemAdded;
		}
		catch (const std::runtime_error &ex)
		{
			_logger->LogError(ex, L"Error processing ItemAddedToInventory packet.");
		}
		return Task::CompletedTask;
	}

	Task *InventoryHandler::HandleItemPickupFailedAsync(Memory<unsigned char> *packet)
	{
		try
		{
			if (packet->Length < 4) // Header + value/result byte
			{
				_logger->LogWarning(L"ItemPickupFailed-like packet (0x22) too short: {Length}", packet->Length);
				_characterState->ClearPendingPickedItem(); // Clean up just in case
				ResetPendingPickupObject();
				return Task::CompletedTask;
			}

			if (_targetVersion >= TargetProtocolVersion::Season6)
			{
				unsigned char value = packet->Span[3];
				constexpr unsigned char NotGetItem = 0xFF;
				constexpr unsigned char GetItemZen = 0xFE;
				constexpr unsigned char GetItemStacked = 0xFD;

				if (value == NotGetItem)
				{
					_logger->LogInformation(L"Item pick-up failed (0x22 value=0xFF).");
					ShowPickupChatMessage(L"Item pick-up failed.");
					_characterState->ClearPendingPickedItem();
					ResetPendingPickupObject();
					return Task::CompletedTask;
				}

				if (value == GetItemZen)
				{
					if (packet->Length >= InventoryMoneyUpdate->Length)
					{
						auto moneyUpdate = new InventoryMoneyUpdate(packet);
						_characterState->UpdateInventoryZen(moneyUpdate->Money);
						ShowPickupChatMessage(std::wstring::Format(L"Picked up Zen. Total: {0:N0}", moneyUpdate->Money));

						delete moneyUpdate;
					}
					else
					{
						_logger->LogWarning(L"InventoryMoneyUpdate (0x22 value=0xFE) packet too short: {Length}", packet->Length);
					}

					_characterState->ClearPendingPickedItem();
					ResetPendingPickupObject();

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
