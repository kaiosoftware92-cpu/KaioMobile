#pragma once

namespace Client::Main::Controls
{
	/// <summary>
	/// Exposes frame-specific rendering metrics for debugging or performance monitoring.
	/// </summary>
	class TerrainFrameMetrics final
	{
	private:
		int DrawCalls = 0;
		int DrawnTriangles = 0;
		int DrawnBlocks = 0;
		int DrawnCells = 0;
		int GrassFlushes = 0;

	public:
		int getDrawCalls() const;
		void setDrawCalls(int value);
		int getDrawnTriangles() const;
		void setDrawnTriangles(int value);
		int getDrawnBlocks() const;
		void setDrawnBlocks(int value);
		int getDrawnCells() const;
		void setDrawnCells(int value);
		int getGrassFlushes() const;
		void setGrassFlushes(int value);

		void Reset();
	};
}
