#include "SkillBMD.h"

namespace Client::Data::BMD
{

	std::wstring SkillBMD::getName() const
	{
		return Name;
	}

	void SkillBMD::setName(const std::wstring &value)
	{
		Name = value;
	}

	unsigned short SkillBMD::getRequiredLevel() const
	{
		return RequiredLevel;
	}

	void SkillBMD::setRequiredLevel(unsigned short value)
	{
		RequiredLevel = value;
	}

	unsigned short SkillBMD::getDamage() const
	{
		return Damage;
	}

	void SkillBMD::setDamage(unsigned short value)
	{
		Damage = value;
	}

	unsigned short SkillBMD::getManaCost() const
	{
		return ManaCost;
	}

	void SkillBMD::setManaCost(unsigned short value)
	{
		ManaCost = value;
	}

	unsigned short SkillBMD::getAbilityGaugeCost() const
	{
		return AbilityGaugeCost;
	}

	void SkillBMD::setAbilityGaugeCost(unsigned short value)
	{
		AbilityGaugeCost = value;
	}

	unsigned int SkillBMD::getDistance() const
	{
		return Distance;
	}

	void SkillBMD::setDistance(unsigned int value)
	{
		Distance = value;
	}

	int SkillBMD::getDelay() const
	{
		return Delay;
	}

	void SkillBMD::setDelay(int value)
	{
		Delay = value;
	}

	int SkillBMD::getRequiredEnergy() const
	{
		return RequiredEnergy;
	}

	void SkillBMD::setRequiredEnergy(int value)
	{
		RequiredEnergy = value;
	}

	unsigned short SkillBMD::getRequiredLeadership() const
	{
		return RequiredLeadership;
	}

	void SkillBMD::setRequiredLeadership(unsigned short value)
	{
		RequiredLeadership = value;
	}

	unsigned char SkillBMD::getMasteryType() const
	{
		return MasteryType;
	}

	void SkillBMD::setMasteryType(unsigned char value)
	{
		MasteryType = value;
	}

	unsigned char SkillBMD::getSkillUseType() const
	{
		return SkillUseType;
	}

	void SkillBMD::setSkillUseType(unsigned char value)
	{
		SkillUseType = value;
	}

	unsigned int SkillBMD::getSkillBrand() const
	{
		return SkillBrand;
	}

	void SkillBMD::setSkillBrand(unsigned int value)
	{
		SkillBrand = value;
	}

	unsigned char SkillBMD::getKillCount() const
	{
		return KillCount;
	}

	void SkillBMD::setKillCount(unsigned char value)
	{
		KillCount = value;
	}

	std::vector<unsigned char> SkillBMD::getRequireDutyClass() const
	{
		return RequireDutyClass;
	}

	std::vector<unsigned char> SkillBMD::getRequireClass() const
	{
		return RequireClass;
	}

	unsigned char SkillBMD::getSkillRank() const
	{
		return SkillRank;
	}

	void SkillBMD::setSkillRank(unsigned char value)
	{
		SkillRank = value;
	}

	unsigned short SkillBMD::getMagicIcon() const
	{
		return MagicIcon;
	}

	void SkillBMD::setMagicIcon(unsigned short value)
	{
		MagicIcon = value;
	}

	TypeSkill SkillBMD::getType() const
	{
		return Type;
	}

	void SkillBMD::setType(TypeSkill value)
	{
		Type = value;
	}

	int SkillBMD::getRequiredStrength() const
	{
		return RequiredStrength;
	}

	void SkillBMD::setRequiredStrength(int value)
	{
		RequiredStrength = value;
	}

	int SkillBMD::getRequiredDexterity() const
	{
		return RequiredDexterity;
	}

	void SkillBMD::setRequiredDexterity(int value)
	{
		RequiredDexterity = value;
	}

	unsigned char SkillBMD::getItemSkill() const
	{
		return ItemSkill;
	}

	void SkillBMD::setItemSkill(unsigned char value)
	{
		ItemSkill = value;
	}

	bool SkillBMD::getIsDamage() const
	{
		return IsDamage;
	}

	void SkillBMD::setIsDamage(bool value)
	{
		IsDamage = value;
	}

	unsigned short SkillBMD::getEffect() const
	{
		return Effect;
	}

	void SkillBMD::setEffect(unsigned short value)
	{
		Effect = value;
	}
}
