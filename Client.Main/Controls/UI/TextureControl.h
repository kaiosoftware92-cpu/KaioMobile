#pragma once

#include <string>
#include "stringhelper.h"

using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Controls::UI::Game; // Assuming ExtendedUIControl might be here or in Models
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;
using namespace Microsoft::Extensions::Logging;

namespace Client::Main::Controls::UI
{
	class TextureControl : public ExtendedUIControl // Assuming ExtendedUIControl is your base for UI elements
	{
	private:
		Texture2D *Texture;
		Rectangle *TextureRectangle;
		float Alpha = 1.0f;
		BlendState *BlendState = getBlendState()->AlphaBlend;

	public:
		Texture2D *getTexture() const;
		void setTexture(Texture2D *value);
	private:
		std::wstring _texturePath;
	public:
		Rectangle *getTextureRectangle() const;
		void setTextureRectangle(Rectangle *value);
		virtual Rectangle *getSourceRectangle() const;

		float getAlpha() const;
		void setAlpha(float value);
		std::wstring getTexturePath() const;
		void setTexturePath(const std::wstring &value);
		BlendState *getBlendState() const;
		void setBlendState(BlendState *value);

	private:
		static ILogger *const _logger;

	public:
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Initialize()
		Task *Initialize() override;

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
		Task *Load() override;

		void Draw(GameTime *gameTime) override;

	private:
		void OnChangeTexturePath();

	protected:
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: protected virtual async Task LoadTexture()
		virtual Task *LoadTexture();
	};
}
