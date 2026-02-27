//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "TerrainRenderer.h"
#include "TerrainData.h"
#include "TerrainVisibilityManager.h"
#include "TerrainLightManager.h"
#include "GrassRenderer.h"
#include "../DynamicLightSnapshot.h"

using namespace Client::Main::Controllers;
using namespace Client::Main::Controls;
using namespace Client::Main::Graphics;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Controls::Terrain
{

	float TerrainRenderer::getWaterSpeed() const
	{
		return WaterSpeed;
	}

	void TerrainRenderer::setWaterSpeed(float value)
	{
		WaterSpeed = value;
	}

	float TerrainRenderer::getDistortionAmplitude() const
	{
		return DistortionAmplitude;
	}

	void TerrainRenderer::setDistortionAmplitude(float value)
	{
		DistortionAmplitude = value;
	}

	float TerrainRenderer::getDistortionFrequency() const
	{
		return DistortionFrequency;
	}

	void TerrainRenderer::setDistortionFrequency(float value)
	{
		DistortionFrequency = value;
	}

	float TerrainRenderer::getAmbientLight() const
	{
		return AmbientLight;
	}

	void TerrainRenderer::setAmbientLight(float value)
	{
		AmbientLight = value;
	}

	short TerrainRenderer::getWorldIndex() const
	{
		return WorldIndex;
	}

	void TerrainRenderer::setWorldIndex(short value)
	{
		WorldIndex = value;
	}

	int TerrainRenderer::getDrawCalls() const
	{
		return DrawCalls;
	}

	void TerrainRenderer::setDrawCalls(int value)
	{
		DrawCalls = value;
	}

	int TerrainRenderer::getDrawnTriangles() const
	{
		return DrawnTriangles;
	}

	void TerrainRenderer::setDrawnTriangles(int value)
	{
		DrawnTriangles = value;
	}

	int TerrainRenderer::getDrawnBlocks() const
	{
		return DrawnBlocks;
	}

	void TerrainRenderer::setDrawnBlocks(int value)
	{
		DrawnBlocks = value;
	}

	int TerrainRenderer::getDrawnCells() const
	{
		return DrawnCells;
	}

	void TerrainRenderer::setDrawnCells(int value)
	{
		DrawnCells = value;
	}

	bool TerrainRenderer::getIsGpuLightingActive() const
	{
		return _useDynamicLightingShader;
	}

	bool TerrainRenderer::getIsDynamicLightingShaderAvailable() const
	{
		return GraphicsManager::getInstance()->getDynamicLightingEffect() != nullptr;
	}

	Vector2 *TerrainRenderer::getWaterFlowDirection() const
	{
		return _waterFlowDir;
	}

	void TerrainRenderer::setWaterFlowDirection(Vector2 *value)
	{
		_waterFlowDir = value->LengthSquared() < 1e-4.0f ? Vector2::UnitX : Vector2::Normalize(value);
	}

	TerrainRenderer::TerrainRenderer(GraphicsDevice *graphicsDevice, TerrainData *data, TerrainVisibilityManager *visibility, TerrainLightManager *lightManager, GrassRenderer *grassRenderer) : _graphicsDevice(graphicsDevice), _data(data), _visibility(visibility), _lightManager(lightManager), _grassRenderer(grassRenderer), _blocksPerSide(Constants::TERRAIN_SIZE / BlockSize), _visibleBlockLod(std::vector<char>(_blocksPerSide * _blocksPerSide))
	{

		// Precompute UV scales for all textures
		PrecomputeUVScales();
	}

	void TerrainRenderer::PrecomputeUVScales()
	{
		for (int t = 0; t < _data->getTextures().size(); t++)
		{
			if (_data->getTextures()[t] != nullptr)
			{
				float invW = 64.0f / _data->getTextures()[t]->Width;
				float invH = 64.0f / _data->getTextures()[t]->Height;
				_tileUvScale[t] = new Vector2(invW, invH);
				_tileUvScaleWorld[t] = new Vector2(invW / Constants::TERRAIN_SCALE, invH / Constants::TERRAIN_SCALE);
			}
		}
	}

	void TerrainRenderer::CreateHeightMapTexture()
	{
		if (_data->getHeightMap().empty() || _graphicsDevice == nullptr)
		{
			return;
		}

		Texture2D tempVar(_graphicsDevice, Constants::TERRAIN_SIZE, Constants::TERRAIN_SIZE, false, SurfaceFormat::Single);
		_data->setHeightMapTexture(&tempVar);

		std::vector<float> heightData = ArrayPool<float>::Shared::Rent(Constants::TERRAIN_SIZE * Constants::TERRAIN_SIZE);
		try
		{
			for (int i = 0; i < heightData.size(); i++)
			{
				heightData[i] = _data->getHeightMap()[i]->R / 255.0f;
			}
			_data->getHeightMapTexture()->SetData(heightData);
		}
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the exception 'finally' clause:
		finally
		{
			ArrayPool<float>::Shared::Return(heightData);
		}
	}

	void TerrainRenderer::Update(GameTime *time)
	{
		_waterTotal += static_cast<float>(time->ElapsedGameTime.TotalSeconds) * getWaterSpeed();
	}

	void TerrainRenderer::EnsureVertexCache()
	{
		if (_data->getHeightMap().empty())
		{
			return;
		}

		int total = Constants::TERRAIN_SIZE * Constants::TERRAIN_SIZE;
		auto heightMap = _data->getHeightMap();
		auto terrainWall = _data->getAttributes() == nullptr ? std::vector<TWFlags*>() : _data->getAttributes()->getTerrainWall();
		auto normals = _data->getNormals();

		if (_vertexCacheBuilt && !_cachedVertexPositions.empty() && _cachedVertexPositions.size() == total && ReferenceEquals(heightMap, _cachedHeightMapRef) && ReferenceEquals(terrainWall, _cachedTerrainWallRef) && ReferenceEquals(normals, _cachedNormalsRef))
		{
			return;
		}

		_cachedVertexPositions = _cachedVertexPositions ? _cachedVertexPositions : std::vector<Vector3*>(total);
		if (_cachedVertexPositions.size() != total)
		{
			_cachedVertexPositions = std::vector<Vector3*>(total);
		}

		_cachedVertexNormals = _cachedVertexNormals ? _cachedVertexNormals : std::vector<Vector3*>(total);
		if (_cachedVertexNormals.size() != total)
		{
			_cachedVertexNormals = std::vector<Vector3*>(total);
		}

		for (int i = 0; i < total; i++)
		{
			int x = i % Constants::TERRAIN_SIZE;
			int y = i / Constants::TERRAIN_SIZE;

			float z = heightMap[i]->R * 1.5f;
			if (!terrainWall.empty() && (terrainWall[i] & Client::Data::ATT::TWFlags::Height) != 0)
			{
				z += SpecialHeight;
			}

			_cachedVertexPositions[i] = new Vector3(x * Constants::TERRAIN_SCALE, y * Constants::TERRAIN_SCALE, z);

			if (normals.empty() || static_cast<unsigned int>(i) >= static_cast<unsigned int>(normals.size()))
			{
				_cachedVertexNormals[i] = Vector3::UnitZ;
			}
			else
			{
				auto n = normals[i];
				_cachedVertexNormals[i] = n->LengthSquared() < 1e-6.0f ? Vector3::UnitZ : n;
			}
		}


//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
