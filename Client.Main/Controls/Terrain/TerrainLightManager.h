#pragma once

#include "../../Constants.h"
#include <unordered_map>
#include <vector>
#include <limits>

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Controls { class DynamicLight; }
namespace Client::Main::Controls { class DynamicLightSnapshot; }
namespace Client::Main::Controls::Terrain { class TerrainData; }
namespace Client::Main::Controls { class GameControl; }

using namespace Client::Main::Scenes;
using namespace Client::Main::Controls;
using namespace Client::Main::Graphics;
using namespace Client::Main::Core::Utilities;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Controls::Terrain
{
	/// <summary>
	/// Manages static and dynamic lighting for the terrain.
	/// </summary>
	class TerrainLightManager
	{
	private:
		class PrecomputedLight
		{
		public:
			Vector2 *Position;
			Vector3 *ColorScaled;
			float Radius = 0;
			float RadiusSq = 0;
			float InvRadiusSq = 0;
			virtual ~PrecomputedLight()
			{
				delete Position;
				delete ColorScaled;
			}

		};

	private:
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private readonly List<DynamicLight> _dynamicLights = new();
		std::vector<DynamicLight*> _dynamicLights = std::vector<DynamicLight*>();
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private readonly List<DynamicLightSnapshot> _activeLights = new(32);
		std::vector<DynamicLightSnapshot> _activeLights = std::vector<DynamicLightSnapshot>(32);
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private readonly List<PrecomputedLight> _precomputedActiveLights = new(32);
		std::vector<PrecomputedLight> _precomputedActiveLights = std::vector<PrecomputedLight>(32);
		TerrainData *const _data;
		GameControl *const _parent;
		float _lightUpdateTimer = 0;
		int _activeLightsVersion = 0;
		static constexpr int MaxLightCacheEntries = 4096;
		static constexpr float CacheQuantization = 8.0f; // Smaller cell to avoid cross-tile flicker
		static constexpr float InvCacheQuantization = 1.0f / CacheQuantization;

		// Spatial partitioning for dynamic lights
		static constexpr int LightGridSize = 16; // Grid cells per side (16x16 = 256 cells for 256x256 terrain)
		static constexpr float LightGridCellSize = Constants::TERRAIN_SIZE * Constants::TERRAIN_SCALE / LightGridSize;
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private readonly List<int>[,] _lightGrid = new List<int>[LightGridSize, LightGridSize];
//C# TO C++ CONVERTER NOTE: The following call to the 'RectangularVectors' helper class reproduces the rectangular array initialization that is automatic in C#:
		std::vector<std::vector<std::vector<int>>> _lightGrid = RectangularVectors::RectangularStdvectorVector<int>(LightGridSize, LightGridSize);
//C# TO C++ CONVERTER NOTE: The following call to the 'RectangularVectors' helper class reproduces the rectangular array initialization that is automatic in C#:
//ORIGINAL LINE: private readonly int[,] _lightGridVersion = new int[LightGridSize, LightGridSize];
		const std::vector<std::vector<int>> _lightGridVersion = RectangularVectors::RectangularIntVector(LightGridSize, LightGridSize);
		int _currentLightGridVersion = 0;

		// Per-frame influence cache to avoid recalculating the same sample positions
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private readonly Dictionary<long, Vector3> _lightInfluenceCache = new(MaxLightCacheEntries);
		std::unordered_map<long long, Vector3*> _lightInfluenceCache = std::unordered_map<long long, Vector3*>(MaxLightCacheEntries);
		int _lightInfluenceCacheVersion = -1;

	public:
		virtual ~TerrainLightManager()
		{
			delete _data;
			delete _parent;
		}

		IReadOnlyList<DynamicLight*> *getDynamicLights() const;
		IReadOnlyList<DynamicLightSnapshot> *getActiveLights() const;
		int getActiveLightsVersion() const;

		TerrainLightManager(TerrainData *data, GameControl *parent);

		void AddDynamicLight(DynamicLight *light);

		void RemoveDynamicLight(DynamicLight *light);

		void CreateTerrainNormals();

		void CreateFinalLightmap(Vector3 *lightDirection);

		void UpdateActiveLights(float deltaTime);

		Vector3 *EvaluateDynamicLight(Vector2 *position);

	private:
		void RebuildLightGrid();

		void AddLightToGrid(PrecomputedLight light, int lightIndex);

		static PrecomputedLight PrecomputeLight(DynamicLightSnapshot light);

		void ClearLightGridState();

		void IncrementGridVersion();

		static long long GetPositionKey(Vector2 *position);

		void InvalidateLightCache();

		static float GetLightUpdateIntervalSeconds();

		static int GetTerrainIndex(int x, int y);

		static int GetTerrainIndexRepeat(int x, int y);
	};
}
