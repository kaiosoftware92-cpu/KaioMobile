#include "TerrainFrameMetrics.h"

namespace Client::Main::Controls
{

	int TerrainFrameMetrics::getDrawCalls() const
	{
		return DrawCalls;
	}

	void TerrainFrameMetrics::setDrawCalls(int value)
	{
		DrawCalls = value;
	}

	int TerrainFrameMetrics::getDrawnTriangles() const
	{
		return DrawnTriangles;
	}

	void TerrainFrameMetrics::setDrawnTriangles(int value)
	{
		DrawnTriangles = value;
	}

	int TerrainFrameMetrics::getDrawnBlocks() const
	{
		return DrawnBlocks;
	}

	void TerrainFrameMetrics::setDrawnBlocks(int value)
	{
		DrawnBlocks = value;
	}

	int TerrainFrameMetrics::getDrawnCells() const
	{
		return DrawnCells;
	}

	void TerrainFrameMetrics::setDrawnCells(int value)
	{
		DrawnCells = value;
	}

	int TerrainFrameMetrics::getGrassFlushes() const
	{
		return GrassFlushes;
	}

	void TerrainFrameMetrics::setGrassFlushes(int value)
	{
		GrassFlushes = value;
	}

	void TerrainFrameMetrics::Reset()
	{
		setDrawCalls(0);
		setDrawnTriangles(0);
		setDrawnBlocks(0);
		setDrawnCells(0);
		setGrassFlushes(0);
	}
}
