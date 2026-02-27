#pragma once

#include <vector>
#include <deque>
#include <cmath>
#include <limits>

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Controls::Terrain { class TerrainData; }
namespace Client::Main::Controls::Terrain { class TerrainBlockCache; }

using namespace Client::Main::Graphics;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Controls::Terrain
{
	class TerrainBlock
	{
	public:
		BoundingBox *Bounds;
		float MinZ = 0, MaxZ = 0;
		int LODLevel = 0;
		Vector2 *Center;
		bool IsVisible = false;
		int Xi = 0, Yi = 0;

		// Hierarchical culling data
		std::vector<bool> TileVisibility = std::vector<bool>(16); // 4x4 tiles per block
		int VisibleTileCount = 0;
		bool FullyVisible = false; // All tiles in block are visible (skip individual tile tests)
		virtual ~TerrainBlock()
		{
			delete Bounds;
			delete Center;
		}

	};

	/// <summary>
	/// Manages terrain culling, LOD selection, and determines visible blocks.
	/// </summary>
	class TerrainVisibilityManager
	{
	private:
		static constexpr int BlockSize = 4;
		static constexpr int MaxLodLevels = 3;
		static constexpr float LodDistanceMultiplier = 3000.0f;
		static constexpr float CameraMoveThreshold = 32.0f;
		// Slight conservative padding (world units) to avoid edge popping
		static constexpr float CullingPaddingXY = 64.0f; // ~0.64 tile with TERRAIN_SCALE=100
		static constexpr float CullingPaddingZ = 32.0f; // Small vertical slack

		TerrainData *const _data;
		TerrainBlockCache *const _blockCache;
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private readonly Queue<TerrainBlock> _visibleBlocks = new(64);
		std::deque<TerrainBlock*> _visibleBlocks = std::deque<TerrainBlock*>(64);
		// Scratch list reused each frame to avoid per-update allocations
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private readonly List<TerrainBlock> _visibleScratch = new(256);
		std::vector<TerrainBlock*> _visibleScratch = std::vector<TerrainBlock*>(256);
		Vector2 *_lastCameraPosition;
		const std::vector<int> _lodSteps = {1, 2, 4};

	public:
		virtual ~TerrainVisibilityManager()
		{
			delete _data;
			delete _blockCache;
			delete _lastCameraPosition;
		}

		IReadOnlyCollection<TerrainBlock*> *getVisibleBlocks() const;
		std::vector<int> getLodSteps() const;

		TerrainVisibilityManager(TerrainData *data);

	private:
		void PrecomputeBlockHeights();

	public:
		void Update(Vector2 *cameraPosition);

	private:
		int GetLodLevel(float distance);

		void PerformTileCulling(TerrainBlock *block, BoundingFrustum *frustum, float padXY, float padZ);

		static BoundingBox *Inflate(BoundingBox *bounds, float padXY, float padZ);

		static int GetTerrainIndexRepeat(int x, int y);

	private:
		class TerrainBlockCache
		{
		private:
			const std::vector<std::vector<TerrainBlock*>> _blocks;
			const int _gridSize;

		public:
//C# TO C++ CONVERTER NOTE: The following call to the 'RectangularVectors' helper class reproduces the rectangular array initialization that is automatic in C#:
//ORIGINAL LINE: public TerrainBlockCache(int blockSize, int terrainSize)
			TerrainBlockCache(int blockSize, int terrainSize);

			TerrainBlock *GetBlock(int x, int y);
		};
	};
}
