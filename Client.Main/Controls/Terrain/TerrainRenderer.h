#pragma once

//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#define _USE_MATH_DEFINES
#include "../../Constants.h"
#include "../../../Client.Data/ATT/TWFlags.h"
#include <vector>
#include <cmath>
#include <limits>

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Controls::Terrain { class TerrainData; }
namespace Client::Main::Controls::Terrain { class TerrainVisibilityManager; }
namespace Client::Main::Controls::Terrain { class TerrainLightManager; }
namespace Client::Main::Controls::Terrain { class GrassRenderer; }
namespace Client::Main::Controls::Terrain { class TerrainBlock; }
namespace Client::Main::Controls { class DynamicLightSnapshot; }

using namespace Client::Main::Controllers;
using namespace Client::Main::Controls;
using namespace Client::Main::Graphics;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Controls::Terrain
{
	/// <summary>
	/// Handles the rendering of terrain tiles, including opaque and alpha-blended layers.
	/// </summary>
	class TerrainRenderer
	{
	private:
		float WaterSpeed = 0.0f;
		float DistortionAmplitude = 0.0f;
		float DistortionFrequency = 0.0f;
		float AmbientLight = 0.25f;
		short WorldIndex = 0;
		int DrawCalls = 0;
		int DrawnTriangles = 0;
		int DrawnBlocks = 0;
		int DrawnCells = 0;

		static constexpr float SpecialHeight = 1200.0f;
		static constexpr int BlockSize = 4;
		static constexpr int TileBatchVerts = 16384 * 6;
		static constexpr int TileBatchIndices = 16384 * 6;
		static constexpr float LodSkirtDepth = Constants::TERRAIN_SCALE * 1.5f;

		static constexpr unsigned char LodEdgeNorth = 1;
		static constexpr unsigned char LodEdgeSouth = 2;
		static constexpr unsigned char LodEdgeWest = 4;
		static constexpr unsigned char LodEdgeEast = 8;

		GraphicsDevice *const _graphicsDevice;
		TerrainData *const _data;
		TerrainVisibilityManager *const _visibility;
		TerrainLightManager *const _lightManager;
		GrassRenderer *const _grassRenderer;

		// Per-texture tile batches
		const std::vector<std::vector<TerrainVertexPositionColorNormalTexture>> _tileBatches = std::vector<std::vector<TerrainVertexPositionColorNormalTexture>>(256);
		const std::vector<int> _tileBatchCounts = std::vector<int>(256);
		const std::vector<std::vector<TerrainVertexPositionColorNormalTexture>> _tileAlphaBatches = std::vector<std::vector<TerrainVertexPositionColorNormalTexture>>(256);
		const std::vector<int> _tileAlphaCounts = std::vector<int>(256);

		// Per-texture tile index batches (used when terrain can be rendered from a static VB)
		const std::vector<std::vector<unsigned short>> _tileIndexBatches = std::vector<std::vector<unsigned short>>(256);
		const std::vector<int> _tileIndexCounts = std::vector<int>(256);
		const std::vector<std::vector<unsigned short>> _tileAlphaIndexBatches = std::vector<std::vector<unsigned short>>(256);
		const std::vector<int> _tileAlphaIndexCounts = std::vector<int>(256);

		// Buffers for a single terrain tile quad
		const std::vector<TerrainVertexPositionColorNormalTexture> _terrainVertices = std::vector<TerrainVertexPositionColorNormalTexture>(6);
		const std::vector<Vector2*> _terrainTextureCoords = std::vector<Vector2*>(4);
		const std::vector<Vector3*> _tempTerrainVertex = std::vector<Vector3*>(4);
		const std::vector<Vector3*> _tempTerrainNormals = std::vector<Vector3*>(4);
		const std::vector<Color*> _tempTerrainLights = std::vector<Color*>(4);
		const std::vector<Color*> _tempTerrainLightsBase = std::vector<Color*>(4);
		const std::vector<VertexPositionColorTexture*> _fallbackTileBuffer = std::vector<VertexPositionColorTexture*>(TileBatchVerts);

		// Cached per-vertex data (built once per terrain) to avoid per-tile CPU work each frame.
		bool _vertexCacheBuilt = false;
		std::vector<Color*> _cachedHeightMapRef;
		std::vector<Client::Data::ATT::TWFlags> _cachedTerrainWallRef;
		std::vector<Vector3*> _cachedNormalsRef;
		std::vector<Vector3*> _cachedVertexPositions;
		std::vector<Vector3*> _cachedVertexNormals;

		bool _lightCacheBuilt = false;
		std::vector<Color*> _cachedFinalLightMapRef;
		float _cachedAmbientLight = float::NaN;
		std::vector<Color*> _cachedVertexBaseLights;

		// State tracking for GPU optimization
		Texture2D *_lastBoundTexture = nullptr;
		BlendState *_lastBlendState = nullptr;
		bool _useDynamicLightingShader = false;
		bool _useTerrainIndexBatching = false;

		// Static terrain vertex buffers (terrain uses procedural UVs in the shader)
		VertexBuffer *_terrainVertexBufferBase;
		VertexBuffer *_terrainVertexBufferAlpha;
		bool _terrainVertexBuffersBuilt = false;
		std::vector<Color*> _terrainBuffersHeightMapRef;
		std::vector<Client::Data::ATT::TWFlags> _terrainBuffersTerrainWallRef;
		std::vector<Vector3*> _terrainBuffersNormalsRef;
		std::vector<Color*> _terrainBuffersFinalLightMapRef;
		float _terrainBuffersAmbientLight = float::NaN;
		std::vector<unsigned char> _terrainBuffersAlphaMapRef;

		const std::vector<Vector3*> _cachedLightPositions = std::vector<Vector3*>(16);
		const std::vector<Vector3*> _cachedLightColors = std::vector<Vector3*>(16);
		const std::vector<float> _cachedLightRadii = std::vector<float>(16);
		const std::vector<float> _cachedLightIntensities = std::vector<float>(16);
		const std::vector<float> _cachedLightScores = std::vector<float>(16);
		static constexpr float MinLightInfluence = 0.001f;

		Vector2 *_waterFlowDir = Vector2::UnitX;
		float _waterTotal = 0.0f;

		// Precomputed UV scales to avoid divisions per tile
		const std::vector<Vector2*> _tileUvScale = std::vector<Vector2*>(256);
		const std::vector<Vector2*> _tileUvScaleWorld = std::vector<Vector2*>(256);

		const int _blocksPerSide;
		const std::vector<char> _visibleBlockLod;
		bool _hasLodTransitions = false;

	public:
		virtual ~TerrainRenderer()
		{
			delete _graphicsDevice;
			delete _data;
			delete _visibility;
			delete _lightManager;
			delete _grassRenderer;
			delete _lastBoundTexture;
			delete _lastBlendState;
			delete _terrainVertexBufferBase;
			delete _terrainVertexBufferAlpha;
			delete _waterFlowDir;
		}


//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
