#pragma once

#include "TextureControl.h"

using namespace Client::Main::Controllers;
using namespace Client::Main::Helpers;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Controls::UI
{
	class SpriteControl : public TextureControl
	{
	private:
		Point *TileOffset;
		int TileWidth = 0;
		int TileHeight = 0;
		int TileX = 0;
		int TileY = 0;

	public:
		Point *getTileOffset() const;
		void setTileOffset(Point *value);
		int getTileWidth() const;
		void setTileWidth(int value);
		int getTileHeight() const;
		void setTileHeight(int value);
		int getTileX() const;
		void setTileX(int value);
		int getTileY() const;
		void setTileY(int value);

		SpriteControl();

	protected:
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: protected override async Task LoadTexture()
		Task *LoadTexture() override;


	public:
		void SetTexture(Texture2D *texture);

		void Update(GameTime *gameTime) override;

		void Draw(GameTime *gameTime) override;
	};
}
