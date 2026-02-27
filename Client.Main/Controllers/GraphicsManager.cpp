//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "GraphicsManager.h"
#include "../Constants.h"
#include "../MuGame.h"
#include "UiScaler.h"

using namespace Client::Main::Content;
using namespace Client::Main::Graphics;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Content;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Controllers
{

GraphicsManager *GraphicsManager::Instance = new GraphicsManager();

	GraphicsManager *GraphicsManager::getInstance()
	{
		return Instance;
	}

	void GraphicsManager::setInstance(GraphicsManager *value)
	{
		Instance = value;
	}

	GraphicsDevice *GraphicsManager::getGraphicsDevice() const
	{
		return _graphicsDevice;
	}

	bool GraphicsManager::getIsFXAAEnabled() const
	{
		return IsFXAAEnabled;
	}

	void GraphicsManager::setIsFXAAEnabled(bool value)
	{
		IsFXAAEnabled = value;
	}

	bool GraphicsManager::getIsAlphaRGBEnabled() const
	{
		return IsAlphaRGBEnabled;
	}

	void GraphicsManager::setIsAlphaRGBEnabled(bool value)
	{
		IsAlphaRGBEnabled = value;
	}

	SpriteBatch *GraphicsManager::getSprite() const
	{
		return Sprite;
	}

	void GraphicsManager::setSprite(SpriteBatch *value)
	{
		Sprite = value;
	}

	SpriteFont *GraphicsManager::getFont() const
	{
		return Font;
	}

	void GraphicsManager::setFont(SpriteFont *value)
	{
		Font = value;
	}

	RenderTarget2D *GraphicsManager::getEffectRenderTarget() const
	{
		return EffectRenderTarget;
	}

	void GraphicsManager::setEffectRenderTarget(RenderTarget2D *value)
	{
		EffectRenderTarget = value;
	}

	Texture2D *GraphicsManager::getPixel() const
	{
		return Pixel;
	}

	void GraphicsManager::setPixel(Texture2D *value)
	{
		Pixel = value;
	}

	AlphaTestEffect *GraphicsManager::getAlphaTestEffectUI() const
	{
		return AlphaTestEffectUI;
	}

	void GraphicsManager::setAlphaTestEffectUI(AlphaTestEffect *value)
	{
		AlphaTestEffectUI = value;
	}

	AlphaTestEffect *GraphicsManager::getAlphaTestEffect3D() const
	{
		return AlphaTestEffect3D;
	}

	void GraphicsManager::setAlphaTestEffect3D(AlphaTestEffect *value)
	{
		AlphaTestEffect3D = value;
	}

	BasicEffect *GraphicsManager::getBasicEffect3D() const
	{
		return BasicEffect3D;
	}

	void GraphicsManager::setBasicEffect3D(BasicEffect *value)
	{
		BasicEffect3D = value;
	}

	BasicEffect *GraphicsManager::getBoundingBoxEffect3D() const
	{
		return BoundingBoxEffect3D;
	}

	void GraphicsManager::setBoundingBoxEffect3D(BasicEffect *value)
	{
		BoundingBoxEffect3D = value;
	}

	Effect *GraphicsManager::getAlphaRGBEffect() const
	{
		return AlphaRGBEffect;
	}

	void GraphicsManager::setAlphaRGBEffect(Effect *value)
	{
		AlphaRGBEffect = value;
	}

	Effect *GraphicsManager::getFXAAEffect() const
	{
		return FXAAEffect;
	}

	void GraphicsManager::setFXAAEffect(Effect *value)
	{
		FXAAEffect = value;
	}

	Effect *GraphicsManager::getGammaCorrectionEffect() const
	{
		return GammaCorrectionEffect;
	}

	void GraphicsManager::setGammaCorrectionEffect(Effect *value)
	{
		GammaCorrectionEffect = value;
	}

	RenderTarget2D *GraphicsManager::getMainRenderTarget() const
	{
		return MainRenderTarget;
	}

	void GraphicsManager::setMainRenderTarget(RenderTarget2D *value)
	{
		MainRenderTarget = value;
	}

	RenderTarget2D *GraphicsManager::getTempTarget1() const
	{
		return TempTarget1;
	}

	void GraphicsManager::setTempTarget1(RenderTarget2D *value)
	{
		TempTarget1 = value;
	}

	RenderTarget2D *GraphicsManager::getTempTarget2() const
	{
		return TempTarget2;
	}

	void GraphicsManager::setTempTarget2(RenderTarget2D *value)
	{
		TempTarget2 = value;
	}

	Effect *GraphicsManager::getShadowEffect() const
	{
		return ShadowEffect;
	}

	void GraphicsManager::setShadowEffect(Effect *value)
	{
		ShadowEffect = value;
	}

	Effect *GraphicsManager::getItemMaterialEffect() const
	{
		return ItemMaterialEffect;
	}

	void GraphicsManager::setItemMaterialEffect(Effect *value)
	{
		ItemMaterialEffect = value;
	}

	Effect *GraphicsManager::getMonsterMaterialEffect() const
	{
		return MonsterMaterialEffect;
	}

	void GraphicsManager::setMonsterMaterialEffect(Effect *value)
	{
		MonsterMaterialEffect = value;
	}

	Effect *GraphicsManager::getDynamicLightingEffect() const
	{
		return DynamicLightingEffect;
	}

	void GraphicsManager::setDynamicLightingEffect(Effect *value)
	{
		DynamicLightingEffect = value;
	}

	ShadowMapRenderer *GraphicsManager::getShadowMapRenderer() const
	{
		return ShadowMapRenderer;
	}

	void GraphicsManager::setShadowMapRenderer(ShadowMapRenderer *value)
	{
		ShadowMapRenderer = value;
	}

std::unordered_map<(float bias, CullMode cull)*, RasterizerState*> GraphicsManager::_rasterizerCache;
DepthStencilState *const GraphicsManager::ReadOnlyDepth = new DepthStencilState {DepthBufferEnable = true, DepthBufferWriteEnable = false};

	void GraphicsManager::Init(GraphicsDevice *graphicsDevice, ContentManager *content)
	{

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
