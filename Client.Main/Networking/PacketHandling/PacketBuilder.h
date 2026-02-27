#pragma once

#include <string>
#include <vector>
#include <limits>

using namespace Client::Main::Core::Client;
using namespace MUnique::OpenMU::Network::Packets;
using namespace MUnique::OpenMU::Network::Packets::ClientToServer;
using namespace MUnique::OpenMU::Network::Packets::ConnectServer;

namespace Client::Main::Networking::PacketHandling
{
	/// <summary>
	/// Builds outgoing network packets for game and connect server communication.
	/// </summary>
	class PacketBuilder final
	{
		// ──────────────────────── Game Server Packets ─────────────────────────

		/// <summary>
		/// Builds a login packet using the long-password format.
		/// </summary>
	public:
		static int BuildLoginPacket(IBufferWriter<unsigned char> *writer, const std::wstring &username, const std::wstring &password, std::vector<unsigned char> &clientVersion, std::vector<unsigned char> &clientSerial, std::vector<unsigned char> &xor3Keys);

		/// <summary>
		/// Builds a packet requesting the character list.
		/// </summary>
		static int BuildRequestCharacterListPacket(IBufferWriter<unsigned char> *writer);

		/// <summary>
		/// Builds a packet for sending a public chat message.
		/// </summary>
		static int BuildPublicChatMessagePacket(IBufferWriter<unsigned char> *writer, const std::wstring &characterName, const std::wstring &message);

		/// <summary>
		/// Builds a whisper (private chat) packet.
		/// </summary>
		static int BuildWhisperMessagePacket(IBufferWriter<unsigned char> *writer, const std::wstring &receiverName, const std::wstring &message);

		/// <summary>
		/// Builds a packet to select a character by name.
		/// </summary>
		static int BuildSelectCharacterPacket(IBufferWriter<unsigned char> *writer, const std::wstring &characterName);

		/// <summary>
		/// Builds a logout request packet with the specified logout type.
		/// </summary>
		static int BuildLogoutRequestPacket(IBufferWriter<unsigned char> *writer, LogOutType *type);

		static int BuildClientReadyAfterMapChangePacket(IBufferWriter<unsigned char> *writer);

		/// <summary>
		/// Builds a packet for an instant move (teleport) request.
		/// </summary>
		static int BuildInstantMoveRequestPacket(IBufferWriter<unsigned char> *writer, unsigned char x, unsigned char y);

		/// <summary>
		/// Builds a walk request packet with a sequence of direction steps.
		/// </summary>
		static int BuildWalkRequestPacket(IBufferWriter<unsigned char> *writer, unsigned char startX, unsigned char startY, std::vector<unsigned char> &path);

		/// <summary>
		/// Builds a packet requesting to pick up an item by ID.
		/// </summary>
		static int BuildPickupItemRequestPacket(IBufferWriter<unsigned char> *writer, unsigned short itemId, TargetProtocolVersion version);

		/// <summary>
		/// Builds a packet requesting to drop an inventory item onto the ground at the specified map tile.
		/// </summary>
		/// <param name="writer">The buffer writer.</param>
		/// <param name="tileX">Target tile X on the map.</param>
		/// <param name="tileY">Target tile Y on the map.</param>
		/// <param name="inventorySlot">Inventory slot index (including server offset).</param>
		/// <returns>The length of the built packet.</returns>
		static int BuildDropItemRequestPacket(IBufferWriter<unsigned char> *writer, unsigned char tileX, unsigned char tileY, unsigned char inventorySlot);

		/// <summary>
		/// Builds a packet to request an animation or rotation.
		/// </summary>
		static int BuildAnimationRequestPacket(IBufferWriter<unsigned char> *writer, unsigned char rotation, unsigned char animationNumber);

		/// <summary>
		/// Builds an ItemMoveRequest (with item data), typically for Season 6.
		/// </summary>
		/// <param name="writer">Output writer.</param>
		/// <param name="fromStorage">Source storage kind.</param>
		/// <param name="fromSlot">Source slot.</param>
		/// <param name="itemData">Item raw data (expected length 12 for S6).</param>
		/// <param name="toStorage">Target storage kind.</param>
		/// <param name="toSlot">Target slot.</param>
		/// <returns>Packet length.</returns>
		static int BuildItemMoveRequestPacket(IBufferWriter<unsigned char> *writer, ItemStorageKind *fromStorage, unsigned char fromSlot, ReadOnlySpan<unsigned char> *itemData, ItemStorageKind *toStorage, unsigned char toSlot);

		/// <summary>
		/// Builds a short ItemMoveRequestExtended (storages + slots only).
		/// </summary>
		static int BuildItemMoveRequestExtendedPacket(IBufferWriter<unsigned char> *writer, ItemStorageKind *fromStorage, unsigned char fromSlot, ItemStorageKind *toStorage, unsigned char toSlot);


		/// <summary>
		/// Builds a skill usage request packet using TargetedSkill.
		/// </summary>
		static int BuildSkillRequestPacket(IBufferWriter<unsigned char> *writer, unsigned short skillId, unsigned short targetId);


		/// <summary>
		/// Builds an area skill hit packet (damage application) for Season 6+ (C3 DB).
		/// </summary>
		static int BuildAreaSkillHitPacket(IBufferWriter<unsigned char> *writer, unsigned short skillId, unsigned char targetX, unsigned char targetY, unsigned char hitCounter, IReadOnlyList<unsigned short> *targetIds, unsigned char animationCounter);


		// ──────────────────────────── Helpers ─────────────────────────────

		/// <summary>
		/// Applies XOR-3 encryption to the provided span in place.
		/// </summary>
	private:
		static void EncryptXor3(Span<unsigned char> *data, std::vector<unsigned char> &xor3Keys);
	};
}
