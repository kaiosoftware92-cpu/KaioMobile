#pragma once

#include <string>
#include <vector>

// File: Client.Main/Objects/Player/PlayerEquipment.cs
using namespace Client::Main::Models;
using namespace Client::Main::Controls::UI::Game::Inventory;
using namespace MUnique::OpenMU::Network::Packets;

namespace Client::Main::Objects::Player
{
	enum class WeaponType
	{
		None = 0,
		Sword = 1,
		TwoHandSword = 2,
		Spear = 3,
		Bow = 4,
		Crossbow = 5,
		Staff = 6,
		Scepter = 7,
		Shield = 8,
		Scythe = 9,
		Fist = 10, // Rage Fighter
		Book = 11 // Summoner
	};

	class PlayerEquipment
	{
	private:
		WeaponType MainWeapon = WeaponType::None;
		WeaponType OffHand = WeaponType::None;
		std::vector<unsigned char> Helmet = std::vector<unsigned char>(0);
		std::vector<unsigned char> Armor = std::vector<unsigned char>(0);
		std::vector<unsigned char> Pants = std::vector<unsigned char>(0);
		std::vector<unsigned char> Gloves = std::vector<unsigned char>(0);
		std::vector<unsigned char> Boots = std::vector<unsigned char>(0);
		std::vector<unsigned char> Wings = std::vector<unsigned char>(0);

	public:
		WeaponType getMainWeapon() const;
		void setMainWeapon(WeaponType value);
		WeaponType getOffHand() const;
		void setOffHand(WeaponType value);

		// Na przyszłość - pełne wyposażenie
		std::vector<unsigned char> getHelmet() const;
		void setHelmet(const std::vector<unsigned char> &value);
		std::vector<unsigned char> getArmor() const;
		void setArmor(const std::vector<unsigned char> &value);
		std::vector<unsigned char> getPants() const;
		void setPants(const std::vector<unsigned char> &value);
		std::vector<unsigned char> getGloves() const;
		void setGloves(const std::vector<unsigned char> &value);
		std::vector<unsigned char> getBoots() const;
		void setBoots(const std::vector<unsigned char> &value);
		std::vector<unsigned char> getWings() const;
		void setWings(const std::vector<unsigned char> &value);

		/// <summary>
		/// Returns the actual equipped weapon type based on item definitions
		/// </summary>
		WeaponType GetEquippedWeaponType(ItemDefinition *leftHandItem, ItemDefinition *rightHandItem, unsigned char leftHandItemGroup, unsigned char rightHandItemGroup);

		/// <summary>
		/// Converts item group to weapon type
		/// </summary>
	private:
		static WeaponType GetWeaponTypeFromItemGroup(unsigned char group, ItemDefinition *itemDef);

		/// <summary>
		/// Determines if item is bow or crossbow based on item name
		/// </summary>
		static WeaponType GetBowOrCrossbow(ItemDefinition *itemDef);

		/// <summary>
		/// Determines if item is staff or book based on item name
		/// </summary>
		static WeaponType GetStaffOrBook(ItemDefinition *itemDef);

		/// <summary>
		/// Determines weapon type based on character class (fallback when no weapon equipped)
		/// </summary>
	public:
		WeaponType GetDefaultWeaponTypeForClass(CharacterClassNumber *characterClass);
	};
}
