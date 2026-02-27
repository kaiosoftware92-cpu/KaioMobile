#pragma once

#include <string>
#include <optional>

//C# TO C++ CONVERTER NOTE: Forward class declarations:
class InventoryItem;

using namespace Client::Main::Content;
using namespace Client::Main::Controls::UI::Game::Inventory;
using namespace Client::Main::Helpers;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Controls::UI::Game::Common
{
	/// <summary>
	/// Small pulsing shine overlay for inventory-like grids to highlight jewels.
	/// </summary>
	class JewelShineOverlay final
	{
	private:
		static const std::wstring TexturePath;
		static constexpr float CycleSeconds = 3.4f;
		static constexpr float FlashSeconds = 0.6f;
		static constexpr float MinAlpha = 0.2f;
		static constexpr float MaxAlpha = 0.85f;
		static constexpr float BaseScale = 0.15f;
		static constexpr float ScaleJitter = 0.2f;

		static Texture2D *_texture;

	public:
		static bool ShouldShine(InventoryItem *item);

		static void Draw(SpriteBatch *spriteBatch, InventoryItem *item, Rectangle *rect, GameTime *gameTime, float alpha = 1.0f);

	private:
		static Texture2D *EnsureTexture();

	public:
		static void DrawBatch(SpriteBatch *spriteBatch, IReadOnlyList<(InventoryItem Item, Rectangle Rect)*> *entries, GameTime *gameTime, float alpha, std::optional<Matrix*> &transform = std::nullopt);
	};
}
