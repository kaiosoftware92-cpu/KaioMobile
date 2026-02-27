#pragma once

#include <string>
#include <functional>
#include "stringhelper.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
class InventoryItem;

using namespace Client::Main::Content;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Controls::UI::Game::Common
{
	class ItemGridRenderHelper final
	{
	public:
		static Point *GetSlotAtScreenPosition(Rectangle *displayRect, Rectangle *gridRect, int columns, int rows, int squareWidth, int squareHeight, Point *screenPos);

		static void DrawGridOverlays(SpriteBatch *spriteBatch, Texture2D *pixel, Rectangle *displayRect, Rectangle *gridRect, InventoryItem *hoveredItem, Point *hoveredSlot, int squareWidth, int squareHeight, Color *slotHover, Color *accent, float alpha);

		static void DrawItemStackCount(SpriteBatch *spriteBatch, SpriteFont *font, Rectangle *rect, int quantity, Color *textColor, float alpha);

		static void DrawItemLevelBadge(SpriteBatch *spriteBatch, Texture2D *pixel, SpriteFont *font, Rectangle *rect, int level, std::function<Color*(int)> levelColorSelector, Color *shadowColor);

		static void DrawItemPlaceholder(SpriteBatch *spriteBatch, Texture2D *pixel, SpriteFont *font, Rectangle *rect, InventoryItem *item, Color *bgColor, Color *textColor);
	};
}
