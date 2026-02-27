//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "ItemPriceCalculator.h"
#include "../../Controls/UI/Game/Inventory/InventoryItem.h"
#include "ItemDatabase.h"

using namespace Client::Main::Controls::UI::Game::Inventory;
using namespace Client::Main::Controls::UI::Game::Common;

namespace Client::Main::Core::Utilities
{

	int ItemPriceCalculator::CalculateBuyPrice(InventoryItem *item)
	{
		if (item == nullptr)
		{
			return 0;
		}
		return static_cast<int>(CalculatePrice(item, PriceMode::Buy));
	}

	int ItemPriceCalculator::CalculateSellPrice(InventoryItem *item)
	{
		if (item == nullptr)
		{
			return 0;
		}
		return static_cast<int>(CalculatePrice(item, PriceMode::Sell));
	}

	int ItemPriceCalculator::CalculateRepairPrice(InventoryItem *item, bool npcDiscount)
	{
		if (item == nullptr)
		{
			return 0;
		}
		if (!IsRepairable(item))
		{
			return 0;
		}
		return static_cast<int>(CalculateRepairPriceInternal(item, npcDiscount));
	}

	bool ItemPriceCalculator::IsRepairable(InventoryItem *item)
	{
		if (item == nullptr)
		{
			return false;
		}

		auto def = item->getDefinition();
		if (def == nullptr)
		{
			return false;
		}

		bool isStaff = def->getGroup() == 5;

		// Items with no durability cannot be repaired
		// Staffs use MagicDurability, other items use BaseDurability
		int maxDur = isStaff ? def->getMagicDurability() : def->getBaseDurability();
		if (maxDur == 0)
		{
			return false;
		}

		unsigned char group = static_cast<unsigned char>(def->getGroup());
		short id = static_cast<short>(def->getId());

		// Group 13 (Helpers/Pets/Misc) - most banned except Dark Horse/Raven
		if (group == 13)
		{
			// Dark Horse (4), Dark Raven (5), Horn of Fenrir (37) can be repaired
			if (id == 4 || id == 5)
			{
				return true;
			}
			// Everything else in group 13 is banned
			return false;
		}

		// Group 14 (Potions/Scrolls) - all banned
		if (group == 14)
		{
			return false;
		}

		// Bolts and Arrows
		if (group == 4 && (id == 7 || id == 15))
		{
			return false;
		}

		// Orbs (group 12, id 7-11 roughly, need exact mapping)
		// Simplified: ban group 12 id 7-20 (orbs and some other banned items)
		if (group == 12 && id >= 7 && id <= 20)
		{
			return false;
		}

		// Wings 130-135 (season items)
		if (group == 12 && id >= 130 && id <= 135)
		{
			return false;
		}

		// If not in banned list, item can be repaired
		return true;
	}

	long long ItemPriceCalculator::CalculateRepairPriceInternal(InventoryItem *item, bool npcDiscount)
	{
		auto def = item->getDefinition();
		if (def == nullptr)
		{
			return 0;
		}

		bool isStaff = def->getGroup() == 5;

		// Calculate actual max durability with level/excellent/ancient bonuses
		int maxDur = ItemUiHelper::CalculateMaxDurability(def, item->getDetails(), isStaff);
		if (maxDur == 0)
		{
			return 0;
		}

		constexpr long long maximumBasePrice = 400'000'000;
		unsigned char group = static_cast<unsigned char>(def->getGroup());
		short id = static_cast<short>(def->getId());

		// Check if it's a trainable pet (Dark Horse, Dark Raven)
		bool isPet = (group == 13 && (id == 4 || id == 5 || id == 37));

		// Calculate base price (buying price)
		auto basePrice = std::min(CalculatePrice(item, PriceMode::Buy) / (isPet ? 1 : 3), maximumBasePrice);
		basePrice = RoundPrice(basePrice);

		// Season 6 formula: 3.5 * sqrt(basePrice) * sqrt(sqrt(basePrice)) * missingDurabilityRatio + 1
		float squareRootOfBasePrice = static_cast<float>(std::sqrt(basePrice));
		float squareRootOfSquareRoot = static_cast<float>(std::sqrt(squareRootOfBasePrice));
		float missingDurability = 1.0f - (static_cast<float>(item->getDurability()) / maxDur);
		float repairPrice = (3.5f * squareRootOfBasePrice * squareRootOfSquareRoot * missingDurability) + 1.0f;

		// Penalty for destroyed items (durability = 0)
		if (item->getDurability() <= 0)
		{
			if (isPet)
			{
				repairPrice *= 2.0f; // DestroyedPetPenalty
			}
			else
			{
				repairPrice *= 1.4f; // DestroyedItemPenalty
			}
		}

		// No NPC discount means 2.5x more expensive
		if (!npcDiscount)
		{
			repairPrice *= 2.5f;
		}

		return RoundPrice(static_cast<long long>(repairPrice));
	}

	long long ItemPriceCalculator::RoundPrice(long long price)
	{
		if (price >= 1000)
		{
			return price / 100 * 100;
		}
		else if (price >= 100)
		{
			return price / 10 * 10;
		}
		return price;
	}

	long long ItemPriceCalculator::CalculatePrice(InventoryItem *item, PriceMode mode)
	{
		auto def = item->getDefinition();
		auto details = item->getDetails();
		int currentDur = item->getDurability();
		int tempVar = def.getBaseDurability();
		int maxDur = def == nullptr ? nullptr : (tempVar != nullptr) ? tempVar : 0;

		if (def == nullptr)
		{
			return 0;
		}

		unsigned char group = static_cast<unsigned char>(def->getGroup());
		short id = static_cast<short>(def->getId());
		int level = details.Level;

		// Count excellent options (each bit in excByte & 0x3F)
		int excellentCount = 0;
		if (!item->getRawData().empty() && item->getRawData().size() > 3)
		{
			unsigned char excByte = item->getRawData()[3];
			excellentCount = CountBits(static_cast<unsigned char>(excByte & 0x3F));
		}

		long long gold;

		// 1) If ItemAttribute::iZen != 0 (Money in BMD)
		if (def->getMoney() > 0)
		{
			gold = def->getMoney();
			if (mode != PriceMode::Buy)
			{
				gold /= 3;
			}
			return FinalRounding(gold, mode);
		}

		// 2) Calculate Level2 = DropLevel + upgradeLevel*3
		// OpenMU uses: dropLevel = definition.DropLevel + (item.Level * 3)
		// This matches the original formula where Level = DropLevel (not RequiredLevel)
		int upgradeLevel = details.Level; // +0 to +15
		int level2 = def->getDropLevel() + upgradeLevel * 3;

		// Add 25 if item has any excellent flags
		if (details.IsExcellent)
		{
			level2 += 25;
		}

		// 3) Hardcoded prices (check BEFORE ItemValue to match original code)
		// In original C++, jewel prices are set before p->Value check
		long hardcoded;

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
