#include "SpriteControl.h"

using namespace Client::Main::Controllers;
using namespace Client::Main::Helpers;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Controls::UI
{

	Point *SpriteControl::getTileOffset() const
	{
		return TileOffset;
	}

	void SpriteControl::setTileOffset(Point *value)
	{
		TileOffset = value;
	}

	int SpriteControl::getTileWidth() const
	{
		return TileWidth;
	}

	void SpriteControl::setTileWidth(int value)
	{
		TileWidth = value;
	}

	int SpriteControl::getTileHeight() const
	{
		return TileHeight;
	}

	void SpriteControl::setTileHeight(int value)
	{
		TileHeight = value;
	}

	int SpriteControl::getTileX() const
	{
		return TileX;
	}

	void SpriteControl::setTileX(int value)
	{
		TileX = value;
	}

	int SpriteControl::getTileY() const
	{
		return TileY;
	}

	void SpriteControl::setTileY(int value)
	{
		TileY = value;
	}

	SpriteControl::SpriteControl()
	{
		setAutoViewSize(false);
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: protected override async Task LoadTexture()
	Task *SpriteControl::LoadTexture()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await TextureControl::LoadTexture(); // This loads Texture from TexturePath in TextureControl
		// Only set ViewSize from TileWidth/Height if AutoViewSize is true
		// or if ViewSize wasn't explicitly set to something else (e.g., it's still Point.Zero or matches Tile dimensions).
		// If Texture is null after base.LoadTexture(), TileWidth/Height might be 0, leading to ViewSize(0,0).
		if (getTexture() != nullptr) // Ensure texture is loaded before using TileWidth/Height which might depend on it if not set manually
		{
			if (getTileWidth() > 0 && getTileHeight() > 0)
			{
				// If ViewSize was explicitly set (e.g., new Point(36,29)) and AutoViewSize is false, respect that.
				// Otherwise, if AutoViewSize is true, or ViewSize is still default, use tile dimensions.
				if (getAutoViewSize() || (getViewSize()->X == 0 && getViewSize()->Y == 0) || (getViewSize()->X == getTileWidth() && getViewSize()->Y == getTileHeight()))
				{
					Point tempVar(getTileWidth(), getTileHeight());
					setViewSize(&tempVar);
				}
			}
			// If AutoViewSize is true and TileWidth/Height are not set, TextureControl's base.LoadTexture would have set ViewSize to Texture.Bounds
		}
		else if (getAutoViewSize()) // No texture, and AutoViewSize is true
		{
			setViewSize(Point::Zero);
		}
	}

	void SpriteControl::SetTexture(Texture2D *texture)
	{
		setTexture(texture);
		if (getTexture() != nullptr)
		{
			if (getTileWidth() > 0 && getTileHeight() > 0)
			{
				if (getAutoViewSize() || (getViewSize()->X == 0 && getViewSize()->Y == 0) || (getViewSize()->X == getTileWidth() && getViewSize()->Y == getTileHeight()))
				{
					Point tempVar(getTileWidth(), getTileHeight());
					setViewSize(&tempVar);
				}
			}
			else if (getAutoViewSize())
			{
				Point tempVar2(getTexture()->Width, getTexture()->Height);
				setViewSize(&tempVar2);
			}
			if (getTextureRectangle() == Rectangle::Empty && getTexture() != nullptr)
			{
				Rectangle tempVar3(0, 0, getTexture()->Width, getTexture()->Height);
				setTextureRectangle(&tempVar3);
			}

		}
		else
		{
			setViewSize(Point::Zero);
		}
	}

	void SpriteControl::Update(GameTime *gameTime)
	{
		// Update SourceRectangle for sprite sheet animation only if TileWidth/Height are valid
		if (getTileWidth() > 0 && getTileHeight() > 0)
		{
			Rectangle tempVar(getTileOffset()->X + getTileX() * getTileWidth(), getTileOffset()->Y + getTileY() * getTileHeight(), getTileWidth(), getTileHeight());
			setTextureRectangle(&tempVar);
		}
		else if (getTexture() != nullptr && getTextureRectangle() == Rectangle::Empty) // Ensure TextureRectangle is set if not a spritesheet
		{
			Rectangle tempVar2(0, 0, getTexture()->Width, getTexture()->Height);
			setTextureRectangle(&tempVar2);
		}
		TextureControl::Update(gameTime);
	}

	void SpriteControl::Draw(GameTime *gameTime)
	{
		if (getStatus() != GameControlStatus::Ready || !getVisible() || getTexture() == nullptr)
		{
			return;
		}

		BlendState tempVar = getBlendState();
		auto blend = (tempVar != nullptr) ? tempVar : getBlendState()->NonPremultiplied;
		auto sprite = GraphicsManager::getInstance()->getSprite();

		// If a batch is already begun (e.g., by BaseScene with UiScaler transform),
		// draw directly without creating a new scope to preserve the transform
		if (SpriteBatchScope::getBatchIsBegun())
		{
			sprite->Draw(getTexture(), getDisplayRectangle(), getSourceRectangle(), Color::White * getAlpha());
		}
		else
		{
			// Fallback for when no batch is active
//C# TO C++ CONVERTER NOTE: The following 'using' block is replaced by its C++ equivalent:
//ORIGINAL LINE: using (new SpriteBatchScope(sprite, SpriteSortMode.Deferred, blend, SamplerState.PointClamp))
			{
				SpriteBatchScope tempVar2 = SpriteBatchScope(sprite, SpriteSortMode::Deferred, blend, SamplerState::PointClamp);
				sprite->Draw(getTexture(), getDisplayRectangle(), getSourceRectangle(), Color::White * getAlpha());
			}
		}

		TextureControl::Draw(gameTime);
	}
}
