#pragma once

//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include <string>
#include <unordered_map>
#include <vector>
#include <iostream>
#include <cmath>
#include <stdexcept>
#include <any>
#include "stringhelper.h"

using namespace Client::Main::Content;
using namespace Client::Main::Graphics;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Content;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Controllers
{
	class GraphicsManager
	{
	private:
		static GraphicsManager *Instance;
		bool IsFXAAEnabled = false;
		bool IsAlphaRGBEnabled = true;
		SpriteBatch *Sprite;
		SpriteFont *Font;
		RenderTarget2D *EffectRenderTarget;
		Texture2D *Pixel;
		AlphaTestEffect *AlphaTestEffectUI;
		AlphaTestEffect *AlphaTestEffect3D;
		BasicEffect *BasicEffect3D;
		BasicEffect *BoundingBoxEffect3D;
		Effect *AlphaRGBEffect;
		Effect *FXAAEffect;
		Effect *GammaCorrectionEffect;
		RenderTarget2D *MainRenderTarget;
		RenderTarget2D *TempTarget1;
		RenderTarget2D *TempTarget2;
		Effect *ShadowEffect;
		Effect *ItemMaterialEffect;
		Effect *MonsterMaterialEffect;
		Effect *DynamicLightingEffect;
		ShadowMapRenderer *ShadowMapRenderer;

		GraphicsDevice *_graphicsDevice;
		ContentManager *_contentManager;

		Texture2D *_pixelTexture;

	public:
		static GraphicsManager *getInstance();
		static void setInstance(GraphicsManager *value);

		GraphicsDevice *getGraphicsDevice() const;

		bool getIsFXAAEnabled() const;
		void setIsFXAAEnabled(bool value);
		bool getIsAlphaRGBEnabled() const;
		void setIsAlphaRGBEnabled(bool value);

		SpriteBatch *getSprite() const;
		void setSprite(SpriteBatch *value);
		SpriteFont *getFont() const;
		void setFont(SpriteFont *value);
		RenderTarget2D *getEffectRenderTarget() const;
		void setEffectRenderTarget(RenderTarget2D *value);
		Texture2D *getPixel() const;
		void setPixel(Texture2D *value);
		AlphaTestEffect *getAlphaTestEffectUI() const;
		void setAlphaTestEffectUI(AlphaTestEffect *value);
		AlphaTestEffect *getAlphaTestEffect3D() const;
		void setAlphaTestEffect3D(AlphaTestEffect *value);
		BasicEffect *getBasicEffect3D() const;
		void setBasicEffect3D(BasicEffect *value);
		BasicEffect *getBoundingBoxEffect3D() const;
		void setBoundingBoxEffect3D(BasicEffect *value);
		Effect *getAlphaRGBEffect() const;
		void setAlphaRGBEffect(Effect *value);
		Effect *getFXAAEffect() const;
		void setFXAAEffect(Effect *value);
		Effect *getGammaCorrectionEffect() const;
		void setGammaCorrectionEffect(Effect *value);

		RenderTarget2D *getMainRenderTarget() const;
		void setMainRenderTarget(RenderTarget2D *value);
		RenderTarget2D *getTempTarget1() const;
		void setTempTarget1(RenderTarget2D *value);
		RenderTarget2D *getTempTarget2() const;
		void setTempTarget2(RenderTarget2D *value);

		Effect *getShadowEffect() const;
		void setShadowEffect(Effect *value);
		Effect *getItemMaterialEffect() const;
		void setItemMaterialEffect(Effect *value);
		Effect *getMonsterMaterialEffect() const;
		void setMonsterMaterialEffect(Effect *value);
		Effect *getDynamicLightingEffect() const;
		void setDynamicLightingEffect(Effect *value);

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
