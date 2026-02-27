#include "ItemUiHelper.h"
#include "../../../../Core/Utilities/ItemDatabase.h"
#include "../Inventory/InventoryItem.h"

using namespace Client::Main::Core::Utilities;
using namespace Client::Main::Models;
using namespace Client::Main::Controls::UI::Game::Inventory;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;
using namespace Client::Main::Content;
using namespace Client::Main;

namespace Client::Main::Controls::UI::Game::Common
{

	ItemGlowPalette::ItemGlowPalette(Color *normal, Color *magic, Color *excellent, Color *ancient, Color *legendary)
	{
		Normal = normal;
		Magic = magic;
		Excellent = excellent;
		Ancient = ancient;
		Legendary = legendary;
	}

	Color *ItemGlowPalette::getNormal() const
	{
		return Normal;
	}

	Color *ItemGlowPalette::getMagic() const
	{
		return Magic;
	}

	Color *ItemGlowPalette::getExcellent() const
	{
		return Excellent;
	}

	Color *ItemGlowPalette::getAncient() const
	{
		return Ancient;
	}

	Color *ItemGlowPalette::getLegendary() const
	{
		return Legendary;
	}

	int ItemUiHelper::CalculateMaxDurability(ItemDefinition *def, ItemDatabase::ItemDetails details, bool isStaff)
	{
		// Start with base durability (staffs use MagicDurability, others use BaseDurability)
		int maxDur = isStaff ? def->getMagicDurability() : def->getBaseDurability();

		// Add level bonuses
		int level = details.Level;
		for (int i = 0; i < level; i++)
		{
			if (i >= 14) // Level 15
			{
				maxDur = std::min(maxDur + 8, 255);
			}
			else if (i >= 13) // Level 14
			{
				maxDur = std::min(maxDur + 7, 255);
			}
			else if (i >= 12) // Level 13
			{
				maxDur += 6;
			}
			else if (i >= 11) // Level 12
			{
				maxDur += 5;
			}
			else if (i >= 10) // Level 11
			{
				maxDur += 4;
			}
			else if (i >= 9) // Level 10
			{
				maxDur += 3;
			}
			else if (i >= 4) // Level 5-9
			{
				maxDur += 2;
			}
			else // Level 1-4
			{
				maxDur++;
			}
		}

		// Ancient items: +20 durability
		if (details.IsAncient)
		{
			maxDur += 20;
		}
		// Excellent items (non-wings): +15 durability
		else if (details.IsExcellent && def->getGroup() != 12) // Group 12 = Wings
		{
			maxDur += 15;
		}

		return std::min(maxDur, 255);
	}

	int ItemUiHelper::CalculateDefenseWithLevel(int baseDefense, int level, bool isShield, bool isExcellent, int dropLevel)
	{
		int defense = baseDefense;

		if (defense > 0)
		{
			if (isShield)
			{
				defense += level; // Shields: +level
			}
			else
			{
				if (isExcellent && dropLevel > 0)
				{
					defense += baseDefense * 12 / dropLevel + 4 + dropLevel / 5;
				}
				defense += level * 3; // Non-shields: +level*3
			}
		}

		return defense;
	}

	int ItemUiHelper::CalculateRequirement(int baseRequirement, int level, bool isExcellent, int dropLevel)
	{
		if (baseRequirement == 0)
		{
			return 0;
		}

		int itemLevel = dropLevel;
		if (isExcellent)
		{
			itemLevel += 25; // Excellent adds +25 to ItemLevel for requirements
		}

		return 20 + baseRequirement * (itemLevel + level * 3) * 3 / 100;
	}

	Color *ItemUiHelper::GetItemGlowColor(InventoryItem *item, ItemGlowPalette palette)
	{
		if (item == nullptr ? nullptr : item->getDetails() is nullptr)
		{
			return palette.getNormal();
		}

		if (item->getDetails().IsExcellent)
		{
			return palette.getExcellent();
		}
		if (item->getDetails().IsAncient)
		{
			return palette.getAncient();
		}
		if (item->getDetails().Level >= 9)
		{
			return palette.getLegendary();
		}
		if (item->getDetails().Level >= 5)
		{
			return palette.getMagic();
		}
		return palette.getNormal();
	}

	void ItemUiHelper::DrawItemGlow(SpriteBatch *spriteBatch, Texture2D *pixel, Rectangle *rect, Color *color, int glowSize)
	{
		if (spriteBatch == nullptr || pixel == nullptr)
		{
			return;
		}

		for (int i = glowSize; i > 0; i--)
		{
			float alpha = static_cast<float>(glowSize - i + 1) / glowSize * 0.6f;
			Color *layerColor = color * alpha;

			auto glowRect = new Rectangle(rect->X - i, rect->Y - i, rect->Width + i * 2, rect->Height + i * 2);

			Rectangle tempVar(glowRect->X, glowRect->Y, glowRect->Width, 1);
			spriteBatch->Draw(pixel, &tempVar, layerColor);
			Rectangle tempVar2(glowRect->X, glowRect->Bottom - 1, glowRect->Width, 1);
			spriteBatch->Draw(pixel, &tempVar2, layerColor);
			Rectangle tempVar3(glowRect->X, glowRect->Y, 1, glowRect->Height);
			spriteBatch->Draw(pixel, &tempVar3, layerColor);
			Rectangle tempVar4(glowRect->Right - 1, glowRect->Y, 1, glowRect->Height);
			spriteBatch->Draw(pixel, &tempVar4, layerColor);

			delete glowRect;
		}
	}
}
