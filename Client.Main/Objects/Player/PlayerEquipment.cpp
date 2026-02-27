#include "PlayerEquipment.h"

using namespace Client::Main::Models;
using namespace Client::Main::Controls::UI::Game::Inventory;
using namespace MUnique::OpenMU::Network::Packets;

namespace Client::Main::Objects::Player
{

	WeaponType PlayerEquipment::getMainWeapon() const
	{
		return MainWeapon;
	}

	void PlayerEquipment::setMainWeapon(WeaponType value)
	{
		MainWeapon = value;
	}

	WeaponType PlayerEquipment::getOffHand() const
	{
		return OffHand;
	}

	void PlayerEquipment::setOffHand(WeaponType value)
	{
		OffHand = value;
	}

	std::vector<unsigned char> PlayerEquipment::getHelmet() const
	{
		return Helmet;
	}

	void PlayerEquipment::setHelmet(const std::vector<unsigned char> &value)
	{
		Helmet = value;
	}

	std::vector<unsigned char> PlayerEquipment::getArmor() const
	{
		return Armor;
	}

	void PlayerEquipment::setArmor(const std::vector<unsigned char> &value)
	{
		Armor = value;
	}

	std::vector<unsigned char> PlayerEquipment::getPants() const
	{
		return Pants;
	}

	void PlayerEquipment::setPants(const std::vector<unsigned char> &value)
	{
		Pants = value;
	}

	std::vector<unsigned char> PlayerEquipment::getGloves() const
	{
		return Gloves;
	}

	void PlayerEquipment::setGloves(const std::vector<unsigned char> &value)
	{
		Gloves = value;
	}

	std::vector<unsigned char> PlayerEquipment::getBoots() const
	{
		return Boots;
	}

	void PlayerEquipment::setBoots(const std::vector<unsigned char> &value)
	{
		Boots = value;
	}

	std::vector<unsigned char> PlayerEquipment::getWings() const
	{
		return Wings;
	}

	void PlayerEquipment::setWings(const std::vector<unsigned char> &value)
	{
		Wings = value;
	}

	WeaponType PlayerEquipment::GetEquippedWeaponType(ItemDefinition *leftHandItem, ItemDefinition *rightHandItem, unsigned char leftHandItemGroup, unsigned char rightHandItemGroup)
	{
		// Check right hand (Main weapon)
		if (rightHandItem != nullptr)
		{
			auto weaponType = GetWeaponTypeFromItemGroup(rightHandItemGroup, rightHandItem);
			if (weaponType != WeaponType::None)
			{
				// Check if it's a two-handed weapon
				if (rightHandItem->getTwoHanded())
				{
					return weaponType == WeaponType::Sword ? WeaponType::TwoHandSword : weaponType;
				}
				return weaponType;
			}
		}

		// Check left hand first (secondary weapon/shield)
		if (leftHandItem != nullptr)
		{
			auto weaponType = GetWeaponTypeFromItemGroup(leftHandItemGroup, leftHandItem);
			if (weaponType != WeaponType::None)
			{
				return weaponType;
			}
		}

		return WeaponType::None;
	}

	WeaponType PlayerEquipment::GetWeaponTypeFromItemGroup(unsigned char group, ItemDefinition *itemDef)
	{
	//C# TO C++ CONVERTER TODO TASK: 'switch expressions' are not converted by C# to C++ Converter:
	//			return group switch
	//			{
	//				0 => WeaponType.Sword,           // ITEM_GROUP_SWORD
	//				1 => WeaponType.TwoHandSword,    // ITEM_GROUP_AXE (axes)
	//				2 => WeaponType.Scepter,         // ITEM_GROUP_MACE_SCEPTER (mace/hammer/scepter)
	//				3 => WeaponType.Spear,           // ITEM_GROUP_SPEAR
	//				4 => GetBowOrCrossbow(itemDef),  // ITEM_GROUP_BOW_CROSSBOW
	//				5 => GetStaffOrBook(itemDef),    // ITEM_GROUP_STAFF (staff/stick/book)
	//				6 => WeaponType.Shield,          // ITEM_GROUP_SHIELD
	//				_ => WeaponType.None
	//			};
	}

	WeaponType PlayerEquipment::GetBowOrCrossbow(ItemDefinition *itemDef)
	{
		if (itemDef == nullptr ? nullptr : itemDef->getName() == L"")
		{
			return WeaponType::Bow; // Default to bow
		}

//C# TO C++ CONVERTER TODO TASK: There is no direct C++ equivalent to this .NET String method:
		std::wstring name = itemDef->getName().ToLowerInvariant();
		if (name.find(L"crossbow") != std::wstring::npos || name.find(L"kusza") != std::wstring::npos)
		{
			return WeaponType::Crossbow;
		}

		return WeaponType::Bow;
	}

	WeaponType PlayerEquipment::GetStaffOrBook(ItemDefinition *itemDef)
	{
		if (itemDef == nullptr ? nullptr : itemDef->getName() == L"")
		{
			return WeaponType::Staff; // Default to staff
		}

//C# TO C++ CONVERTER TODO TASK: There is no direct C++ equivalent to this .NET String method:
		std::wstring name = itemDef->getName().ToLowerInvariant();
		if (name.find(L"book") != std::wstring::npos || name.find(L"księga") != std::wstring::npos || name.find(L"ksiega") != std::wstring::npos)
		{
			return WeaponType::Book;
		}

		return WeaponType::Staff;
	}

	WeaponType PlayerEquipment::GetDefaultWeaponTypeForClass(CharacterClassNumber *characterClass)
	{
	//C# TO C++ CONVERTER TODO TASK: 'switch expressions' are not converted by C# to C++ Converter:
	//			return characterClass switch
	//			{
	//				CharacterClassNumber.DarkWizard or 
	//				CharacterClassNumber.SoulMaster or 
	//				CharacterClassNumber.GrandMaster => WeaponType.Staff,
	//				
	//				CharacterClassNumber.FairyElf or 
	//				CharacterClassNumber.MuseElf or 
	//				CharacterClassNumber.HighElf => WeaponType.Bow,
	//				
	//				CharacterClassNumber.DarkKnight or 
	//				CharacterClassNumber.BladeKnight or 
	//				CharacterClassNumber.BladeMaster => WeaponType.Sword,
	//				
	//				CharacterClassNumber.MagicGladiator or 
	//				CharacterClassNumber.DuelMaster => WeaponType.Sword,
	//				
	//				CharacterClassNumber.DarkLord or 
	//				CharacterClassNumber.LordEmperor => WeaponType.Scepter,
	//				
	//				CharacterClassNumber.Summoner or 
	//				CharacterClassNumber.BloodySummoner or 
	//				CharacterClassNumber.DimensionMaster => WeaponType.Book,
	//				
	//				CharacterClassNumber.RageFighter or 
	//				CharacterClassNumber.FistMaster => WeaponType.Fist,
	//				
	//				_ => WeaponType.None
	//			};
	}
}
