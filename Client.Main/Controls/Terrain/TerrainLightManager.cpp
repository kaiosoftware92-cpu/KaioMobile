//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "TerrainLightManager.h"
#include "../DynamicLight.h"
#include "../DynamicLightSnapshot.h"
#include "TerrainData.h"
#include "../GameControl.h"

using namespace Client::Main::Scenes;
using namespace Client::Main::Controls;
using namespace Client::Main::Graphics;
using namespace Client::Main::Core::Utilities;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Controls::Terrain
{

	IReadOnlyList<DynamicLight*> *TerrainLightManager::getDynamicLights() const
	{
		return _dynamicLights;
	}

	IReadOnlyList<DynamicLightSnapshot> *TerrainLightManager::getActiveLights() const
	{
		return _activeLights;
	}

	int TerrainLightManager::getActiveLightsVersion() const
	{
		return _activeLightsVersion;
	}

	TerrainLightManager::TerrainLightManager(TerrainData *data, GameControl *parent) : _data(data), _parent(parent)
	{

		// Initialize light grid
		for (int y = 0; y < LightGridSize; y++)
		{
			for (int x = 0; x < LightGridSize; x++)
			{
				_lightGrid[x][y] = std::vector<int>(4);
			}
		}
	}

	void TerrainLightManager::AddDynamicLight(DynamicLight *light)
	{
		_dynamicLights.push_back(light);
		InvalidateLightCache();
	}

	void TerrainLightManager::RemoveDynamicLight(DynamicLight *light)
	{
		_dynamicLights.Remove(light);
		InvalidateLightCache();
	}

	void TerrainLightManager::CreateTerrainNormals()
	{
		_data->setNormals(std::vector<Vector3*>(Constants::TERRAIN_SIZE * Constants::TERRAIN_SIZE));
		for (int y = 0; y < Constants::TERRAIN_SIZE; y++)
		{
			for (int x = 0; x < Constants::TERRAIN_SIZE; x++)
			{
				int i = GetTerrainIndex(x, y);
				auto v1 = new Vector3((x + 1) * Constants::TERRAIN_SCALE, y * Constants::TERRAIN_SCALE, _data->getHeightMap()[GetTerrainIndexRepeat(x + 1, y)]->R);
				auto v2 = new Vector3((x + 1) * Constants::TERRAIN_SCALE, (y + 1) * Constants::TERRAIN_SCALE, _data->getHeightMap()[GetTerrainIndexRepeat(x + 1, y + 1)]->R);
				auto v3 = new Vector3(x * Constants::TERRAIN_SCALE, (y + 1) * Constants::TERRAIN_SCALE, _data->getHeightMap()[GetTerrainIndexRepeat(x, y + 1)]->R);
				auto v4 = new Vector3(x * Constants::TERRAIN_SCALE, y * Constants::TERRAIN_SCALE, _data->getHeightMap()[GetTerrainIndexRepeat(x, y)]->R);

				auto n1 = MathUtils::FaceNormalize(v1, v2, v3);
				auto n2 = MathUtils::FaceNormalize(v3, v4, v1);
				_data->getNormals()[i] = n1 + n2;

//C# TO C++ CONVERTER TODO TASK: A 'delete v4' statement was not added since v4 was passed to a method or constructor. Handle memory management manually.
//C# TO C++ CONVERTER TODO TASK: A 'delete v3' statement was not added since v3 was passed to a method or constructor. Handle memory management manually.
//C# TO C++ CONVERTER TODO TASK: A 'delete v2' statement was not added since v2 was passed to a method or constructor. Handle memory management manually.
//C# TO C++ CONVERTER TODO TASK: A 'delete v1' statement was not added since v1 was passed to a method or constructor. Handle memory management manually.
			}
		}

		for (int i = 0; i < _data->getNormals().size(); i++)
		{
			_data->getNormals()[i] = Vector3::Normalize(_data->getNormals()[i]);
		}
	}

	void TerrainLightManager::CreateFinalLightmap(Vector3 *lightDirection)
	{
		_data->setFinalLightMap(std::vector<Color*>(Constants::TERRAIN_SIZE * Constants::TERRAIN_SIZE));
		for (int y = 0; y < Constants::TERRAIN_SIZE; y++)
		{
			for (int x = 0; x < Constants::TERRAIN_SIZE; x++)
			{
				int i = y * Constants::TERRAIN_SIZE + x;
				float lum = MathHelper::Clamp(Vector3::Dot(_data->getNormals()[i], lightDirection) + 0.5f, 0.0f, 1.0f);
				_data->getFinalLightMap()[i] = _data->getLightData()[i] * lum;
			}
		}
	}

	void TerrainLightManager::UpdateActiveLights(float deltaTime)
	{
		_lightUpdateTimer += deltaTime;
		float updateInterval = GetLightUpdateIntervalSeconds();
		if (updateInterval > 0.0f)
		{
			if (_lightUpdateTimer < updateInterval)
			{
				return;
			}
			_lightUpdateTimer %= updateInterval;
		}
		else
		{
			_lightUpdateTimer = 0.0f;
		}

		if (!Constants::ENABLE_DYNAMIC_LIGHTS)
		{
			if (_activeLights.size() > 0 || _precomputedActiveLights.size() > 0)
			{
				_activeLightsVersion++;
				_activeLights.clear();
				ClearLightGridState();
				InvalidateLightCache();
			}
			return;
		}

		_activeLightsVersion++;

		_activeLights.clear();
		auto world = _parent->getWorld();
		if (_dynamicLights.empty() || world == nullptr)
		{
			ClearLightGridState();
			InvalidateLightCache();
			return;
		}

		bool isLoginScene = dynamic_cast<LoginScene*>(_parent->getScene()) != nullptr;
		bool enableLowQualityCheck = Constants::ENABLE_LOW_QUALITY_SWITCH && !(isLoginScene && !Constants::ENABLE_LOW_QUALITY_IN_LOGIN_SCENE) && Camera::getInstance() != nullptr;

		Vector2 *cam2 = Vector2::Zero;
		float lowQualityDistSq = 0.0f;
		if (enableLowQualityCheck)
		{
			auto camPos = Camera::getInstance()->getPosition();
			cam2 = new Vector2(camPos->X, camPos->Y);
			float d = Constants::LOW_QUALITY_DISTANCE;
			lowQualityDistSq = d * d;
		}

		for (int i = 0; i < _dynamicLights.size(); i++)
		{
			auto light = _dynamicLights[i];
			if (light->getIntensity() <= 0.001f)
			{
				continue;
			}

			if (enableLowQualityCheck)
			{
				auto lightPos = new Vector2(light->getPosition()->X, light->getPosition()->Y);
				if (Vector2::DistanceSquared(cam2, lightPos) > lowQualityDistSq)
				{
//C# TO C++ CONVERTER TODO TASK: A 'delete lightPos' statement was not added since lightPos was passed to a method or constructor. Handle memory management manually.
					continue;
				}

//C# TO C++ CONVERTER TODO TASK: A 'delete lightPos' statement was not added since lightPos was passed to a method or constructor. Handle memory management manually.
			}

			// Snapshot values so lighting updates are throttled (not per-frame).
			_activeLights.push_back(DynamicLightSnapshot(light->getPosition(), light->getColor(), light->getRadius(), light->getIntensity()));
		}

		// Always rebuild spatial grid when lights are updated (lights can move/change)
		RebuildLightGrid();

		// Invalidate cache on light updates to ensure fresh calculations
		InvalidateLightCache();

//C# TO C++ CONVERTER TODO TASK: A 'delete cam2' statement was not added since cam2 was passed to a method or constructor. Handle memory management manually.
	}

	Vector3 *TerrainLightManager::EvaluateDynamicLight(Vector2 *position)
	{
		if (!Constants::ENABLE_DYNAMIC_LIGHTS)
		{
			return Vector3::Zero;
		}

		if (_precomputedActiveLights.empty())
		{
			return Vector3::Zero;
		}

		// Cache is valid until active lights are updated again (throttled update cadence).
		if (_lightInfluenceCacheVersion != _activeLightsVersion)
		{
			_lightInfluenceCache.clear();
			_lightInfluenceCacheVersion = _activeLightsVersion;
		}

		long long posKey = GetPositionKey(position);
		Vector3 cached;
		std::unordered_map<long long, Vector3>::const_iterator _lightInfluenceCache_iterator = _lightInfluenceCache.find(posKey);
		if (_lightInfluenceCache_iterator != _lightInfluenceCache.end())
		{
			cached = _lightInfluenceCache_iterator->second;
			return cached;
		}

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
