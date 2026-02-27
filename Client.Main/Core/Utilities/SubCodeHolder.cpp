#include "SubCodeHolder.h"

using namespace MUnique::OpenMU::Network::Packets::ConnectServer;
using namespace MUnique::OpenMU::Network::Packets::ServerToClient;

namespace Client::Main::Core::Utilities
{

std::unordered_set<unsigned char> SubCodeHolder::CodesWithSubCode = {LoginResponse::Code, CharacterList::Code, TradeMoneySetResponse::Code, PlayerShopSetItemPriceResponse::Code, CurrentHealthAndShield::Code, CurrentManaAndAbility::Code, LegacyQuestMonsterKillInfo::Code, DuelStartResult::Code, ChaosCastleEnterResult::Code, IllusionTempleEnterResult::Code, QuestEventResponse::Code, OpenNpcDialog::Code, CharacterClassCreationUnlock::Code, MasterCharacterLevelUpdate::Code, MasterSkillLevelUpdate::Code, MasterSkillList::Code, MapChanged::Code, 0x22, 0xC1, 0xC8, 0xCA, 0xCB, 0xD0, 0xD1, 0xD2, 0xE1, 0xE2, 0xE5, 0xE6, 0xEB, 0xF7, 0xF8, 0xBD};

	bool SubCodeHolder::ContainsSubCode(unsigned char code)
	{
		return std::find(CodesWithSubCode.begin(), CodesWithSubCode.end(), code) != CodesWithSubCode.end();
	}

std::unordered_set<unsigned char> ConnectServerSubCodeHolder::CodesWithSubCode = {Hello::Code, ConnectionInfoRequest::Code, ServerListRequest::Code, ClientNeedsPatch::Code};

	bool ConnectServerSubCodeHolder::ContainsSubCode(unsigned char code)
	{
		return std::find(CodesWithSubCode.begin(), CodesWithSubCode.end(), code) != CodesWithSubCode.end();
	}
}
