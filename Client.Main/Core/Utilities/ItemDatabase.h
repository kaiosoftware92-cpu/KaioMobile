#pragma once

#include <string>
#include <unordered_map>
#include <vector>
#include <algorithm>
#include <cctype>
#include "stringhelper.h"
#include "stringbuilder.h"

// <file path="Client.Main/Core/Utilities/ItemDatabase.cs">
using namespace Client::Data::BMD;
using namespace Client::Main::Controls::UI::Game::Inventory;
using namespace Microsoft::Extensions::Logging;

namespace Client::Main::Core::Utilities
{
	class ItemDatabase final
	{
		/// <summary>Lookup cache: (Group, Id) → item definition.</summary>
	private:
		static Lazy<std::unordered_map<(unsigned char Group, short Id)*, ItemDefinition*>> *const _definitions;
		static ILogger *const _logger;

	private:
		class StaticConstructor
		{
		public:
			StaticConstructor();
		};

	private:
		static ItemDatabase::StaticConstructor staticConstructor;


		/// <summary>
		/// Loads items.bmd from an embedded resource and builds the definition table.
		/// </summary>
//C# TO C++ CONVERTER TODO TASK: Methods returning tuples are not converted by C# to C++ Converter:
//		private static async Task<Dictionary<(byte, short), ItemDefinition>> InitializeItemDataAsync()
//		{
//			var data = new Dictionary<(byte, short), ItemDefinition>();
//
//			try
//			{
//				var reader = new ItemBMDReader();
//
//				var itemsPath = Path.Combine(Constants.DataPath, "Local", "item.bmd");
//
//				var items = await reader.Load(itemsPath).ConfigureAwait(false);
//
//				foreach (var item in items)
//				{
//					var key = ((byte)item.ItemSubGroup, (short)item.ItemSubIndex);
//					if (data.ContainsKey(key))
//						continue;
//
//					string texturePath = nullptr;
//					if (!string.IsNullOrEmpty(item.szModelFolder) && !string.IsNullOrEmpty(item.szModelName))
//					{
//						texturePath = Path.Combine(item.szModelFolder.Replace("Data\\", string.Empty).Replace("Data/", string.Empty), item.szModelName).Replace("\\", "/");
//					}
//
//					var itemName = Constants.DATA_TEXT_ENCODING.GetString(item.szItemName).TrimEnd('\0');
//
//					int width = item.Width;
//					int height = item.Height;
//
//					// Fix for bows and crossbows - they should always be 2 slots wide
//					// Exclude arrows and bolts (ammunition)
//					if (item.ItemSubGroup == 4 && itemName != "Arrow" && itemName != "Bolt") // Group 4
//					{
//						width = 2;
//					}
//
//					var definition = new ItemDefinition(id: item.ItemSubIndex, name: itemName, width: width, height: height, texturePath: texturePath) { DamageMin = item.DamageMin, DamageMax = item.DamageMax, MagicPower = item.MagicPower, AttackSpeed = item.AttackSpeed, Defense = item.Defense, DefenseRate = item.DefenseRate, BaseDurability = item.Durability, MagicDurability = item.MagicDur, WalkSpeed = item.WalkSpeed, DropLevel = item.DropLevel, RequiredStrength = item.ReqStr, RequiredDexterity = item.ReqDex, RequiredEnergy = item.ReqEne, RequiredLevel = item.ReqLvl, TwoHanded = item.TwoHands != 0, Group = item.ItemSubGroup, AllowedClasses = BuildAllowedClasses(item), IsExpensive = item.Expensive != 0, CanSellToNpc = item.SellNpc != 0, Money = item.Money, ItemValue = item.ItemValue };
//
//					data.Add(key, definition);
//				}
//			}
//			catch (Exception ex)
//			{
//				Console.WriteLine(string.Format("Error while loading 'items.bmd': {0}", ex));
//			}
//
//			return data;
//		}

//		#region Public API ------------------------------------------------------

	public:
		static ItemDefinition *GetItemDefinition(unsigned char group, short id);

		static bool TryGetItemDefinitionByName(const std::wstring &name, ItemDefinition *&definition);

	private:
		static std::wstring NormalizeItemName(const std::wstring &input);

	public:
		static std::vector<ItemDefinition*> GetItemDefinitions(unsigned char group);

		static std::vector<ItemDefinition*> GetWeapons();
		static std::vector<ItemDefinition*> GetWings();
		static std::vector<ItemDefinition*> GetArmors();
		static std::vector<ItemDefinition*> GetPets();

		static ItemDefinition *GetItemDefinition(ReadOnlySpan<unsigned char> *itemData);

		static unsigned char GetItemGroup(ReadOnlySpan<unsigned char> *itemData);

		static std::wstring GetItemName(unsigned char group, short id);

		static std::wstring GetItemName(ReadOnlySpan<unsigned char> *itemData);

	public:
		class ItemDetails
		{
		public:
			int Level = 0;
			bool HasSkill = false;
			bool HasLuck = false;
			int OptionLevel = 0;
			bool IsExcellent = false;
			bool IsAncient = false;
			unsigned char ExcellentFlags = 0;
			unsigned char Durability = 0;
			unsigned char SocketCount = 0;

			bool getHasBlueOptions() const;
		};

	public:
		static ItemDetails ParseItemDetails(ReadOnlySpan<unsigned char> *itemData);

		static bool TryGetItemGroupAndNumber(ReadOnlySpan<unsigned char> *itemData, unsigned char &group, short &number);

		static unsigned char GetItemDurability(ReadOnlySpan<unsigned char> *itemData);

		static bool TrySetItemDurability(std::vector<unsigned char> &itemData, unsigned char durability);

		static bool TryGetExcellentFlags(ReadOnlySpan<unsigned char> *itemData, unsigned char &flags);

		static std::vector<std::wstring> ParseExcellentOptions(unsigned char excByte);


		static std::wstring ParseSocketOption(unsigned char socketByte);

//		#endregion

//		#region Helpers ---------------------------------------------------------

	private:
		static std::vector<std::wstring> BuildAllowedClasses(ItemBMD item);

//		#endregion
	};
}
