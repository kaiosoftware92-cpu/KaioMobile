//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "CharacterState.h"
#include "../Utilities/ItemDatabase.h"

using namespace Microsoft::Extensions::Logging;
using namespace MUnique::OpenMU::Network::Packets;
using namespace MUnique::OpenMU::Network::Packets::ServerToClient;
using namespace Client::Main::Core::Utilities;

namespace Client::Main::Core::Client
{

	unsigned short SkillEntryState::getSkillId() const
	{
		return SkillId;
	}

	void SkillEntryState::setSkillId(unsigned short value)
	{
		SkillId = value;
	}

	unsigned char SkillEntryState::getSkillLevel() const
	{
		return SkillLevel;
	}

	void SkillEntryState::setSkillLevel(unsigned char value)
	{
		SkillLevel = value;
	}

	std::optional<float> SkillEntryState::getDisplayValue() const
	{
		return DisplayValue;
	}

	void SkillEntryState::setDisplayValue(const std::optional<float> &value)
	{
		DisplayValue = value;
	}

	std::optional<float> SkillEntryState::getNextDisplayValue() const
	{
		return NextDisplayValue;
	}

	void SkillEntryState::setNextDisplayValue(const std::optional<float> &value)
	{
		NextDisplayValue = value;
	}

	unsigned char ActiveBuffState::getEffectId() const
	{
		return EffectId;
	}

	void ActiveBuffState::setEffectId(unsigned char value)
	{
		EffectId = value;
	}

	unsigned short ActiveBuffState::getPlayerIdRaw() const
	{
		return PlayerIdRaw;
	}

	void ActiveBuffState::setPlayerIdRaw(unsigned short value)
	{
		PlayerIdRaw = value;
	}

	unsigned short ActiveBuffState::getPlayerIdMasked() const
	{
		return PlayerIdMasked;
	}

	void ActiveBuffState::setPlayerIdMasked(unsigned short value)
	{
		PlayerIdMasked = value;
	}

	DateTime ActiveBuffState::getActivatedAt() const
	{
		return ActivatedAt;
	}

	void ActiveBuffState::setActivatedAt(DateTime value)
	{
		ActivatedAt = value;
	}

	CharacterState::CharacterState(ILoggerFactory *loggerFactory) : _logger(loggerFactory->CreateLogger<CharacterState*>())
	{
	}

	std::wstring CharacterState::getName() const
	{
		return Name;
	}

	void CharacterState::setName(const std::wstring &value)
	{
		Name = value;
	}

	unsigned short CharacterState::getId() const
	{
		return Id;
	}

	void CharacterState::setId(unsigned short value)
	{
		Id = value;
	}

	bool CharacterState::getIsInGame() const
	{
		return IsInGame;
	}

	void CharacterState::setIsInGame(bool value)
	{
		IsInGame = value;
	}

	CharacterClassNumber *CharacterState::getClass() const
	{
		return Class;
	}

	void CharacterState::setClass(CharacterClassNumber *value)
	{
		Class = value;
	}

	CharacterStatus *CharacterState::getStatus() const
	{
		return Status;
	}

	void CharacterState::setStatus(CharacterStatus *value)
	{
		Status = value;
	}

	CharacterHeroState *CharacterState::getHeroState() const
	{
		return HeroState;
	}

	void CharacterState::setHeroState(CharacterHeroState *value)
	{
		HeroState = value;
	}

	unsigned short CharacterState::getLevel() const
	{
		return Level;
	}

	void CharacterState::setLevel(unsigned short value)
	{
		Level = value;
	}

	unsigned long long CharacterState::getExperience() const
	{
		return Experience;
	}

	void CharacterState::setExperience(unsigned long long value)
	{
		Experience = value;
	}

	unsigned long long CharacterState::getExperienceForNextLevel() const
	{
		return ExperienceForNextLevel;
	}

	void CharacterState::setExperienceForNextLevel(unsigned long long value)
	{
		ExperienceForNextLevel = value;
	}

	unsigned short CharacterState::getLevelUpPoints() const
	{
		return LevelUpPoints;
	}

	void CharacterState::setLevelUpPoints(unsigned short value)
	{
		LevelUpPoints = value;
	}

	unsigned short CharacterState::getMasterLevel() const
	{
		return MasterLevel;
	}

	void CharacterState::setMasterLevel(unsigned short value)
	{
		MasterLevel = value;
	}

	unsigned long long CharacterState::getMasterExperience() const
	{
		return MasterExperience;
	}

	void CharacterState::setMasterExperience(unsigned long long value)
	{
		MasterExperience = value;
	}

	unsigned long long CharacterState::getMasterExperienceForNextLevel() const
	{
		return MasterExperienceForNextLevel;
	}

	void CharacterState::setMasterExperienceForNextLevel(unsigned long long value)
	{
		MasterExperienceForNextLevel = value;
	}

	unsigned short CharacterState::getMasterLevelUpPoints() const
	{
		return MasterLevelUpPoints;
	}

	void CharacterState::setMasterLevelUpPoints(unsigned short value)
	{
		MasterLevelUpPoints = value;
	}

	unsigned char CharacterState::getPositionX() const
	{
		return PositionX;
	}

	void CharacterState::setPositionX(unsigned char value)
	{
		PositionX = value;
	}

	unsigned char CharacterState::getPositionY() const
	{
		return PositionY;
	}


//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
