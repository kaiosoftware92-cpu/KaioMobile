#pragma once

#include <vector>
#include <cmath>
#include <limits>

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Controls::Terrain { class TerrainData; }
namespace Client::Main::Controls::Terrain { class WindCache; }

using namespace Client::Main::Graphics;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Controls::Terrain
{
	/// <summary>
	/// Simulates wind movement for terrain effects like grass animation.
	/// </summary>
	class WindSimulator
	{
	private:
		static constexpr float WindScale = 15.0f;
		static constexpr int UpdateIntervalMs = 32;

		TerrainData *const _data;
		WindCache *const _windCache = new WindCache();
		float _lastWindSpeed = std::numeric_limits<float>::lowest();
		double _lastUpdateTime = 0;

	public:
		virtual ~WindSimulator()
		{
			delete _data;
			delete _windCache;
		}

		WindSimulator(TerrainData *data);

		void Update(GameTime *time);

		float GetWindValue(int x, int y);

	private:
		class WindCache
		{
		private:
			const std::vector<float> _sinTable;
			static constexpr int TableSize = 720;
			static constexpr float TwoPi = static_cast<float>(Math::PI * 2);

		public:
			WindCache();

			float FastSin(float x);
		};
	};
}
