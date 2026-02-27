#include "WindSimulator.h"
#include "TerrainData.h"
#include "../../Constants.h"

using namespace Client::Main::Graphics;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Controls::Terrain
{

	WindSimulator::WindSimulator(TerrainData *data) : _data(data)
	{
	}

	void WindSimulator::Update(GameTime *time)
	{
		if (_data->getGrassWind().empty())
		{
			return;
		}
		double nowMs = time->TotalGameTime.TotalMilliseconds;
		if (nowMs - _lastUpdateTime < UpdateIntervalMs)
		{
			return;
		}

		float windSpeed = static_cast<float>(nowMs % 720'000 * 0.002);
		if (std::abs(windSpeed - _lastWindSpeed) < 0.001f)
		{
			return;
		}

		_lastWindSpeed = windSpeed;
		_lastUpdateTime = nowMs;

		auto cam = Camera::getInstance();
		int cx = static_cast<int>(cam->getPosition()->X / Constants::TERRAIN_SCALE);
		int cy = static_cast<int>(cam->getPosition()->Y / Constants::TERRAIN_SCALE);
		int startX = std::max(0, cx - 32);
		int startY = std::max(0, cy - 32);
		int endX = std::min(Constants::TERRAIN_SIZE - 1, cx + 32);
		int endY = std::min(Constants::TERRAIN_SIZE - 1, cy + 32);
		constexpr float Step = 5.0f;
		int terrainSize = Constants::TERRAIN_SIZE;

		for (int y = startY; y <= endY; y++)
		{
			int baseIdx = y * terrainSize;
			for (int x = startX; x <= endX; x++)
			{
				_data->getGrassWind()[baseIdx + x] = _windCache->FastSin(windSpeed + x * Step) * WindScale;
			}
		}
	}

	float WindSimulator::GetWindValue(int x, int y)
	{
		if (_data->getGrassWind().empty())
		{
			return 0.0f;
		}
		return _data->getGrassWind()[y * Constants::TERRAIN_SIZE + x];
	}

	WindSimulator::WindCache::WindCache() : _sinTable(std::vector<float>(TableSize))
	{
		for (int i = 0; i < TableSize; i++)
		{
			_sinTable[i] = static_cast<float>(std::sin(i * TwoPi / TableSize));
		}
	}

	float WindSimulator::WindCache::FastSin(float x)
	{
		x %= TwoPi;
		if (x < 0)
		{
			x += TwoPi;
		}
		float idxF = x * TableSize / TwoPi;
		int idx = static_cast<int>(idxF);
		float frac = idxF - idx;
		int next = (idx + 1) % TableSize;
		return _sinTable[idx] + (_sinTable[next] - _sinTable[idx]) * frac;
	}
}
