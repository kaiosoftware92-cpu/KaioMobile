#pragma once

#include "../../UIControl.h"
#include "InventoryControl.h"
#include <string>

//C# TO C++ CONVERTER NOTE: Forward class declarations:
class InventoryItem;

using namespace Client::Main::Controllers;
using namespace Client::Main::Models; // For GameControlStatus
using namespace Client::Main::Content; // For TextureLoader
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Controls::UI::Game::Inventory
{
	class PickedItemRenderer : public UIControl // Inherits from UIControl for consistency, although it won't be in the hierarchy
	{
	private:
		InventoryItem *Item;

	public:
		virtual ~PickedItemRenderer()
		{
			delete _font;
		}

		InventoryItem *getItem() const;
		void setItem(InventoryItem *value);
	private:
		SpriteFont *_font;

		// Slot dimensions for scaling the item "icon"
		static constexpr int SquareWidth = InventoryControl::INVENTORY_SQUARE_WIDTH;
		static constexpr int SquareHeight = InventoryControl::INVENTORY_SQUARE_HEIGHT;

	public:
		PickedItemRenderer();

		void PickUpItem(InventoryItem *item);

		void ReleaseItem();

		void Update(GameTime *gameTime) override;

		void Draw(GameTime *gameTime) override;

		void Draw(SpriteBatch *spriteBatch, GameTime *gameTime);
	};
}
