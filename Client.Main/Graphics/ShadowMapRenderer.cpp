//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "ShadowMapRenderer.h"
#include "SunCycleManager.h"
#include "Camera.h"

using namespace Client::Main::Controllers;
using namespace Client::Main::Controls;
using namespace Client::Main::Models;
using namespace Client::Main::Objects;
using namespace Client::Main::Objects::Player;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Graphics
{

	Matrix *ShadowMapRenderer::getLightView() const
	{
		return LightView;
	}

	void ShadowMapRenderer::setLightView(Matrix *value)
	{
		LightView = value;
	}

	Matrix *ShadowMapRenderer::getLightProjection() const
	{
		return LightProjection;
	}

	void ShadowMapRenderer::setLightProjection(Matrix *value)
	{
		LightProjection = value;
	}

	Matrix *ShadowMapRenderer::getLightViewProjection() const
	{
		return LightViewProjection;
	}

	void ShadowMapRenderer::setLightViewProjection(Matrix *value)
	{
		LightViewProjection = value;
	}

	Vector3 *ShadowMapRenderer::getLightDirection() const
	{
		return LightDirection;
	}

	void ShadowMapRenderer::setLightDirection(Vector3 *value)
	{
		LightDirection = value;
	}

	RenderTarget2D *ShadowMapRenderer::getShadowMap() const
	{
		return _shadowMap;
	}

	bool ShadowMapRenderer::getIsReady() const
	{
		return _shadowMap != nullptr && Constants::ENABLE_SHADOW_MAPPING && Constants::SUN_ENABLED && !(Constants::ENABLE_DAY_NIGHT_CYCLE && SunCycleManager::getIsNight());
	}

//C# TO C++ CONVERTER TODO TASK: Throw expressions are not converted by C# to C++ Converter:
//ORIGINAL LINE: public ShadowMapRenderer(GraphicsDevice graphicsDevice)
	ShadowMapRenderer::ShadowMapRenderer(GraphicsDevice *graphicsDevice) : _graphicsDevice((graphicsDevice != nullptr) ? graphicsDevice : throw std::invalid_argument("graphicsDevice"))
	{
		EnsureRenderTarget();
	}

	ShadowMapRenderer::~ShadowMapRenderer()
	{
		delete _graphicsDevice;
		delete _shadowMap;
		delete _lightFrustum;
		delete _lastCameraPosition;
		delete _lastCameraTarget;
		_shadowMap == nullptr ? nullptr : _shadowMap->Dispose();
		_shadowMap = nullptr;
	}

	void ShadowMapRenderer::EnsureRenderTarget()
	{
		int targetSize = std::max(256, Constants::SHADOW_MAP_SIZE);
		if (_shadowMap != nullptr && _shadowMap->Width == targetSize && !_shadowMap->IsDisposed)
		{
			return;
		}

		_shadowMap == nullptr ? nullptr : _shadowMap->Dispose();

		// Prefer half-float to cut bandwidth; fall back to full float if unsupported
		SurfaceFormat *desiredFormat = SurfaceFormat::HalfSingle;
		try
		{
			_shadowMap = new RenderTarget2D(_graphicsDevice, targetSize, targetSize, false, desiredFormat, DepthFormat::Depth24Stencil8, 0, RenderTargetUsage::DiscardContents);
		}
		catch (...)
		{
			desiredFormat = SurfaceFormat::Single;
			_shadowMap = new RenderTarget2D(_graphicsDevice, targetSize, targetSize, false, desiredFormat, DepthFormat::Depth24Stencil8, 0, RenderTargetUsage::DiscardContents);
		}
		_forceRender = true; // make sure the new target is populated before reuse
	}

	void ShadowMapRenderer::RenderShadowMap(WorldControl *world)
	{
		if (world == nullptr || !world->EnableShadows || !Constants::ENABLE_SHADOW_MAPPING || !Constants::SUN_ENABLED)
		{
			return;
		}

		// Skip shadow rendering at night when day-night cycle is active
		if (Constants::ENABLE_DAY_NIGHT_CYCLE && SunCycleManager::getIsNight())
		{
			return;
		}

		auto camera = Camera::getInstance();
		if (camera == nullptr)
		{
			return;
		}

		_frameCounter++;
		int updateInterval = std::max(1, Constants::SHADOW_UPDATE_INTERVAL);

		EnsureRenderTarget();

		float shadowDistance = ComputeShadowDistance(camera);
		bool cameraChanged = HasCameraChanged(camera, shadowDistance);
		float frustumGuardBand = std::max(5.0f, shadowDistance * 0.01f);

		// Always update when camera/light range changed; otherwise respect interval for static views
		if (!_forceRender && !cameraChanged && _frameCounter % updateInterval != 0)
		{
			return;
		}

		UpdateLightMatrices(camera, shadowDistance);
		_lastCameraPosition = camera->getPosition();
		_lastCameraTarget = camera->getTarget();
		_forceRender = false;
		_lightFrustum->Matrix = getLightViewProjection();
		auto lightFrustum = _lightFrustum;

		auto shadowEffect = GraphicsManager::getInstance()->getDynamicLightingEffect();
		if (shadowEffect == nullptr || _shadowMap == nullptr)
		{
			return;
		}

		auto previousTargets = _graphicsDevice->GetRenderTargets();
		auto previousViewport = _graphicsDevice->Viewport;

		try
		{
			_graphicsDevice->SetRenderTarget(_shadowMap);
			_graphicsDevice->Viewport = new Viewport(0, 0, _shadowMap->Width, _shadowMap->Height);
			_graphicsDevice->Clear(ClearOptions::Target | ClearOptions::DepthBuffer, Color::White, 1.0f, 0);

			shadowEffect->CurrentTechnique = shadowEffect->Techniques[L"ShadowCaster"];
			shadowEffect->Parameters[L"LightViewProjection"] == nullptr ? nullptr : shadowEffect->Parameters[L"LightViewProjection"].SetValue(getLightViewProjection());
			Vector2 tempVar(1.0f / _shadowMap->Width, 1.0f / _shadowMap->Height);
			shadowEffect->Parameters[L"ShadowMapTexelSize"] == nullptr ? nullptr : shadowEffect->Parameters[L"ShadowMapTexelSize"].SetValue(&tempVar);
			shadowEffect->Parameters[L"ShadowBias"] == nullptr ? nullptr : shadowEffect->Parameters[L"ShadowBias"].SetValue(Constants::SHADOW_BIAS);
			shadowEffect->Parameters[L"ShadowNormalBias"] == nullptr ? nullptr : shadowEffect->Parameters[L"ShadowNormalBias"].SetValue(Constants::SHADOW_NORMAL_BIAS);
			shadowEffect->Parameters[L"SunDirection"] == nullptr ? nullptr : shadowEffect->Parameters[L"SunDirection"].SetValue(getLightDirection());

			// Terrain as caster
			world->getTerrain() == nullptr ? nullptr : world->getTerrain()->RenderShadowMap(shadowEffect, getLightViewProjection());

			// Collect and sort shadow casters by distance (closest first for best quality)
			float maxDistanceSq = Constants::SHADOW_DISTANCE * Constants::SHADOW_DISTANCE;
			Vector3 *focus = Camera::getInstance()->getTarget();
			if (focus == Vector3::Zero)
			{
				focus = Camera::getInstance()->getPosition();
			}

			_casterCandidates.clear();
			auto snapshot = world->getObjects()->GetSnapshot();
			for (int i = 0; i < snapshot->Count; i++)
			{
//C# TO C++ CONVERTER TODO TASK: C++ has no equivalent to C# pattern variables in 'is' expressions:
//ORIGINAL LINE: if (snapshot[i] is not ModelObject model)
				if (dynamic_cast<not_Keyword*>(snapshot[i]) != nullptr ModelObject model)
				{
					continue;
				}

				if (!model->Visible || model->Status == GameControlStatus::Disposed || !model::RenderShadow)
				{
					continue;
				}


//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
