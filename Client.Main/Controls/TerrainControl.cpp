//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "TerrainControl.h"
#include "TerrainFrameMetrics.h"
#include "DynamicLight.h"
#include "DynamicLightSnapshot.h"
#include "../MuGame.h"
#include "../Models/GameControlStatus.h"

using namespace Client::Data::ATT;
using namespace Client::Data::MAP;
using namespace Client::Main::Controls::Terrain;
using namespace Client::Main::Graphics;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Controls
{

	short TerrainControl::getWorldIndex() const
	{
		return WorldIndex;
	}

	void TerrainControl::setWorldIndex(short value)
	{
		WorldIndex = value;
	}

	Vector3 *TerrainControl::getLightDirection() const
	{
		return LightDirection;
	}

	void TerrainControl::setLightDirection(Vector3 *value)
	{
		LightDirection = value;
	}

	IReadOnlyList<DynamicLight*> *TerrainControl::getDynamicLights() const
	{
		return _lightManager->getDynamicLights();
	}

	IReadOnlyList<DynamicLightSnapshot> *TerrainControl::getActiveLights() const
	{
		return _lightManager->getActiveLights();
	}

	int TerrainControl::getActiveLightsVersion() const
	{
		return _lightManager->getActiveLightsVersion();
	}

	Texture2D *TerrainControl::getHeightMapTexture() const
	{
		return _data == nullptr ? nullptr : _data->getHeightMapTexture();
	}

	std::unordered_map<int, std::wstring> TerrainControl::getTextureMappingFiles() const
	{
		return _data != nullptr ? _data->getTextureMappingFiles() : _pendingTextureMap;
	}

	void TerrainControl::setTextureMappingFiles(const std::unordered_map<int, std::wstring> &value)
	{
		_replaceTextureMapping = true;
		if (_data != nullptr)
		{
			_data->setTextureMappingFiles(value ? value : std::unordered_map<int, std::wstring>());
		}
		else
		{
			_pendingTextureMap = value ? value : std::unordered_map<int, std::wstring>();
		}
	}

	float TerrainControl::getWaterSpeed() const
	{
		return _renderer->getWaterSpeed();
	}

	void TerrainControl::setWaterSpeed(float value)
	{
		_renderer->setWaterSpeed(value);
	}

	float TerrainControl::getDistortionAmplitude() const
	{
		return _renderer->getDistortionAmplitude();
	}

	void TerrainControl::setDistortionAmplitude(float value)
	{
		_renderer->setDistortionAmplitude(value);
	}

	float TerrainControl::getDistortionFrequency() const
	{
		return _renderer->getDistortionFrequency();
	}

	void TerrainControl::setDistortionFrequency(float value)
	{
		_renderer->setDistortionFrequency(value);
	}

	float TerrainControl::getAmbientLight() const
	{
		return _renderer->getAmbientLight();
	}

	void TerrainControl::setAmbientLight(float value)
	{
		_renderer->setAmbientLight(value);
	}

	float TerrainControl::getGrassBrightness() const
	{
		return _grassRenderer->getGrassBrightness();
	}

	void TerrainControl::setGrassBrightness(float value)
	{
		_grassRenderer->setGrassBrightness(value);
	}

	Vector2 *TerrainControl::getWaterFlowDirection() const
	{
		return _renderer->getWaterFlowDirection();
	}

	void TerrainControl::setWaterFlowDirection(Vector2 *value)
	{
		_renderer->setWaterFlowDirection(value);
	}

	std::unordered_set<unsigned char> TerrainControl::getGrassTextureIndices() const
	{
		return _grassRenderer->GrassTextureIndices;
	}

	bool TerrainControl::getIsGpuTerrainLighting() const
	{
		return _renderer == nullptr ? nullptr : _renderer->getIsGpuLightingActive() == true;
	}

	bool TerrainControl::getIsDynamicLightingShaderAvailable() const
	{
		return _renderer == nullptr ? nullptr : _renderer->getIsDynamicLightingShaderAvailable() == true;
	}

	void TerrainControl::ConfigureGrass(float brightness, std::vector<unsigned char> &textureIndices)
	{
		auto oldBrightness = _grassRenderer->getGrassBrightness();
		_grassRenderer->setGrassBrightness(brightness);

		if (textureIndices != nullptr && textureIndices->Length > 0)
		{
			_grassRenderer->GrassTextureIndices->Clear();
			for (auto index : textureIndices)
			{
				_grassRenderer->GrassTextureIndices->Add(index);
			}
		}

		std::wcout << std::wstring::Format(L"[TerrainControl] ConfigureGrass for World{0} - Brightness: {1:F2} → {2:F2}, TextureIndices: [{3}]", getWorldIndex(), oldBrightness, brightness, std::wstring::Join(L", ", (textureIndices != nullptr) ? textureIndices : std::vector<unsigned char> {0})) << std::endl;
	}

	void TerrainControl::ReloadGrassIfNeeded()
	{
		_grassRenderer == nullptr ? nullptr : _grassRenderer->EnsureContentLoaded(getWorldIndex());
	}

	TerrainFrameMetrics *TerrainControl::getFrameMetrics() const
	{
		return FrameMetrics;
	}

	TerrainControl::TerrainControl()
	{
		setAutoViewSize(false);
		Point tempVar(MuGame::getInstance()->getWidth(), MuGame::getInstance()->getHeight());
		setViewSize(&tempVar);
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *TerrainControl::Load()
	{
		_loader = new TerrainLoader(getWorldIndex());

		if (_pendingTextureMap.size() > 0 || _replaceTextureMapping)
		{
			_loader->SetTextureMapping(_pendingTextureMap, _replaceTextureMapping);
		}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		_data = await _loader->LoadAsync();
		_pendingTextureMap.clear();
		_replaceTextureMapping = false;

		if (_data == nullptr)
		{
			setStatus(Models::GameControlStatus::Error);
			return;
		}

		// Initialize sub-systems in order of dependency
		_lightManager = new TerrainLightManager(_data, this);
		_physics = new TerrainPhysics(_data, _lightManager);
		_wind = new WindSimulator(_data);
		_visibility = new TerrainVisibilityManager(_data);
		_grassRenderer = new GrassRenderer(getGraphicsDevice(), _data, _physics, _wind, _lightManager);
		_renderer = new TerrainRenderer(getGraphicsDevice(), _data, _visibility, _lightManager, _grassRenderer);
		_renderer->setWorldIndex(this->getWorldIndex());

		// Post-load processing
		_lightManager->CreateTerrainNormals();
		_lightManager->CreateFinalLightmap(getLightDirection());
		_renderer->CreateHeightMapTexture();

		// Reset grass to defaults before loading world-specific content
		_grassRenderer->LoadContent(getWorldIndex());

		Camera::getInstance()->setAspectRatio(getGraphicsDevice()->Viewport.AspectRatio);

//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await GameControl::Load();
	}


//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
