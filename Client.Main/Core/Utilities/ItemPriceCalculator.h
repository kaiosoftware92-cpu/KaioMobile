#pragma once

#include <vector>
#include <cmath>
#include <limits>

//C# TO C++ CONVERTER NOTE: Forward class declarations:
class InventoryItem;
namespace Client::Main::Core::Utilities { class ItemDatabase; }
namespace Client::Main::Core::Utilities { class ItemDetails; }

using namespace Client::Main::Controls::UI::Game::Inventory;
using namespace Client::Main::Controls::UI::Game::Common;

namespace Client::Main::Core::Utilities
{
	/// <summary>
	/// Calculates item prices based on Season 6 ItemValue() logic from ZzzInfomation.cpp.
	/// </summary>
	class ItemPriceCalculator final
	{
	private:
		static constexpr long long MAX_PRICE = 3'000'000'000LL;

	public:
		enum class PriceMode
		{
			Buy = 0,
			Sell = 1,
			Repair = 2
		};

	public:
		static int CalculateBuyPrice(InventoryItem *item);

		static int CalculateSellPrice(InventoryItem *item);

		static int CalculateRepairPrice(InventoryItem *item, bool npcDiscount = true);

		/// <summary>
		/// Checks if an item can be repaired based on Season 6 repair ban list from ZzzInventory.cpp RepairAllGold()
		/// </summary>
		static bool IsRepairable(InventoryItem *item);

		/// <summary>
		/// Calculates repair price using Season 6 formula from ZzzInventory.cpp
		/// </summary>
	private:
		static long long CalculateRepairPriceInternal(InventoryItem *item, bool npcDiscount);

		static long long RoundPrice(long long price);

		static long long CalculatePrice(InventoryItem *item, PriceMode mode);

		static bool TryGetHardcodedPrice(unsigned char group, short id, int level, int currentDur, int maxDur, long long &price);

		static bool IsRegularPotion(unsigned char group, short id);

		static bool IsLargePotion(unsigned char group, short id);

		static bool IsSpecialWingOrCape(unsigned char group, short id);

		static bool IsOldWingOrCape(unsigned char group, short id);

		static long long ApplyOptionModifiers(long long gold, ItemDatabase::ItemDetails details, int excellentCount);

		static int CountBits(unsigned char value);

		static bool SkipDurabilityCorrection(unsigned char group, short id);

		static long long ApplyDurabilityCorrection(long long gold, int currentDur, int maxDur);

		static long long FinalRounding(long long gold, PriceMode mode);
	};
}
