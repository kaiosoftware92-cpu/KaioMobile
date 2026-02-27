#pragma once

//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include <string>
#include <vector>
#include <algorithm>
#include <optional>
#include <mutex>
#include "stringhelper.h"
#include "stringbuilder.h"
#include "tangible_event.h"

using namespace Microsoft::Extensions::Logging;
using namespace MUnique::OpenMU::Network::Packets;
using namespace MUnique::OpenMU::Network::Packets::ServerToClient;
using namespace Client::Main::Core::Utilities;

namespace Client::Main::Core::Client
{
	/// <summary>
	/// Represents the state of a learned skill, including its ID, level, and display values.
	/// </summary>
	class SkillEntryState
	{
	private:
		unsigned short SkillId = 0;
		unsigned char SkillLevel = 0;
		std::optional<float> DisplayValue;
		std::optional<float> NextDisplayValue;

		/// <summary>
		/// Gets or sets the unique identifier of the skill.
		/// </summary>
	public:
		unsigned short getSkillId() const;
		void setSkillId(unsigned short value);
		/// <summary>
		/// Gets or sets the current level of the skill.
		/// </summary>
		unsigned char getSkillLevel() const;
		void setSkillLevel(unsigned char value);
		/// <summary>
		/// Gets or sets the current display value of the skill, if applicable.
		/// This could represent a percentage or a numerical value shown to the player.
		/// </summary>
		std::optional<float> getDisplayValue() const;
		void setDisplayValue(const std::optional<float> &value);
		/// <summary>
		/// Gets or sets the next display value of the skill, often shown in tooltips to indicate the value after leveling up.
		/// </summary>
		std::optional<float> getNextDisplayValue() const;
		void setNextDisplayValue(const std::optional<float> &value);
	};

	/// <summary>
	/// Represents an active buff/effect on the character.
	/// </summary>
	class ActiveBuffState
	{
	private:
		unsigned char EffectId = 0;
		unsigned short PlayerIdRaw = 0;
		unsigned short PlayerIdMasked = 0;
		DateTime ActivatedAt = DateTime::UtcNow;

		/// <summary>
		/// Gets or sets the effect ID (from MagicEffectStatus packet).
		/// </summary>
	public:
		unsigned char getEffectId() const;
		void setEffectId(unsigned char value);

		/// <summary>
		/// Gets or sets the raw player ID this effect is active on.
		/// </summary>
		unsigned short getPlayerIdRaw() const;
		void setPlayerIdRaw(unsigned short value);

		/// <summary>
		/// Gets or sets the masked player ID (ID &amp; 0x7FFF).
		/// </summary>
		unsigned short getPlayerIdMasked() const;
		void setPlayerIdMasked(unsigned short value);

		/// <summary>
		/// Gets or sets when this effect was activated.
		/// </summary>
		DateTime getActivatedAt() const;
		void setActivatedAt(DateTime value);
	};

	/// <summary>
	/// Holds the state of the currently logged-in character, including basic info, stats, inventory, and skills.
	/// This class is responsible for tracking and updating the character's attributes as received from the server.
	/// </summary>
	class CharacterState
	{
	private:
		std::wstring Name = L"???";
		unsigned short Id = 0xFFFF;
		bool IsInGame = false;
		CharacterClassNumber *Class = CharacterClassNumber::DarkWizard;
		CharacterStatus *Status = CharacterStatus::Normal;
		CharacterHeroState *HeroState = CharacterHeroState::Normal;
		unsigned short Level = 1;
		unsigned long long Experience = 0;
		unsigned long long ExperienceForNextLevel = 1;
		unsigned short LevelUpPoints = 0;
		unsigned short MasterLevel = 0;
		unsigned long long MasterExperience = 0;
		unsigned long long MasterExperienceForNextLevel = 1;
		unsigned short MasterLevelUpPoints = 0;
		unsigned char PositionX = 0;
		unsigned char PositionY = 0;
		unsigned short MapId = 0;
		unsigned char Direction = 0;
		bool IsTeleporting = false;
		unsigned short LastAreaSkillId = 0;
		unsigned char LastAreaSkillTargetX = 0;
		unsigned char LastAreaSkillTargetY = 0;
		unsigned char LastAreaSkillAnimationCounter = 0;
		double LastAreaSkillSentAtMs = 0;
		unsigned int CurrentHealth = 0;
		unsigned int MaximumHealth = 1;
		unsigned int CurrentShield = 0;
		unsigned int MaximumShield = 0;
		unsigned int CurrentMana = 0;
		unsigned int MaximumMana = 1;
		unsigned int CurrentAbility = 0;
		unsigned int MaximumAbility = 0;
		unsigned short Strength = 0;
		unsigned short Agility = 0;
		unsigned short Vitality = 0;
		unsigned short Energy = 0;
		unsigned short Leadership = 0;
		unsigned short AttackSpeed = 0;
		unsigned short MagicSpeed = 0;
		unsigned short MaximumAttackSpeed = 0;
		unsigned char InventoryExpansionState = 0;
		unsigned int InventoryZen = 0;
		unsigned short LastNpcNetworkId = 0;
		unsigned short LastNpcTypeNumber = 0;
		bool HasLegacyQuestStateList = false;
		unsigned short AddedStrength = 0;
		unsigned short AddedAgility = 0;
		unsigned short AddedVitality = 0;
		unsigned short AddedEnergy = 0;
		unsigned short AddedLeadership = 0;
		std::optional<unsigned short> PendingPickupRawId;

		ILogger<CharacterState*> *const _logger;

		/// <summary>
		/// Initializes a new instance of the <see cref="CharacterState"/> class.
		/// </summary>
		/// <param name="loggerFactory">The logger factory for creating a logger.</param>
	public:

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
