#pragma once

#include "WorldObject.h"
#include <string>

using namespace Client::Data::Texture;
using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Graphics;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects
{
	class SpriteObject : public WorldObject
	{
	private:
		SpriteBatch *SpriteBatch;
		Texture2D *SpriteTexture;
		TextureData *TextureData;

		float _scaleMix = 1.0f;

	protected:
		SpriteBatch *getSpriteBatch() const;
		void setSpriteBatch(SpriteBatch *value);
		Texture2D *getSpriteTexture() const;
		void setSpriteTexture(Texture2D *value);
		TextureData *getTextureData() const;
		void setTextureData(TextureData *value);

	public:
		virtual std::wstring getTexturePath() const = 0;

		SpriteObject();

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
		Task *Load() override;


		void Draw(GameTime *gameTime) override;

	protected:
		void DrawSprite(Vector3 *projected, float layerDepth);

	public:
		virtual ~SpriteObject();
	};
}
