#pragma once

#define _USE_MATH_DEFINES
#include <vector>
#include <cmath>

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Objects::Worlds::Noria { class ButterflyObject; }

using namespace Client::Main::Controls;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Worlds::Noria
{
	/// <summary>
	/// Manages butterfly spawning, movement, and despawning in Noria world.
	/// Butterflies fly more independently than fish with less flocking behavior.
	/// </summary>
	class ButterflyManager
	{
	private:
		static constexpr int MAX_BUTTERFLIES = 15; // Maximum number of butterflies
		static constexpr float NEIGHBOR_RADIUS = 150.0f; // Distance to consider as neighbor
		static constexpr float SEPARATION_DISTANCE = 100.0f; // Minimum distance between butterflies
		static constexpr float COHESION_STRENGTH = 0.01f; // Almost no attraction to group (reduced from 0.05)
		static constexpr float ALIGNMENT_STRENGTH = 0.02f; // Almost no alignment (reduced from 0.1)
		static constexpr float SEPARATION_STRENGTH = 2.5f; // Stronger repulsion to avoid collisions
		static constexpr float SPAWN_DISTANCE = 2000.0f; // Spawn radius around player
		static constexpr int MAX_SPAWN_PER_FRAME = 2; // Spawn 2 butterflies per frame
		static constexpr float NORMAL_SPAWN_COOLDOWN = 0.8f; // Spawn every 0.8 seconds

		std::vector<ButterflyObject*> _butterflies = std::vector<ButterflyObject*>();
		WalkableWorldControl *_world;
		Random *_random = new Random();
		float _spawnCooldown = 0.0f;
		bool _isSpawning = false;

	public:
		virtual ~ButterflyManager()
		{
			delete _world;
			delete _random;
		}

		ButterflyManager(WalkableWorldControl *world);

		void Update(GameTime *gameTime);

		/// <summary>
		/// Spawns butterflies in circular pattern around player
		/// </summary>
	private:
		void SpawnButterflies(Vector3 *heroPosition);

		/// <summary>
		/// Applies weak boid behavior - butterflies are more independent than fish
		/// </summary>
		void ApplyBoidBehavior(ButterflyObject *butterfly, int butterflyIndex, GameTime *gameTime);

		/// <summary>
		/// Checks terrain boundaries and turns butterfly around if needed
		/// Butterflies avoid NoMove, Height, and SafeZone areas
		/// </summary>
		void CheckBoundaries(ButterflyObject *butterfly, float terrainHeight);

		/// <summary>
		/// Clears all butterflies from the world
		/// </summary>
	public:
		void Clear();
	};
}
