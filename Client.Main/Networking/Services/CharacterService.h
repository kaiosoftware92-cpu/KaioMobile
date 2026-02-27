#pragma once

#include <string>
#include <vector>
#include <stdexcept>

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Networking { class ConnectionManager; }

using namespace Microsoft::Extensions::Logging;
using namespace MUnique::OpenMU::Network;
using namespace Client::Main::Networking::PacketHandling;
using namespace MUnique::OpenMU::Network::Packets::ClientToServer;
using namespace MUnique::OpenMU::Network::Packets;
using namespace Client::Main::Core::Client;

namespace Client::Main::Networking::Services
{
	/// <summary>
	/// Manages sending character‐related packets to the game server,
	/// including character list requests, character selection, movement, and animations.
	/// </summary>
	class CharacterService
	{
	private:
		std::wstring LastDeletedCharacterName;

		ConnectionManager *const _connectionManager;
		ILogger<CharacterService*> *const _logger;

		/// <summary>
		/// Tracks the last character name that was requested for deletion.
		/// Used to update the cached character list after successful deletion.
		/// </summary>
	public:
		virtual ~CharacterService()
		{
			delete _connectionManager;
			delete _logger;
		}

		std::wstring getLastDeletedCharacterName() const;
		void setLastDeletedCharacterName(const std::wstring &value);

		CharacterService(ConnectionManager *connectionManager, ILogger<CharacterService*> *logger);

		/// <summary>
		/// Sends a request to drop an item from inventory onto the ground at the specified tile.
		/// </summary>
		/// <param name="tileX">Target tile X.</param>
		/// <param name="tileY">Target tile Y.</param>
		/// <param name="inventorySlot">Inventory slot index (including server offset, e.g. 12 + y*8 + x).</param>
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task SendDropItemRequestAsync(byte tileX, byte tileY, byte inventorySlot)
		Task *SendDropItemRequestAsync(unsigned char tileX, unsigned char tileY, unsigned char inventorySlot);

		/// <summary>
		/// Requests the list of characters for the current account.
		/// </summary>
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task RequestCharacterListAsync()
		Task *RequestCharacterListAsync();

		/// <summary>
		/// Sends a request to create a new character.
		/// </summary>
		/// <param name="characterName">The name of the new character.</param>
		/// <param name="characterClass">The class of the new character.</param>
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task SendCreateCharacterRequestAsync(string characterName, CharacterClassNumber characterClass)
		Task *SendCreateCharacterRequestAsync(const std::wstring &characterName, CharacterClassNumber *characterClass);

		/// <summary>
		/// Sends a request to delete a character.
		/// </summary>
		/// <param name="characterName">The name of the character to delete.</param>
		/// <param name="securityCode">The security code (default empty string for no security).</param>
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task SendDeleteCharacterRequestAsync(string characterName, string securityCode = "")
		Task *SendDeleteCharacterRequestAsync(const std::wstring &characterName, const std::wstring &securityCode = L"");

		/// <summary>
		/// Sends a party invite to another player.
		/// </summary>
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task SendPartyInviteAsync(ushort targetPlayerId)
		Task *SendPartyInviteAsync(unsigned short targetPlayerId);

		/// <summary>
		/// Sends a response to a party invitation.
		/// </summary>
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task SendPartyResponseAsync(bool accepted, ushort requesterId)
		Task *SendPartyResponseAsync(bool accepted, unsigned short requesterId);

		/// <summary>
		/// Sends a request to kick a player from party (or leave party yourself).
		/// </summary>
		/// <param name="playerIndex">Index of player to kick (or your own index to leave party)</param>
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task SendPartyKickRequestAsync(byte playerIndex)
		Task *SendPartyKickRequestAsync(unsigned char playerIndex);

		/// <summary>
		/// Sends a request for the current party list.
		/// </summary>
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task RequestPartyListAsync()
		Task *RequestPartyListAsync();

		/// <summary>
		/// Sends a response to a guild join invitation.
		/// </summary>
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task SendGuildJoinResponseAsync(bool accepted, ushort requesterId)
		Task *SendGuildJoinResponseAsync(bool accepted, unsigned short requesterId);

		/// <summary>
		/// Sends a response to a trade request.
		/// </summary>
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task SendTradeResponseAsync(bool accepted)
		Task *SendTradeResponseAsync(bool accepted);

		/// <summary>
		/// Sends a trade request to another player.
		/// </summary>
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task SendTradeRequestAsync(ushort targetPlayerId)
		Task *SendTradeRequestAsync(unsigned short targetPlayerId);

		/// <summary>
		/// Sends a duel start request to another player.
		/// </summary>
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task SendDuelStartRequestAsync(ushort targetPlayerId, string targetPlayerName)
		Task *SendDuelStartRequestAsync(unsigned short targetPlayerId, const std::wstring &targetPlayerName);

		/// <summary>
		/// Sends a guild join request to the specified guild master (target player).
		/// </summary>
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task SendGuildJoinRequestAsync(ushort guildMasterPlayerId)
		Task *SendGuildJoinRequestAsync(unsigned short guildMasterPlayerId);

		/// <summary>
		/// Requests the item list of another player's personal store.
		/// </summary>
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task SendPlayerStoreListRequestAsync(ushort targetPlayerId, string targetPlayerName)
		Task *SendPlayerStoreListRequestAsync(unsigned short targetPlayerId, const std::wstring &targetPlayerName);

		/// <summary>
		/// Sets the money amount in the trade.
		/// </summary>
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task SendTradeMoneyAsync(uint amount)
		Task *SendTradeMoneyAsync(unsigned int amount);

		/// <summary>
		/// Toggles the trade confirmation button (check/uncheck).
		/// </summary>
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task SendTradeButtonAsync(bool pressed)
		Task *SendTradeButtonAsync(bool pressed);

		/// <summary>
		/// Cancels the active trade.
		/// </summary>
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task SendTradeCancelAsync()
		Task *SendTradeCancelAsync();

		/// <summary>
		/// Sends a response to a duel request.
		/// </summary>
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task SendDuelResponseAsync(bool accepted, ushort requesterId, string requesterName)
		Task *SendDuelResponseAsync(bool accepted, unsigned short requesterId, const std::wstring &requesterName);

		/// <summary>
		/// Sends a request to stop the currently running duel.
		/// </summary>
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task SendDuelStopRequestAsync()
		Task *SendDuelStopRequestAsync();

		/// <summary>
		/// Sends a request to join a duel channel as spectator.
		/// </summary>
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task SendDuelChannelJoinRequestAsync(byte channelId)
		Task *SendDuelChannelJoinRequestAsync(unsigned char channelId);

		/// <summary>
		/// Sends a request to quit the duel channel spectator mode.
		/// </summary>
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task SendDuelChannelQuitRequestAsync()
		Task *SendDuelChannelQuitRequestAsync();

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task SendWarpCommandRequestAsync(ushort warpInfoIndex, uint commandKey = 0)
		Task *SendWarpCommandRequestAsync(unsigned short warpInfoIndex, unsigned int commandKey = 0);

		/// <summary>
		/// Sends a logout request instructing the server how to transition the client out of the current game session.
		/// </summary>
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task SendLogoutRequestAsync(LogOutType type)
		Task *SendLogoutRequestAsync(LogOutType *type);

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task SendClientReadyAfterMapChangeAsync()
		Task *SendClientReadyAfterMapChangeAsync();

		/// <summary>
		/// Selects the specified character on the game server.
		/// </summary>
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task SelectCharacterAsync(string characterName)
		Task *SelectCharacterAsync(const std::wstring &characterName);

		/// <summary>
		/// Sends an instant move (teleport) request to the given coordinates.
		/// </summary>
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task SendInstantMoveRequestAsync(byte x, byte y)
		Task *SendInstantMoveRequestAsync(unsigned char x, unsigned char y);

		/// <summary>
		/// Sends an animation request with the specified rotation and animation number.
		/// </summary>
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task SendAnimationRequestAsync(byte rotation, byte animationNumber)
		Task *SendAnimationRequestAsync(unsigned char rotation, unsigned char animationNumber);

		/// <summary>
		/// Sends a walk request along a path of direction steps.
		/// </summary>
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task SendWalkRequestAsync(byte startX, byte startY, byte[] path)
		Task *SendWalkRequestAsync(unsigned char startX, unsigned char startY, std::vector<unsigned char> &path);

		/// <summary>
		/// Sends a hit request packet to the server.
		/// </summary>
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task SendHitRequestAsync(ushort targetId, byte attackAnimation, byte lookingDirection)
		Task *SendHitRequestAsync(unsigned short targetId, unsigned char attackAnimation, unsigned char lookingDirection);

		/// <summary>
		/// Sends a skill usage request packet to the server.
		/// </summary>
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task SendSkillRequestAsync(ushort skillId, ushort targetId)
		Task *SendSkillRequestAsync(unsigned short skillId, unsigned short targetId);

		/// <summary>
		/// Sends a consume item request packet to the server (potions, jewels, etc.).
		/// </summary>
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task SendConsumeItemRequestAsync(byte itemSlot, byte targetSlot = 0)
		Task *SendConsumeItemRequestAsync(unsigned char itemSlot, unsigned char targetSlot = 0);

		/// <summary>
		/// Sends an area skill usage request packet to the server (buffs, area attacks, etc.).
		/// </summary>
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task SendAreaSkillRequestAsync(ushort skillId, byte targetX, byte targetY, byte rotation, ushort extraTargetId = 0, byte animationCounter = 0)
		Task *SendAreaSkillRequestAsync(unsigned short skillId, unsigned char targetX, unsigned char targetY, unsigned char rotation, unsigned short extraTargetId = 0, unsigned char animationCounter = 0);

		/// <summary>
		/// Sends an area skill hit packet (damage application) to the server (Season 6+: C3 DB).
		/// </summary>
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task SendAreaSkillHitAsync(ushort skillId, byte targetX, byte targetY, byte hitCounter, IReadOnlyList<ushort> targetIds, byte animationCounter)
		Task *SendAreaSkillHitAsync(unsigned short skillId, unsigned char targetX, unsigned char targetY, unsigned char hitCounter, IReadOnlyList<unsigned short> *targetIds, unsigned char animationCounter);

		/// <summary>
		/// Sends a request to increase a specific character stat attribute.
		/// </summary>
		/// <param name="attribute">The attribute to be increased.</param>
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task SendIncreaseCharacterStatPointRequestAsync(CharacterStatAttribute attribute)
		Task *SendIncreaseCharacterStatPointRequestAsync(CharacterStatAttribute *attribute);

		/// <summary>
		/// Sends a request to pick up a dropped item or money by its network ID.
		/// </summary>
		/// <returns>True if the request was sent successfully, false otherwise.</returns>
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task<bool> SendPickupItemRequestAsync(ushort itemId, TargetProtocolVersion version)
		Task<bool> *SendPickupItemRequestAsync(unsigned short itemId, TargetProtocolVersion version);

		/// <summary>
		/// Sends a talk-to-NPC request to the server for the specified NPC network id (masked).
		/// </summary>
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task SendTalkToNpcRequestAsync(ushort npcNetworkId)
		Task *SendTalkToNpcRequestAsync(unsigned short npcNetworkId);

		/// <summary>
		/// Sends a request to enter Devil Square (Charon NPC).
		/// </summary>
		/// <param name="squareLevel">Devil Square level index (0-based).</param>
		/// <param name="ticketInventoryIndex">Inventory slot index of the Devil's Invitation (includes offset 12), or 0xFF.</param>
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task SendDevilSquareEnterRequestAsync(byte squareLevel, byte ticketInventoryIndex)
		Task *SendDevilSquareEnterRequestAsync(unsigned char squareLevel, unsigned char ticketInventoryIndex);

		/// <summary>
		/// Sends a request to enter Blood Castle.
		/// </summary>
		/// <param name="castleLevel">Blood Castle level (1-8).</param>
		/// <param name="ticketInventoryIndex">Inventory slot index of the Blood Bone or Scroll of Archangel (includes offset 12), or 0xFF.</param>
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task SendBloodCastleEnterRequestAsync(byte castleLevel, byte ticketInventoryIndex)
		Task *SendBloodCastleEnterRequestAsync(unsigned char castleLevel, unsigned char ticketInventoryIndex);

		/// <summary>
		/// Requests the legacy quest state list (C1 A0). In the original client this is sent after entering the game world.
		/// </summary>
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task RequestLegacyQuestStateListAsync()
		Task *RequestLegacyQuestStateListAsync();

		/// <summary>
		/// Sends a legacy quest progress request (C1 A2). SourceMain5.2 sends NewState=1 for progression.
		/// </summary>
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task SendLegacyQuestProceedRequestAsync(byte questNumber)
		Task *SendLegacyQuestProceedRequestAsync(unsigned char questNumber);

		/// <summary>
		/// Sends EnterOnWerewolfRequest (C1 D0 07) to enter Barracks of Balgass during 3rd class quest.
		/// </summary>
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task SendEnterOnWerewolfRequestAsync()
		Task *SendEnterOnWerewolfRequestAsync();

		/// <summary>
		/// Sends EnterOnGatekeeperRequest (C1 D0 08) to enter Balgass Refuge during 3rd class quest.
		/// </summary>
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task SendEnterOnGatekeeperRequestAsync()
		Task *SendEnterOnGatekeeperRequestAsync();

		/// <summary>
		/// Sends a close-NPC dialog request to the server.
		/// </summary>
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task SendCloseNpcRequestAsync()
		Task *SendCloseNpcRequestAsync();

		/// <summary>
		/// Sends a chaos machine mix request (C1 86) with a mix type id.
		/// </summary>
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task SendChaosMachineMixRequestAsync(int mixType, byte socketSlot)
		Task *SendChaosMachineMixRequestAsync(int mixType, unsigned char socketSlot);

		/// <summary>
		/// Sends CraftingDialogCloseRequest (C1 87) to notify server that the crafting dialog was closed.
		/// </summary>
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task SendCraftingDialogCloseRequestAsync()
		Task *SendCraftingDialogCloseRequestAsync();

		/// <summary>
		/// Requests to move money between inventory and vault storage.
		/// </summary>
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task SendVaultMoveMoneyAsync(VaultMoveMoneyRequest.VaultMoneyMoveDirection direction, uint amount)
		Task *SendVaultMoveMoneyAsync(VaultMoveMoneyRequest::VaultMoneyMoveDirection *direction, unsigned int amount);

		/// <summary>
		/// Sends a buy request for the given NPC shop slot.
		/// </summary>
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task SendBuyItemFromNpcRequestAsync(byte shopSlot)
		Task *SendBuyItemFromNpcRequestAsync(unsigned char shopSlot);

		/// <summary>
		/// Sends a request to sell an item from the inventory to the currently opened NPC merchant.
		/// </summary>
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task SendSellItemToNpcRequestAsync(byte inventorySlot)
		Task *SendSellItemToNpcRequestAsync(unsigned char inventorySlot);

		/// <summary>
		/// Sends an inventory item move request (drag and drop inside inventory) using the proper packet format for the protocol version.
		/// </summary>
		/// <param name="fromSlot">Source slot index (including server offset).</param>
		/// <param name="toSlot">Destination slot index (including server offset).</param>
		/// <param name="version">Target protocol version.</param>
		/// <param name="itemData">Raw item data for Season6 (12 bytes expected). Optional for other versions.</param>
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task SendItemMoveRequestAsync(byte fromSlot, byte toSlot, TargetProtocolVersion version, byte[] itemData)
		Task *SendItemMoveRequestAsync(unsigned char fromSlot, unsigned char toSlot, TargetProtocolVersion version, std::vector<unsigned char> &itemData);

		/// <summary>
		/// Sends an item move between arbitrary storages (for example, Inventory ↔ Vault or Vault ↔ Vault).
		/// </summary>
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task SendStorageItemMoveAsync(ItemStorageKind fromStorage, byte fromSlot, ItemStorageKind toStorage, byte toSlot, TargetProtocolVersion version, byte[] itemData)
		Task *SendStorageItemMoveAsync(ItemStorageKind *fromStorage, unsigned char fromSlot, ItemStorageKind *toStorage, unsigned char toSlot, TargetProtocolVersion version, std::vector<unsigned char> &itemData);

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task SendEnterGateRequestAsync(ushort gateId, byte teleportTargetX = 0, byte teleportTargetY = 0)
		Task *SendEnterGateRequestAsync(unsigned short gateId, unsigned char teleportTargetX = 0, unsigned char teleportTargetY = 0);

		/// <summary>
		/// Sends a request to an NPC to receive a buff.
		/// Must be called after opening NPC dialog with SendTalkToNpcRequestAsync.
		/// </summary>
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task SendNpcBuffRequestAsync()
		Task *SendNpcBuffRequestAsync();

		/// <summary>
		/// Sends a complete sequence to get buff from Elf Soldier NPC:
		/// 1. Opens dialog with NPC (TalkToNpcRequest)
		/// 2. Requests buff (NpcBuffRequest)
		/// </summary>
		/// <param name="npcId">The network ID of the Elf Soldier NPC.</param>
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task SendElfSoldierBuffSequenceAsync(ushort npcId)
		Task *SendElfSoldierBuffSequenceAsync(unsigned short npcId);

		/// <summary>
		/// Sends a repair item request to the server (C1 34).
		/// </summary>
		/// <param name="inventorySlot">The inventory slot of the item to repair. Use 0xFF for "repair all".</param>
		/// <param name="isSelfRepair">True if repairing from inventory (costs 2.5x more), false if using NPC shop.</param>
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task SendRepairItemRequestAsync(byte inventorySlot, bool isSelfRepair)
		Task *SendRepairItemRequestAsync(unsigned char inventorySlot, bool isSelfRepair);
	};
}
