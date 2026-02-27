#include "PickedItemRenderer.h"
#include "InventoryItem.h"
#include "../../../../MuGame.h"
#include "BmdPreviewRenderer.h"

using namespace Client::Main::Controllers;
using namespace Client::Main::Models;
using namespace Client::Main::Content;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Controls::UI::Game::Inventory
{

	InventoryItem *PickedItemRenderer::getItem() const
	{
		return Item;
	}

	void PickedItemRenderer::setItem(InventoryItem *value)
	{
		Item = value;
	}

	PickedItemRenderer::PickedItemRenderer()
	{
		setVisible(false); // Invisible until an item is picked up
		setInteractive(false); // Does not need its own mouse interaction
		setStatus(GameControlStatus::Ready); // Ready immediately
	}

	void PickedItemRenderer::PickUpItem(InventoryItem *item)
	{
		setItem(item);
		setVisible(true);
		// For now, we draw a rectangle
		if (GraphicsManager::getInstance() != nullptr) // Ensure GraphicsManager is available
		{
			_font = GraphicsManager::getInstance()->getFont(); // Use default font
		}
	}

	void PickedItemRenderer::ReleaseItem()
	{
		setItem(nullptr);
		setVisible(false);
	}

	void PickedItemRenderer::Update(GameTime *gameTime)
	{
		if (!getVisible() || getItem() == nullptr)
		{
			return;
		}

		// Position under the cursor, centered (use virtual coordinates that match UiScaler.SpriteTransform)
		int widthInPixels = getItem()->getDefinition()->getWidth() * SquareWidth;
		int heightInPixels = getItem()->getDefinition()->getHeight() * SquareHeight;

		// UiMouseState.Position is already in virtual coordinates - use directly
		auto mousePos = MuGame::getInstance()->getUiMouseState()->Position;

		setX(mousePos->X - widthInPixels / 2);
		setY(mousePos->Y - heightInPixels / 2);
		Point tempVar(widthInPixels, heightInPixels);
		setViewSize(&tempVar); // Size for drawing
		setControlSize(getViewSize());

		UIControl::Update(gameTime);
	}

	void PickedItemRenderer::Draw(GameTime *gameTime)
	{
		if (!getVisible() || getItem() == nullptr || GraphicsManager::getInstance() == nullptr)
		{
			return;
		}

		// This method should not be called directly - use Draw(SpriteBatch, GameTime) instead
	}

	void PickedItemRenderer::Draw(SpriteBatch *spriteBatch, GameTime *gameTime)
	{
		if (!getVisible() || getItem() == nullptr || spriteBatch == nullptr)
		{
			return;
		}

		Rectangle *destRect = new Rectangle(getX(), getY(), getViewSize()->X, getViewSize()->Y);

		// Try to get the item's texture (avoid generating new BMD previews during drag to prevent flicker)
		Texture2D *itemTexture = nullptr;
		if (!getItem()->getDefinition()->getTexturePath().empty())
		{
			itemTexture = TextureLoader::getInstance()->GetTexture2D(getItem()->getDefinition()->getTexturePath());

			if (itemTexture == nullptr && getItem()->getDefinition()->getTexturePath().EndsWith(L".bmd", StringComparison::OrdinalIgnoreCase))
			{
				// Prefer cached previews to avoid render-target switching during the final draw pass.
				// Try current drag size first (cached), then common UI sizes (inventory 35px, vault 25px), and scale if needed.
				itemTexture = BmdPreviewRenderer::TryGetCachedPreview(getItem(), getViewSize()->X, getViewSize()->Y);
				if (itemTexture == nullptr)
				{
					int invW = getItem()->getDefinition()->getWidth() * InventoryControl::INVENTORY_SQUARE_WIDTH;
					int invH = getItem()->getDefinition()->getHeight() * InventoryControl::INVENTORY_SQUARE_HEIGHT;
					itemTexture = BmdPreviewRenderer::TryGetCachedPreview(getItem(), invW, invH);
				}
				if (itemTexture == nullptr)
				{
					constexpr int VaultCell = 25; // matches VaultControl cell size
					int vW = getItem()->getDefinition()->getWidth() * VaultCell;
					int vH = getItem()->getDefinition()->getHeight() * VaultCell;
					itemTexture = BmdPreviewRenderer::TryGetCachedPreview(getItem(), vW, vH);
				}
				// If still null, skip generating to prevent flicker; fallback rectangle will be drawn this frame.
			}
		}

		if (itemTexture != nullptr)
		{
			// Draw the actual item texture with slight transparency to show it's being dragged
			spriteBatch->Draw(itemTexture, destRect, Color::White * 0.9f);
		}
		else
		{
			// Fallback to colored rectangle
			auto pixel = GraphicsManager::getInstance()->getPixel();
			spriteBatch->Draw(pixel, destRect, Color::DarkGoldenrod * 0.8f);
		}

		// Draw quantity for stackable items (BaseDurability = 0 and MagicDurability = 0 means it's stackable)
		if (getItem()->getDefinition()->getBaseDurability() == 0 && getItem()->getDefinition()->getMagicDurability() == 0 && getItem()->getDurability() > 1 && _font != nullptr)
		{
			std::wstring quantityText = std::to_wstring(getItem()->getDurability());
			Vector2 *textSize = _font->MeasureString(quantityText);
			float textScale = 0.4f; // Small text
			Vector2 *scaledTextSize = textSize * textScale;

			// Position in upper right corner of the item
			Vector2 *textPosition = new Vector2(destRect->Right - scaledTextSize->X - 2, destRect->Y + 2);

			// Draw black outline for readability
			Color *outlineColor = Color::Black;
			for (int dx = -1; dx <= 1; dx++)
			{
				for (int dy = -1; dy <= 1; dy++)
				{
					if (dx != 0 || dy != 0) // Skip center
					{
						Vector2 tempVar(dx, dy);
						spriteBatch->DrawString(_font, quantityText, textPosition + &tempVar, outlineColor, 0.0f, Vector2::Zero, textScale, SpriteEffects::None, 0.0f);
					}
				}
			}

			// Draw main text in pale yellow
			Color *quantityColor = new Color(255, 255, 180); // Pale yellow
			spriteBatch->DrawString(_font, quantityText, textPosition, quantityColor, 0.0f, Vector2::Zero, textScale, SpriteEffects::None, 0.0f);

//C# TO C++ CONVERTER TODO TASK: A 'delete quantityColor' statement was not added since quantityColor was passed to a method or constructor. Handle memory management manually.
//C# TO C++ CONVERTER TODO TASK: A 'delete textPosition' statement was not added since textPosition was passed to a method or constructor. Handle memory management manually.
		}

//C# TO C++ CONVERTER TODO TASK: A 'delete destRect' statement was not added since destRect was passed to a method or constructor. Handle memory management manually.
	}
}
