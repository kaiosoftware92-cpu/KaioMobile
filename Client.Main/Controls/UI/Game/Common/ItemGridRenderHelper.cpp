#include "ItemGridRenderHelper.h"
#include "../Inventory/InventoryItem.h"

using namespace Client::Main::Content;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Controls::UI::Game::Common
{

	Point *ItemGridRenderHelper::GetSlotAtScreenPosition(Rectangle *displayRect, Rectangle *gridRect, int columns, int rows, int squareWidth, int squareHeight, Point *screenPos)
	{
		Point *gridOrigin = new Point(displayRect->X + gridRect->X, displayRect->Y + gridRect->Y);
		int localX = screenPos->X - gridOrigin->X;
		int localY = screenPos->Y - gridOrigin->Y;

		if (localX < 0 || localY < 0)
		{
			delete gridOrigin;
			return new Point(-1, -1);
		}

		int slotX = localX / squareWidth;
		int slotY = localY / squareHeight;

		if (slotX < 0 || slotX >= columns || slotY < 0 || slotY >= rows)
		{
			delete gridOrigin;
			return new Point(-1, -1);
		}

		delete gridOrigin;
		return new Point(slotX, slotY);
	}

	void ItemGridRenderHelper::DrawGridOverlays(SpriteBatch *spriteBatch, Texture2D *pixel, Rectangle *displayRect, Rectangle *gridRect, InventoryItem *hoveredItem, Point *hoveredSlot, int squareWidth, int squareHeight, Color *slotHover, Color *accent, float alpha)
	{
		if (pixel == nullptr)
		{
			return;
		}

		Point *gridOrigin = new Point(displayRect->X + gridRect->X, displayRect->Y + gridRect->Y);

		if (hoveredSlot->X >= 0)
		{
			auto rect = new Rectangle(gridOrigin->X + hoveredSlot->X * squareWidth, gridOrigin->Y + hoveredSlot->Y * squareHeight, squareWidth, squareHeight);
			spriteBatch->Draw(pixel, rect, slotHover * alpha);

//C# TO C++ CONVERTER TODO TASK: A 'delete rect' statement was not added since rect was passed to a method or constructor. Handle memory management manually.
		}

		if (hoveredItem != nullptr)
		{
			for (int y = 0; y < hoveredItem->getDefinition()->getHeight(); y++)
			{
				for (int x = 0; x < hoveredItem->getDefinition()->getWidth(); x++)
				{
					int sx = hoveredItem->getGridPosition()->X + x;
					int sy = hoveredItem->getGridPosition()->Y + y;

					if (sx == hoveredSlot->X && sy == hoveredSlot->Y)
					{
						continue;
					}

					auto rect = new Rectangle(gridOrigin->X + sx * squareWidth, gridOrigin->Y + sy * squareHeight, squareWidth, squareHeight);
					spriteBatch->Draw(pixel, rect, accent * 0.25f * alpha);

//C# TO C++ CONVERTER TODO TASK: A 'delete rect' statement was not added since rect was passed to a method or constructor. Handle memory management manually.
				}
			}
		}

		delete gridOrigin;
	}

	void ItemGridRenderHelper::DrawItemStackCount(SpriteBatch *spriteBatch, SpriteFont *font, Rectangle *rect, int quantity, Color *textColor, float alpha)
	{
		if (font == nullptr)
		{
			return;
		}
		std::wstring text = std::to_wstring(quantity);
		constexpr float scale = 0.38f;
		Vector2 *size = font->MeasureString(text) * scale;
		Vector2 *pos = new Vector2(rect->Right - size->X - 2, rect->Y + 2);

		for (int dx = -1; dx <= 1; dx++)
		{
			for (int dy = -1; dy <= 1; dy++)
			{
				if (dx == 0 && dy == 0)
				{
					continue;
				}
				Vector2 tempVar(dx, dy);
				spriteBatch->DrawString(font, text, pos + &tempVar, Color::Black * alpha, 0.0f, Vector2::Zero, scale, SpriteEffects::None, 0.0f);
			}
		}

		spriteBatch->DrawString(font, text, pos, textColor * alpha, 0.0f, Vector2::Zero, scale, SpriteEffects::None, 0.0f);

//C# TO C++ CONVERTER TODO TASK: A 'delete pos' statement was not added since pos was passed to a method or constructor. Handle memory management manually.
	}

	void ItemGridRenderHelper::DrawItemLevelBadge(SpriteBatch *spriteBatch, Texture2D *pixel, SpriteFont *font, Rectangle *rect, int level, std::function<Color*(int)> levelColorSelector, Color *shadowColor)
	{
		if (font == nullptr || level <= 0 || pixel == nullptr)
		{
			return;
		}

		std::wstring text = StringHelper::formatSimple(L"+{0}", level);
		constexpr float scale = 0.30f;

		Vector2 *textSize = font->MeasureString(text) * scale;
		Vector2 *pos = new Vector2(rect->X + 2, rect->Bottom - textSize->Y - 2);

		Color *levelColor = levelColorSelector(level);

		auto bgRect = new Rectangle(static_cast<int>(pos->X) - 2, static_cast<int>(pos->Y) - 1, static_cast<int>(textSize->X) + 4, static_cast<int>(textSize->Y) + 2);
		spriteBatch->Draw(pixel, bgRect, shadowColor);

		spriteBatch->DrawString(font, text, pos + Vector2::One, Color::Black * 0.8f, 0.0f, Vector2::Zero, scale, SpriteEffects::None, 0.0f);
		spriteBatch->DrawString(font, text, pos, levelColor, 0.0f, Vector2::Zero, scale, SpriteEffects::None, 0.0f);

//C# TO C++ CONVERTER TODO TASK: A 'delete bgRect' statement was not added since bgRect was passed to a method or constructor. Handle memory management manually.
//C# TO C++ CONVERTER TODO TASK: A 'delete pos' statement was not added since pos was passed to a method or constructor. Handle memory management manually.
	}

	void ItemGridRenderHelper::DrawItemPlaceholder(SpriteBatch *spriteBatch, Texture2D *pixel, SpriteFont *font, Rectangle *rect, InventoryItem *item, Color *bgColor, Color *textColor)
	{
		if (pixel == nullptr)
		{
			return;
		}

		spriteBatch->Draw(pixel, rect, bgColor);

		if (font != nullptr && item->getDefinition()->getName() != L"")
		{
			std::wstring shortName = item->getDefinition()->getName().length() > 5 ? item->getDefinition()->getName()[..5] + L".." : item->getDefinition()->getName();

			float scale = 0.24f;
			Vector2 *size = font->MeasureString(shortName) * scale;
			Vector2 *pos = new Vector2(rect->X + (rect->Width - size->X) / 2, rect->Y + (rect->Height - size->Y) / 2);

			spriteBatch->DrawString(font, shortName, pos, textColor, 0.0f, Vector2::Zero, scale, SpriteEffects::None, 0.0f);

//C# TO C++ CONVERTER TODO TASK: A 'delete pos' statement was not added since pos was passed to a method or constructor. Handle memory management manually.
		}
	}
}
