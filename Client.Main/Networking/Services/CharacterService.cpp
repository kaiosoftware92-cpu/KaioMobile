//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "CharacterService.h"
#include "../ConnectionManager.h"

using namespace Microsoft::Extensions::Logging;
using namespace MUnique::OpenMU::Network;
using namespace Client::Main::Networking::PacketHandling;
using namespace MUnique::OpenMU::Network::Packets::ClientToServer;
using namespace MUnique::OpenMU::Network::Packets;
using namespace Client::Main::Core::Client;

namespace Client::Main::Networking::Services
{

	std::wstring CharacterService::getLastDeletedCharacterName() const
	{
		return LastDeletedCharacterName;
	}

	void CharacterService::setLastDeletedCharacterName(const std::wstring &value)
	{
		LastDeletedCharacterName = value;
	}

	CharacterService::CharacterService(ConnectionManager *connectionManager, ILogger<CharacterService*> *logger) : _connectionManager(connectionManager), _logger(logger)
	{
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task SendDropItemRequestAsync(byte tileX, byte tileY, byte inventorySlot)
	Task *CharacterService::SendDropItemRequestAsync(unsigned char tileX, unsigned char tileY, unsigned char inventorySlot)
	{
		if (!_connectionManager->getIsConnected())
		{
			_logger->LogError(L"Not connected - cannot send drop item request.");
			return;
		}

		_logger->LogInformation(L"Sending drop item request: Slot={Slot}, Pos=({X},{Y})...", inventorySlot, tileX, tileY);
		try
		{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
			await _connectionManager->getConnection()->SendAsync([&] ()
			{
				PacketBuilder::BuildDropItemRequestPacket(_connectionManager->getConnection()->Output, tileX, tileY, inventorySlot);
			});
			_logger->LogInformation(L"Drop item request sent: Slot={Slot}, Pos=({X},{Y}).", inventorySlot, tileX, tileY);
		}
		catch (const std::runtime_error &ex)
		{
			_logger->LogError(ex, L"Error sending drop item request for slot {Slot} at ({X},{Y}).", inventorySlot, tileX, tileY);
		}
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task RequestCharacterListAsync()
	Task *CharacterService::RequestCharacterListAsync()
	{
		if (!_connectionManager->getIsConnected())
		{
			_logger->LogError(L"Not connected — cannot request character list.");
			return;
		}

		_logger->LogInformation(L"Sending character list request...");
		try
		{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
			await _connectionManager->getConnection()->SendAsync([&] ()
			{
				PacketBuilder::BuildRequestCharacterListPacket(_connectionManager->getConnection()->Output);
			});
			_logger->LogInformation(L"Character list request sent.");
		}
		catch (const std::runtime_error &ex)
		{
			_logger->LogError(ex, L"Error sending character list request.");
		}
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task SendCreateCharacterRequestAsync(string characterName, CharacterClassNumber characterClass)
	Task *CharacterService::SendCreateCharacterRequestAsync(const std::wstring &characterName, CharacterClassNumber *characterClass)
	{
		if (!_connectionManager->getIsConnected())
		{
			_logger->LogError(L"Not connected — cannot create character.");
			return;
		}

		_logger->LogInformation(L"Sending create character request: Name={Name}, Class={Class}...", characterName, characterClass);
		try
		{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
			await _connectionManager->getConnection()->SendCreateCharacterAsync(characterName, characterClass);

			_logger->LogInformation(L"Create character request sent: Name={Name}, Class={Class}.", characterName, characterClass);
		}
		catch (const std::runtime_error &ex)
		{
			_logger->LogError(ex, L"Error sending create character request for {Name}.", characterName);
		}
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task SendDeleteCharacterRequestAsync(string characterName, string securityCode = "")
	Task *CharacterService::SendDeleteCharacterRequestAsync(const std::wstring &characterName, const std::wstring &securityCode)
	{
		if (!_connectionManager->getIsConnected())
		{
			_logger->LogError(L"Not connected — cannot delete character.");
			return;
		}

		// Track the character name for use in the response handler
		setLastDeletedCharacterName(characterName);

		_logger->LogInformation(L"Sending delete character request: Name={Name}...", characterName);
		try
		{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
			await _connectionManager->getConnection()->SendDeleteCharacterAsync(characterName, securityCode);

			_logger->LogInformation(L"Delete character request sent: Name={Name}.", characterName);
		}
		catch (const std::runtime_error &ex)
		{
			_logger->LogError(ex, L"Error sending delete character request for {Name}.", characterName);
		}
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task SendPartyInviteAsync(ushort targetPlayerId)
	Task *CharacterService::SendPartyInviteAsync(unsigned short targetPlayerId)
	{
		if (!_connectionManager->getIsConnected())
		{
			_logger->LogError(L"Not connected - cannot send party invite.");
			return;
		}

		_logger->LogInformation(L"Sending party invite to player ID {PlayerId}", targetPlayerId);
		try
		{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
			await _connectionManager->getConnection()->SendAsync([&] ()
			{
				auto packet = new PartyInviteRequest(_connectionManager->getConnection()->Output->GetMemory(PartyInviteRequest->Length).Slice(0, PartyInviteRequest->Length));
				packet->TargetPlayerId = targetPlayerId;

			delete packet;
				return PartyInviteRequest->Length;
			});
			_logger->LogInformation(L"Party invite sent to player ID {PlayerId}", targetPlayerId);
		}
		catch (const std::runtime_error &ex)
		{
			_logger->LogError(ex, L"Error sending party invite to player ID {PlayerId}", targetPlayerId);
		}
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task SendPartyResponseAsync(bool accepted, ushort requesterId)
	Task *CharacterService::SendPartyResponseAsync(bool accepted, unsigned short requesterId)
	{
		if (!_connectionManager->getIsConnected())
		{
			_logger->LogError(L"Not connected — cannot respond to party invite.");
			return;
		}

		_logger->LogInformation(L"Sending party response: Accepted={Accepted}, RequesterId={Id}", accepted, requesterId);
		try
		{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
			await _connectionManager->getConnection()->SendAsync([&] ()
			{
				auto packet = new PartyInviteResponse(_connectionManager->getConnection()->Output->GetMemory(PartyInviteResponse->Length).Slice(0, PartyInviteResponse->Length));
				packet->Accepted = accepted;
				packet->RequesterId = requesterId;

			delete packet;
				return PartyInviteResponse->Length;
			});
			_logger->LogInformation(L"Party response sent.");
		}
		catch (const std::runtime_error &ex)
		{
			_logger->LogError(ex, L"Error sending party response.");
		}
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task SendPartyKickRequestAsync(byte playerIndex)
	Task *CharacterService::SendPartyKickRequestAsync(unsigned char playerIndex)
	{
		if (!_connectionManager->getIsConnected())
		{
			_logger->LogError(L"Not connected — cannot send party kick request.");
			return;
		}

		_logger->LogInformation(L"Sending party kick request for player index {PlayerIndex}", playerIndex);
		try
		{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
			await _connectionManager->getConnection()->SendAsync([&] ()
			{
				auto packet = new PartyPlayerKickRequest(_connectionManager->getConnection()->Output->GetMemory(PartyPlayerKickRequest->Length).Slice(0, PartyPlayerKickRequest->Length));
				packet->PlayerIndex = playerIndex;

			delete packet;
				return PartyPlayerKickRequest->Length;
			});

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
