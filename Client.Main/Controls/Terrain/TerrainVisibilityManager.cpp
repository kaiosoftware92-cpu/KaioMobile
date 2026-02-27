//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "TerrainVisibilityManager.h"
#include "TerrainData.h"
#include "../../Constants.h"

using namespace Client::Main::Graphics;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Controls::Terrain
{

	IReadOnlyCollection<TerrainBlock*> *TerrainVisibilityManager::getVisibleBlocks() const
	{
		return _visibleBlocks;
	}

	std::vector<int> TerrainVisibilityManager::getLodSteps() const
	{
		return _lodSteps;
	}

	TerrainVisibilityManager::TerrainVisibilityManager(TerrainData *data) : _data(data), _blockCache(new TerrainBlockCache(BlockSize, Constants::TERRAIN_SIZE))
	{
		PrecomputeBlockHeights();
	}

	void TerrainVisibilityManager::PrecomputeBlockHeights()
	{
		if (_data->getHeightMap().empty())
		{
			return;
		}
		int blocksPerSide = Constants::TERRAIN_SIZE / BlockSize;

		for (int by = 0; by < blocksPerSide; by++)
		{
			for (int bx = 0; bx < blocksPerSide; bx++)
			{
				auto block = _blockCache->GetBlock(bx, by);
				block->MinZ = std::numeric_limits<float>::max();
				block->MaxZ = std::numeric_limits<float>::lowest();

				for (int y = 0; y < BlockSize; y++)
				{
					for (int x = 0; x < BlockSize; x++)
					{
						int idx = GetTerrainIndexRepeat(block->Xi + x, block->Yi + y);
						float h = _data->getHeightMap()[idx]->R * 1.5f;
						if (h < block->MinZ)
						{
							block->MinZ = h;
						}
						if (h > block->MaxZ)
						{
							block->MaxZ = h;
						}
					}
				}

				float sx = block->Xi * Constants::TERRAIN_SCALE;
				float sy = block->Yi * Constants::TERRAIN_SCALE;
				float ex = (block->Xi + BlockSize) * Constants::TERRAIN_SCALE;
				float ey = (block->Yi + BlockSize) * Constants::TERRAIN_SCALE;

				Vector3 tempVar(sx, sy, block->MinZ);
				Vector3 tempVar2(ex, ey, block->MaxZ);
				block->Bounds = new BoundingBox(&tempVar, &tempVar2);
			}
		}
	}

	void TerrainVisibilityManager::Update(Vector2 *cameraPosition)
	{
		constexpr float thrSq = CameraMoveThreshold * CameraMoveThreshold;
		if (Vector2::DistanceSquared(_lastCameraPosition, cameraPosition) < thrSq)
		{
			return;
		}

		_lastCameraPosition = cameraPosition;
		_visibleBlocks.clear();

		float renderDist = Camera::getInstance()->getViewFar() * 1.7f;
		float renderDistSq = renderDist * renderDist;
		int cellWorld = static_cast<int>(BlockSize * Constants::TERRAIN_SCALE);

		constexpr int Extra = 4;
		int tilesPerAxis = Constants::TERRAIN_SIZE / BlockSize;

		int startX = std::max(0, static_cast<int>((cameraPosition->X - renderDist) / cellWorld) - Extra);
		int startY = std::max(0, static_cast<int>((cameraPosition->Y - renderDist) / cellWorld) - Extra);
		int endX = std::min(tilesPerAxis - 1, static_cast<int>((cameraPosition->X + renderDist) / cellWorld) + Extra);
		int endY = std::min(tilesPerAxis - 1, static_cast<int>((cameraPosition->Y + renderDist) / cellWorld) + Extra);

		auto frustum = Camera::getInstance()->getFrustum();
		int expected = (endX - startX + 1) * (endY - startY + 1);
		auto visible = _visibleScratch;
		visible.clear();
		if (visible.capacity() < expected)
		{
			visible.reserve(expected);
		}

		for (int gy = startY; gy <= endY; gy++)
		{
			for (int gx = startX; gx <= endX; gx++)
			{
				auto block = _blockCache->GetBlock(gx, gy);
				block->Center = new Vector2((block->Xi + BlockSize * 0.5f) * Constants::TERRAIN_SCALE, (block->Yi + BlockSize * 0.5f) * Constants::TERRAIN_SCALE);

				float distSq = Vector2::DistanceSquared(block->Center, cameraPosition);
				if (distSq > renderDistSq)
				{
					block->IsVisible = false;
					continue;
				}

				block->LODLevel = GetLodLevel(MathF::Sqrt(distSq));

				auto paddedBounds = Inflate(block->Bounds, CullingPaddingXY, CullingPaddingZ);
				auto containment = frustum->Contains(paddedBounds);
				block->IsVisible = containment != ContainmentType::Disjoint;

				if (block->IsVisible)
				{
					// Hierarchical culling: check individual tiles within the block
					if (containment == ContainmentType->Contains)
					{
						// Block is fully inside frustum - all tiles are visible
						block->FullyVisible = true;
						block->VisibleTileCount = 16;
						for (int i = 0; i < 16; i++)
						{
							block->TileVisibility[i] = true;
						}
					}
					else
					{
						// Block is partially inside frustum - test individual tiles
						block->FullyVisible = false;
						PerformTileCulling(block, frustum, CullingPaddingXY, CullingPaddingZ);
					}

					visible.push_back(block);
				}
			}
		}

		for (auto block : visible)
		{
			_visibleBlocks.push_back(block);
		}
	}

	int TerrainVisibilityManager::GetLodLevel(float distance)
	{
		float f = distance / LodDistanceMultiplier;
		int l = static_cast<int>(std::floor(f));
		float blend = f - l;
		l = static_cast<int>(MathHelper::Lerp(l, l + 1, blend));
		return std::min(l, MaxLodLevels - 1);
	}

	void TerrainVisibilityManager::PerformTileCulling(TerrainBlock *block, BoundingFrustum *frustum, float padXY, float padZ)
	{
		block->VisibleTileCount = 0;

		for (int tileY = 0; tileY < BlockSize; tileY++)
		{
			for (int tileX = 0; tileX < BlockSize; tileX++)
			{
				int x = block->Xi + tileX;
				int y = block->Yi + tileY;

				// 4 corner heights for tight AABB
				int i1 = GetTerrainIndexRepeat(x, y);
				int i2 = GetTerrainIndexRepeat(x + 1, y);
				int i3 = GetTerrainIndexRepeat(x + 1, y + 1);
				int i4 = GetTerrainIndexRepeat(x, y + 1);

				float hmin = MathF::Min(MathF::Min(_data->getHeightMap()[i1]->R, _data->getHeightMap()[i2]->R), MathF::Min(_data->getHeightMap()[i3]->R, _data->getHeightMap()[i4]->R)) * 1.5f;
				float hmax = MathF::Max(MathF::Max(_data->getHeightMap()[i1]->R, _data->getHeightMap()[i2]->R), MathF::Max(_data->getHeightMap()[i3]->R, _data->getHeightMap()[i4]->R)) * 1.5f;

				float sx = x * Constants::TERRAIN_SCALE;
				float sy = y * Constants::TERRAIN_SCALE;
				float ex = (x + 1) * Constants::TERRAIN_SCALE;
				float ey = (y + 1) * Constants::TERRAIN_SCALE;

				// Inflate per-tile bounds slightly to provide conservative coverage near frustum edges

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
