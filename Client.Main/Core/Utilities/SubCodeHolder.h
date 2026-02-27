#pragma once

#include <unordered_set>
#include <algorithm>

using namespace MUnique::OpenMU::Network::Packets::ConnectServer;
using namespace MUnique::OpenMU::Network::Packets::ServerToClient;

namespace Client::Main::Core::Utilities
{
	/// <summary>
	///  Static class holding a set of Game Server packet codes that are known to utilize sub-codes.
	///  This is crucial for the PacketRouter to correctly identify packet handlers, as packets with sub-codes require both main and sub-code for routing.
	/// </summary>
	class SubCodeHolder final
	{
		/// <summary>
		///  HashSet containing the main codes of Game Server packets that have sub-codes.
		///  Initialized with codes from ServerToClientPackets.cs in MUnique.OpenMU.Network and additional codes identified to use sub-codes.
		/// </summary>
	private:
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private static readonly HashSet<byte> CodesWithSubCode = new HashSet<byte> { LoginResponse.Code, CharacterList.Code, TradeMoneySetResponse.Code, PlayerShopSetItemPriceResponse.Code, CurrentHealthAndShield.Code, CurrentManaAndAbility.Code, LegacyQuestMonsterKillInfo.Code, DuelStartResult.Code, ChaosCastleEnterResult.Code, IllusionTempleEnterResult.Code, QuestEventResponse.Code, OpenNpcDialog.Code, CharacterClassCreationUnlock.Code, MasterCharacterLevelUpdate.Code, MasterSkillLevelUpdate.Code, MasterSkillList.Code, MapChanged.Code, 0x22, 0xC1, 0xC8, 0xCA, 0xCB, 0xD0, 0xD1, 0xD2, 0xE1, 0xE2, 0xE5, 0xE6, 0xEB, 0xF7, 0xF8, 0xBD};
		static std::unordered_set<unsigned char> CodesWithSubCode;

		/// <summary>
		///  Checks if a given Game Server packet code is known to have a sub-code.
		/// </summary>
		/// <param name="code">The main packet code to check.</param>
		/// <returns><c>true</c> if the packet code is in the list of codes with sub-codes; otherwise, <c>false</c>.</returns>
	public:
		static bool ContainsSubCode(unsigned char code);
	};

	/// <summary>
	///  Static class holding a set of Connect Server packet codes that are known to utilize sub-codes.
	///  Similar to <see cref="SubCodeHolder"/> but specifically for Connect Server packets.
	/// </summary>
	class ConnectServerSubCodeHolder final
	{
		/// <summary>
		///  HashSet containing the main codes of Connect Server packets that have sub-codes.
		///  Initialized with codes from ConnectServerPackets.cs in MUnique.OpenMU.Network.
		/// </summary>
	private:
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private static readonly HashSet<byte> CodesWithSubCode = new HashSet<byte> { Hello.Code, ConnectionInfoRequest.Code, ServerListRequest.Code, ClientNeedsPatch.Code};
		static std::unordered_set<unsigned char> CodesWithSubCode;

		/// <summary>
		///  Checks if a given Connect Server packet code is known to have a sub-code.
		/// </summary>
		/// <param name="code">The main packet code to check.</param>
		/// <returns><c>true</c> if the packet code is in the list of Connect Server codes with sub-codes; otherwise, <c>false</c>.</returns>
	public:
		static bool ContainsSubCode(unsigned char code);
	};
}
