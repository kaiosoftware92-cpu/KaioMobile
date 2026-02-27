#pragma once

#include "../../Client.Main.Objects.ModelObject.h"
#include <string>
#include <vector>
#include <algorithm>
#include <cmath>

using namespace Client::Main::Content;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;
using namespace Client::Data::BMD;

namespace Client::Main::Objects::Worlds::Atlans
{
	class WaterPortalObject : public ModelObject
	{
	private:
		static constexpr float TEXTURE_SCROLL_SPEED = 0.1f; // Reduced scroll speed for smoother dynamics
		static constexpr float WAVE_FREQUENCY = 1.5f;
		static constexpr float WAVE_AMPLITUDE = 0.2f; // Reduced amplitude for less dynamic offset
		static constexpr float VERTEX_WAVE_HEIGHT = 0.4f;
		static constexpr float SPATIAL_FREQUENCY = 0.8f;

		float _currentOffset = 0.0f;
		float _waveTime = 0.0f;
		// Removed fixed time step accumulation for texture offset
		std::vector<BMDTexCoord> _originalTexCoords;
		std::vector<BMDTextureVertex> _originalVertices;
		std::vector<System::Numerics::Vector3> _vertexOffsets;

	public:
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
		Task *Load() override;

	private:
		float CalculateWaveOffset(float x, float z, float time);

	public:
		void Update(GameTime *gameTime) override;

		void Draw(GameTime *gameTime) override;
	};
}
