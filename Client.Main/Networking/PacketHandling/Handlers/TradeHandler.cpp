//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "TradeHandler.h"
#include "../../NetworkManager.h"
#include "../../../MuGame.h"

using namespace Microsoft::Extensions::Logging;
using namespace MUnique::OpenMU::Network::Packets::ServerToClient;
using namespace Client::Main::Core::Client;
using namespace Client::Main::Core::Utilities;
using namespace Client::Main::Networking;
using namespace Client::Main::Controls::UI;
using namespace Client::Main::Controls::UI::Game::Inventory;
using namespace Client::Main::Controls::UI::Game::Trade;
using namespace Client::Main::Scenes;

namespace Client::Main::Networking::PacketHandling::Handlers
{

	TradeHandler::TradeHandler(ILoggerFactory *loggerFactory, CharacterState *characterState, NetworkManager *networkManager, TargetProtocolVersion targetVersion) : _logger(loggerFactory->CreateLogger<TradeHandler*>()), _characterState(characterState), _networkManager(networkManager), _targetVersion(targetVersion)
	{
	}

	Task *TradeHandler::HandleTradeRequestAnswerAsync(Memory<unsigned char> *packet)
	{
		try
		{
			auto answer = new TradeRequestAnswer(packet);
			std::wstring partnerName = answer->Name;
			unsigned short partnerLevel = answer->TradePartnerLevel;
			unsigned int guildId = answer->GuildId;
			std::wstring partnerGuild = L""; // TODO: Resolve guild name from GuildId if needed
			bool accepted = answer->Accepted;

			if (!accepted)
			{
				_logger->LogInformation(L"Trade request was declined by {Partner}.", partnerName);
				MuGame::ScheduleOnMainThread([&] ()
				{
					MessageWindow::Show(StringHelper::formatSimple(L"{0} declined your trade request.", partnerName));
				});

				delete answer;
				return Task::CompletedTask;
			}

			_logger->LogInformation(L"Trade request accepted. Opening trade window with {Partner} (Level: {Level})", partnerName, partnerLevel);

			// Partner ID is not in the packet, using 0 as placeholder
			_characterState->StartTrade(0, partnerName, partnerLevel, partnerGuild);

			// Open trade window + inventory on main thread
			MuGame::ScheduleOnMainThread([&] ()
			{
				auto scene = MuGame::getInstance() == nullptr ? nullptr : dynamic_cast<GameScene*>(MuGame::getInstance()->getActiveScene());
				if (scene == nullptr ? nullptr : scene->getTradeControl() != nullptr)
				{
					scene->getTradeControl()->Show();
					scene->getTradeControl()->BringToFront();
				}
    
				// Auto-open inventory as requested
				scene == nullptr ? nullptr : (scene->getInventoryControl() == nullptr ? nullptr : scene->getInventoryControl()->Show());
			});

			delete answer;
		}
		catch (const std::runtime_error &ex)
		{
			_logger->LogError(ex, L"Error parsing TradeRequestAnswer packet.");
		}
		return Task::CompletedTask;
	}

	Task *TradeHandler::HandleTradeItemAddedAsync(Memory<unsigned char> *packet)
	{
		try
		{
			auto itemAdded = new TradeItemAdded(packet);
			unsigned char slot = itemAdded->ToSlot;
			std::vector<unsigned char> itemData = itemAdded->ItemData->ToArray();

			_logger->LogInformation(L"Trade partner added item to slot {Slot}", slot);
			_characterState->AddOrUpdatePartnerTradeItem(slot, itemData);

			delete itemAdded;
		}
		catch (const std::runtime_error &ex)
		{
			_logger->LogError(ex, L"Error parsing TradeItemAdded packet.");
		}
		return Task::CompletedTask;
	}

	Task *TradeHandler::HandleTradeItemRemovedAsync(Memory<unsigned char> *packet)
	{
		try
		{
			auto itemRemoved = new TradeItemRemoved(packet);
			unsigned char slot = itemRemoved->Slot;

			_logger->LogInformation(L"Trade partner removed item from slot {Slot}", slot);
			_characterState->RemovePartnerTradeItem(slot);

			delete itemRemoved;
		}
		catch (const std::runtime_error &ex)
		{
			_logger->LogError(ex, L"Error parsing TradeItemRemoved packet.");
		}
		return Task::CompletedTask;
	}

	Task *TradeHandler::HandleTradeMoneySetResponseAsync(Memory<unsigned char> *packet)
	{
		try
		{
			_logger->LogInformation(L"Trade money set confirmed by server.");
			// No additional action needed, client already updated UI when user set money
		}
		catch (const std::runtime_error &ex)
		{
			_logger->LogError(ex, L"Error parsing TradeMoneySetResponse packet.");
		}
		return Task::CompletedTask;
	}

	Task *TradeHandler::HandleTradeMoneyUpdateAsync(Memory<unsigned char> *packet)
	{
		try
		{
			auto moneyUpdate = new TradeMoneyUpdate(packet);
			unsigned int amount = moneyUpdate->MoneyAmount;

			_logger->LogInformation(L"Trade partner set money to {Amount}", amount);
			_characterState->SetPartnerTradeMoney(amount);

			delete moneyUpdate;
		}
		catch (const std::runtime_error &ex)
		{
			_logger->LogError(ex, L"Error parsing TradeMoneyUpdate packet.");
		}
		return Task::CompletedTask;
	}

	Task *TradeHandler::HandleTradeButtonStateChangedAsync(Memory<unsigned char> *packet)
	{
		try
		{
			auto stateChanged = new TradeButtonStateChanged(packet);
			auto state = stateChanged->State;

			_logger->LogInformation(L"Trade button state changed to {State}", state);
			if (state == TradeButtonStateChanged::TradeButtonState::Red)
			{
				// Matches original client behavior: red state is a temporary warning which resets both accept states.
				_characterState->SetMyTradeButtonState(TradeButtonStateChanged::TradeButtonState::Red);
				_characterState->SetPartnerTradeButtonState(TradeButtonStateChanged::TradeButtonState::Unchecked);
			}
			else
			{
				_characterState->SetPartnerTradeButtonState(state);
			}

			delete stateChanged;
		}
		catch (const std::runtime_error &ex)
		{
			_logger->LogError(ex, L"Error parsing TradeButtonStateChanged packet.");
		}
		return Task::CompletedTask;
	}

	Task *TradeHandler::HandleTradeFinishedAsync(Memory<unsigned char> *packet)
	{
		try
		{
			auto finished = new TradeFinished(packet);
			auto result = finished->Result;

			_logger->LogInformation(L"Trade finished with result: {Result}", result);
			_characterState->EndTrade(result);

			// Show result message on main thread
			MuGame::ScheduleOnMainThread([&] ()
			{
	//C# TO C++ CONVERTER TODO TASK: 'switch expressions' are not converted by C# to C++ Converter:
	//					string message = result switch
	//					{
	//						TradeFinished.TradeResult.Success => "Trade completed successfully!",
	//						TradeFinished.TradeResult.Cancelled => "Trade was cancelled.",
	//						TradeFinished.TradeResult.FailedByFullInventory => "Trade failed: Inventory is full.",
	//						TradeFinished.TradeResult.TimedOut => "Trade timed out.",
	//						TradeFinished.TradeResult.FailedByItemsNotAllowedToTrade => "Trade failed: One or more items cannot be traded.",
	//						_ => "Trade ended."
	//					};
    
				MessageWindow::Show(message);
    
				// Close trade window
				auto scene = MuGame::getInstance() == nullptr ? nullptr : dynamic_cast<GameScene*>(MuGame::getInstance()->getActiveScene());
				scene == nullptr ? nullptr : (scene->getTradeControl() == nullptr ? nullptr : scene->getTradeControl()->Hide());
    
				// Refresh inventory to show new items (if success)

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
