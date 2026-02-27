#pragma once

//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include <string>
#include <vector>

namespace Client::Data::BMD
{
	/// <summary>
	/// Skill types based on usage pattern (Area/Target/Self).
	/// </summary>
	enum class SkillType : unsigned char
	{
		Target = 0, // Requires target selection
		Area = 1, // Area effect / directional
		Self = 2 // Self-cast / buff
	};

	/// <summary>
	/// Skill use type classification.
	/// </summary>
	enum class SkillUseType : unsigned char
	{
		None = 0,
		Master = 1,
		Brand = 2,
		MasterLevel = 3,
		MasterActive = 4
	};

	/// <summary>
	/// Type of skill effect.
	/// </summary>
	enum class TypeSkill : int
	{
		None = -1,
		CommonAttack = 0,
		Buff = 1,
		DeBuff = 2,
		FriendlySkill = 3
	};

	/// <summary>
	/// Represents a skill definition loaded from <c>skill*.bmd</c> files.
	/// Field layout matches the original MU client <c>SKILL_ATTRIBUTE</c>.
	/// </summary>
	class SkillBMD final
	{
	private:
		std::wstring Name = std::wstring::Empty;
		unsigned short RequiredLevel = 0;
		unsigned short Damage = 0;
		unsigned short ManaCost = 0;
		unsigned short AbilityGaugeCost = 0;
		unsigned int Distance = 0;
		int Delay = 0;
		int RequiredEnergy = 0;
		unsigned short RequiredLeadership = 0;
		unsigned char MasteryType = 0;
		unsigned char SkillUseType = 0;
		unsigned int SkillBrand = 0;
		unsigned char KillCount = 0;
		std::vector<unsigned char> RequireDutyClass = std::vector<unsigned char>(MaxDutyClass);
		std::vector<unsigned char> RequireClass = std::vector<unsigned char>(MaxClass);
		unsigned char SkillRank = 0;
		unsigned short MagicIcon = 0;
		TypeSkill Type = TypeSkill::None;
		int RequiredStrength = 0;
		int RequiredDexterity = 0;
		unsigned char ItemSkill = 0;
		bool IsDamage = false;
		unsigned short Effect = 0;

		/// <summary>Maximum number of duty class requirements stored per skill.</summary>
	public:
		static constexpr int MaxDutyClass = 3;

		/// <summary>Maximum number of class requirements stored per skill.</summary>
		static constexpr int MaxClass = 7;

		/// <summary>Skill name (UTF-8 in file, exposed as UTF-16 string).</summary>
		std::wstring getName() const;
		void setName(const std::wstring &value);

		/// <summary>Required character level.</summary>
		unsigned short getRequiredLevel() const;
		void setRequiredLevel(unsigned short value);

		/// <summary>Base damage value.</summary>
		unsigned short getDamage() const;
		void setDamage(unsigned short value);

		/// <summary>Mana cost per cast.</summary>
		unsigned short getManaCost() const;
		void setManaCost(unsigned short value);

		/// <summary>Ability Gauge (AG) cost per cast.</summary>
		unsigned short getAbilityGaugeCost() const;
		void setAbilityGaugeCost(unsigned short value);

		/// <summary>Effective range of the skill.</summary>
		unsigned int getDistance() const;
		void setDistance(unsigned int value);

		/// <summary>Cooldown delay in milliseconds.</summary>
		int getDelay() const;
		void setDelay(int value);

		/// <summary>Required Energy stat.</summary>
		int getRequiredEnergy() const;
		void setRequiredEnergy(int value);

		/// <summary>Required Command/Leadership stat.</summary>
		unsigned short getRequiredLeadership() const;
		void setRequiredLeadership(unsigned short value);

		/// <summary>Mastery group (original client terminology).</summary>
		unsigned char getMasteryType() const;
		void setMasteryType(unsigned char value);

		/// <summary>Skill use type (normal, master, brand, etc.).</summary>
		unsigned char getSkillUseType() const;
		void setSkillUseType(unsigned char value);

		/// <summary>Brand identifier (DWORD in the original client).</summary>
		unsigned int getSkillBrand() const;
		void setSkillBrand(unsigned int value);

		/// <summary>Required kill count.</summary>
		unsigned char getKillCount() const;
		void setKillCount(unsigned char value);

		/// <summary>Per-duty class requirements (length = <see cref="MaxDutyClass"/>).</summary>
		std::vector<unsigned char> getRequireDutyClass() const;

		/// <summary>Per-class requirements (length = <see cref="MaxClass"/>).</summary>
		std::vector<unsigned char> getRequireClass() const;

		/// <summary>Skill rank value from the client data.</summary>
		unsigned char getSkillRank() const;
		void setSkillRank(unsigned char value);

		/// <summary>Icon index used in UI.</summary>
		unsigned short getMagicIcon() const;
		void setMagicIcon(unsigned short value);

		/// <summary>High-level skill classification used by the client.</summary>
		TypeSkill getType() const;
		void setType(TypeSkill value);

		/// <summary>Required Strength stat.</summary>

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
