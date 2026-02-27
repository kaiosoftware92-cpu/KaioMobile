#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Core::Utilities { class ItemDetails; }
class InventoryItem;

using namespace Client::Main::Core::Utilities;
using namespace Client::Main::Models;
using namespace Client::Main::Controls::UI::Game::Inventory;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;
using namespace Client::Main::Content;
using namespace Client::Main;

namespace Client::Main::Controls::UI::Game::Common
{
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to the C# readonly struct:
//ORIGINAL LINE: public readonly struct ItemGlowPalette
	class ItemGlowPalette
	{
	private:
		Color *Normal;
		Color *Magic;
		Color *Excellent;
		Color *Ancient;
		Color *Legendary;

	public:
		ItemGlowPalette(Color *normal, Color *magic, Color *excellent, Color *ancient, Color *legendary);

		Color *getNormal() const;
		Color *getMagic() const;
		Color *getExcellent() const;
		Color *getAncient() const;
		Color *getLegendary() const;

		ItemGlowPalette() = default;
	};

	class ItemUiHelper final
	{
		/// <summary>
		/// Calculates max durability based on item level, excellent, and ancient options.
		/// Formula from ZzzInventory.cpp:CalcMaxDurability()
		/// </summary>
	public:
		static int CalculateMaxDurability(ItemDefinition *def, ItemDatabase::ItemDetails details, bool isStaff);

		/// <summary>
		/// Calculates damage with level bonus.
		/// Formula from ZzzInfomation.cpp (line 501-514)
		/// </summary>
//C# TO C++ CONVERTER TODO TASK: Methods returning tuples are not converted by C# to C++ Converter:
//		public static(int min, int max) CalculateDamageWithLevel(int baseMin, int baseMax, int level, bool isExcellent, int dropLevel)
//		{
//			int dmgMin = baseMin;
//			int dmgMax = baseMax;
//
//			if (baseMin > 0)
//			{
//				if (isExcellent && dropLevel > 0)
//					dmgMin += baseMin * 25 / dropLevel + 5;
//				dmgMin += level * 3;
//			}
//
//			if (baseMax > 0)
//			{
//				if (isExcellent && dropLevel > 0)
//					dmgMax += baseMin * 25 / dropLevel + 5;
//				dmgMax += level * 3;
//			}
//
//			return (dmgMin, dmgMax);
//		}

		/// <summary>
		/// Calculates defense with level bonus.
		/// Formula from ZzzInfomation.cpp (line 516-530)
		/// </summary>
		static int CalculateDefenseWithLevel(int baseDefense, int level, bool isShield, bool isExcellent, int dropLevel);

		/// <summary>
		/// Calculates requirements with level and excellent bonuses.
		/// Formula from ZzzInfomation.cpp (line 540-551)
		/// </summary>
		static int CalculateRequirement(int baseRequirement, int level, bool isExcellent, int dropLevel);

		static Color *GetItemGlowColor(InventoryItem *item, ItemGlowPalette palette);

		static void DrawItemGlow(SpriteBatch *spriteBatch, Texture2D *pixel, Rectangle *rect, Color *color, int glowSize = 4);

//C# TO C++ CONVERTER TODO TASK: Methods returning tuples are not converted by C# to C++ Converter:
//		public static List<(string text, Color color)> BuildTooltipLines(InventoryItem item)
//		{
//			var lines = new List<(string, Color)>();
//			if (item == nullptr ? nullptr : item.Definition == nullptr || item == nullptr ? nullptr : item.Details is nullptr)
//				return lines;
//
//			var details = item.Details;
//
//			var characterState = MuGame.Network == nullptr ? nullptr : MuGame.Network.GetCharacterState();
//
//			string name = details.IsExcellent ? string.Format("Excellent {0}", item.Definition.Name) : details.IsAncient ? string.Format("Ancient {0}", item.Definition.Name) : item.Definition.Name;
//
//			if (details.Level > 0)
//				name += string.Format(" +{0}", details.Level);
//
//			lines.Add((name, Color.White));
//
//			var def = item.Definition;
//			int itemLevel = details.Level;
//			bool isExcellent = details.IsExcellent;
//			bool isStaff = def.Group == 5;
//			bool isShield = def.Group == 6;
//
//			// Physical damage (all weapons including staffs)
//			if (def.DamageMin > 0 || def.DamageMax > 0)
//			{
//				var(dmgMin, dmgMax) = CalculateDamageWithLevel(def.DamageMin, def.DamageMax, itemLevel, isExcellent, def.DropLevel);
//
//				// Staffs have special calculation: DamageMin / 2 + Level * 2
//				if (isStaff)
//				{
//					dmgMin = dmgMin / 2 + itemLevel * 2;
//					dmgMax = 0;
//				}
//
//				string dmgType = def.TwoHanded ? "Two-hand" : "One-hand";
//				if (dmgMax > 0)
//					lines.Add((string.Format("{0} Damage : {1} ~ {2}", dmgType, dmgMin, dmgMax), Color.Orange));
//				else
//					lines.Add((string.Format("{0} Damage : {1}", dmgType, dmgMin), Color.Orange));
//			}
//
//			// Wizard damage (for staffs and other magic weapons)
//			if (def.MagicPower > 0)
//			{
//				lines.Add((string.Format("Wizardry Damage : {0}%", def.MagicPower), new Color(150, 200, 255)));
//			}
//
//			// Defense
//			if (def.Defense > 0)
//			{
//				int defense = CalculateDefenseWithLevel(def.Defense, itemLevel, isShield, isExcellent, def.DropLevel);
//				lines.Add((string.Format("Defense     : {0}", defense), Color.Orange));
//			}
//
//			if (def.DefenseRate > 0)
//				lines.Add((string.Format("Defense Rate: {0}", def.DefenseRate), Color.Orange));
//			if (def.AttackSpeed > 0)
//				lines.Add((string.Format("Attack Speed: {0}", def.AttackSpeed), Color.Orange));
//
//			// Movement speed for boots/gloves
//			if (def.WalkSpeed > 0)
//			{
//				lines.Add((string.Format("Movement Speed : {0}", def.WalkSpeed), new Color(100, 255, 100)));
//			}
//
//			// Max durability with level/excellent/ancient bonuses
//			int maxDurability = CalculateMaxDurability(def, details, isStaff);
//
//			// Only show durability if item has durability (maxDurability > 0)
//			// This excludes jewels, scrolls, and other items without durability
//			if (maxDurability > 0)
//			{
//				lines.Add((string.Format("Durability : {0}/{1}", item.Durability, maxDurability), Color.Silver));
//			}
//
//			if (def.RequiredLevel > 0)
//			{
//				Color color = (characterState != nullptr && characterState.Level >= def.RequiredLevel) ? Color.LightGray : Color.Red;
//				lines.Add((string.Format("Required Level   : {0}", def.RequiredLevel), color));
//			}
//
//			// Requirements with level/excellent bonuses
//			if (def.RequiredStrength > 0)
//			{
//				int reqStr = CalculateRequirement(def.RequiredStrength, itemLevel, isExcellent, def.DropLevel);
//				Color color = (characterState != nullptr && characterState.TotalStrength >= reqStr) ? Color.LightGray : Color.Red;
//				lines.Add((string.Format("Required Strength: {0}", reqStr), color));
//			}
//			if (def.RequiredDexterity > 0)
//			{
//				int reqDex = CalculateRequirement(def.RequiredDexterity, itemLevel, isExcellent, def.DropLevel);
//				Color color = (characterState != nullptr && characterState.TotalAgility >= reqDex) ? Color.LightGray : Color.Red;
//				lines.Add((string.Format("Required Agility : {0}", reqDex), color));
//			}
//			if (def.RequiredEnergy > 0)
//			{
//				int reqEne = 20 + def.RequiredEnergy * (def.DropLevel + itemLevel * 3) * 4 / 10; // Energy uses different formula
//				Color color = (characterState != nullptr && characterState.TotalEnergy >= reqEne) ? Color.LightGray : Color.Red;
//				lines.Add((string.Format("Required Energy  : {0}", reqEne), color));
//			}
//
//			if (def.AllowedClasses != nullptr)
//			{
//				foreach (var cls in def.AllowedClasses)
//					lines.Add((string.Format("Can be equipped by {0}", cls), Color.LightGray));
//
//				bool canEquip = characterState != nullptr && def.AllowedClasses.Contains(CharacterClassDatabase.GetClassName(characterState.Class));
//				if (!canEquip)
//				{
//					var className = characterState != nullptr ? CharacterClassDatabase.GetClassName(characterState.Class) : "Unknown";
//					lines.Add((string.Format("This item cannot be equipped by {0}", className), Color.Red));
//				}
//			}
//
//			if (details.OptionLevel > 0)
//				lines.Add((string.Format("Additional Option : +{0}", details.OptionLevel * 4), new Color(80, 255, 80)));
//
//			if (details.HasLuck)
//				lines.Add(("+Luck  (Crit +5 %, Jewel +25 %)", Color.CornflowerBlue));
//			if (details.HasSkill)
//				lines.Add(("+Skill (Right mouse click - skill)", Color.CornflowerBlue));
//
//			if (details.IsExcellent)
//			{
//				byte excByte = item.RawData.Length > 3 ? item.RawData[3] : (byte)0;
//				foreach (var option in ItemDatabase.ParseExcellentOptions(excByte))
//					lines.Add((string.Format("+{0}", option), new Color(128, 255, 128)));
//			}
//
//			if (details.IsAncient)
//				lines.Add(("Ancient Option", new Color(0, 255, 128)));
//
//			// Show "Right-click to use" for consumables (potions, scrolls), but not for jewels
//			if (def.IsConsumable() && !def.IsJewel())
//				lines.Add(("Right-click to use", new Color(255, 215, 0)));
//
//			// Add repair cost if in repair mode
//			var npcShop = NpcShopControl.Instance;
//			if (npcShop != nullptr && npcShop.Visible && npcShop.IsRepairMode)
//			{
//				if (Core.Utilities.ItemPriceCalculator.IsRepairable(item))
//				{
//					int repairCost = Core.Utilities.ItemPriceCalculator.CalculateRepairPrice(item, npcDiscount: true);
//					if (repairCost > 0 && item.Durability < maxDurability)
//					{
//						lines.Add((string.Format("Repair Cost: {0} Zen", repairCost), new Color(212, 175, 85)));
//					}
//				}
//				else
//				{
//					lines.Add(("Cannot be repaired", new Color(255, 100, 100)));
//				}
//			}
//
//			return lines;
//		}
	};
}
