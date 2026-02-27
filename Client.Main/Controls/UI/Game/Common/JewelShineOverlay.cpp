#include "JewelShineOverlay.h"
#include "../Inventory/InventoryItem.h"

using namespace Client::Main::Content;
using namespace Client::Main::Controls::UI::Game::Inventory;
using namespace Client::Main::Helpers;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Controls::UI::Game::Common
{

const std::wstring JewelShineOverlay::TexturePath = L"Effect/Shiny05.jpg";
Texture2D *JewelShineOverlay::_texture;

	bool JewelShineOverlay::ShouldShine(InventoryItem *item)
	{
		return item == nullptr ? nullptr : (item->getDefinition() == nullptr ? nullptr : (item->getDefinition()->getName() == L"" ? nullptr : item->getDefinition()->getName().StartsWith(L"Jewel of", StringComparison::OrdinalIgnoreCase))) == true;
	}

	void JewelShineOverlay::Draw(SpriteBatch *spriteBatch, InventoryItem *item, Rectangle *rect, GameTime *gameTime, float alpha)
	{
		if (spriteBatch == nullptr || !ShouldShine(item))
		{
			return;
		}

		auto tex = EnsureTexture();
		if (tex == nullptr)
		{
			return;
		}

		float time = static_cast<float>(gameTime == nullptr ? nullptr : (gameTime->TotalGameTime.TotalSeconds != nullptr) ? gameTime->TotalGameTime.TotalSeconds : 0);
		float seed = ((item == nullptr ? nullptr : ((item->getDefinition() == nullptr ? nullptr : item->getDefinition()->getId()) != nullptr) ? (item->getDefinition() == nullptr ? nullptr : item->getDefinition()->getId()) : 0) * 0.31f) + ((item == nullptr ? nullptr : ((item->getDetails().Level) != nullptr) ? item->getDetails().Level : 0) * 0.17f);
		float phase = (time + seed) % CycleSeconds;
		if (phase > FlashSeconds)
		{
			return;
		}

		float normalized = phase / FlashSeconds;
		float fade = normalized < 0.5f ? normalized * 2.0f : (1.0f - normalized) * 2.0f;
		float intensity = MathHelper::Lerp(MinAlpha, MaxAlpha, fade) * alpha;

		float fitScale = MathF::Min(rect->Width / static_cast<float>(tex->Width), rect->Height / static_cast<float>(tex->Height));
		float scale = (BaseScale + ScaleJitter * fade) * fitScale;

		Vector2 *center = new Vector2(rect->X + rect->Width * 0.5f, rect->Y + rect->Height * 0.5f);
		Vector2 *origin = new Vector2(tex->Width * 0.5f, tex->Height * 0.5f);
		float rotation = (time + seed) * 1.9f;

		spriteBatch->Draw(tex, center, nullptr, Color::White * intensity, rotation, origin, scale, SpriteEffects::None, 0.0f);

//C# TO C++ CONVERTER TODO TASK: A 'delete origin' statement was not added since origin was passed to a method or constructor. Handle memory management manually.
//C# TO C++ CONVERTER TODO TASK: A 'delete center' statement was not added since center was passed to a method or constructor. Handle memory management manually.
	}

	Texture2D *JewelShineOverlay::EnsureTexture()
	{
		if (_texture != nullptr)
		{
			return _texture;
		}

		_texture = TextureLoader::getInstance()->GetTexture2D(TexturePath);
		return _texture;
	}

	void JewelShineOverlay::DrawBatch(SpriteBatch *spriteBatch, IReadOnlyList<(InventoryItem Item, Rectangle Rect)*> *entries, GameTime *gameTime, float alpha, std::optional<Matrix*> &transform)
	{
		if (entries == nullptr || entries->Count == 0 || spriteBatch == nullptr)
		{
			return;
		}

//C# TO C++ CONVERTER NOTE: The following 'using' block is replaced by its C++ equivalent:
//ORIGINAL LINE: using var scope = new SpriteBatchScope(spriteBatch, SpriteSortMode.Deferred, BlendState.Additive, SamplerState.PointClamp, DepthStencilState.None, RasterizerState.CullNone, effect: null, transform: transform ?? Matrix.Identity);
		{
			auto scope = SpriteBatchScope(spriteBatch, SpriteSortMode::Deferred, BlendState::Additive, SamplerState::PointClamp, DepthStencilState::None, RasterizerState::CullNone, nullptr, transform ? transform : Matrix::Identity);;
        
			for (int i = 0; i < entries->Count; i++)
			{
//C# TO C++ CONVERTER NOTE: The following 'decomposition declaration' requires C++17:
//ORIGINAL LINE: var(item, rect) = entries[i];
				auto [item, rect] = entries[i];
				Draw(spriteBatch, item, rect, gameTime, alpha);
			}
		}
	}
}
