#pragma once

#define _USE_MATH_DEFINES
#include <vector>
#include <cmath>

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Objects::Worlds::Lorencia { class BirdObject; }

using namespace Client::Main::Controls;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Worlds::Lorencia
{
	/// <summary>
	/// Manages bird spawning, movement, and despawning in Lorencia world.
	/// Birds fly in loose flocks with less cohesion than fish.
	/// </summary>
	class BirdManager
	{
	private:
		static constexpr int MAX_BIRDS = 20; // More birds than butterflies
		static constexpr float NEIGHBOR_RADIUS = 200.0f; // Distance to consider as neighbor
		static constexpr float SEPARATION_DISTANCE = 180.0f; // Minimum distance between birds (increased to prevent mesh overlap)
		static constexpr float COHESION_STRENGTH = 0.08f; // Weak attraction to group
		static constexpr float ALIGNMENT_STRENGTH = 0.15f; // Weak alignment (more than butterflies)
		static constexpr float SEPARATION_STRENGTH = 3.0f; // Strong repulsion to prevent overlap
		static constexpr float SPAWN_DISTANCE = 2500.0f; // Spawn radius around player
		static constexpr int MAX_SPAWN_PER_FRAME = 3; // Spawn 3 birds per frame
		static constexpr float NORMAL_SPAWN_COOLDOWN = 0.6f; // Spawn every 0.6 seconds

		std::vector<BirdObject*> _birds = std::vector<BirdObject*>();
		WalkableWorldControl *_world;
		Random *_random = new Random();
		float _spawnCooldown = 0.0f;
		bool _isSpawning = false;

	public:
		virtual ~BirdManager()
		{
			delete _world;
			delete _random;
		}

		BirdManager(WalkableWorldControl *world);

		void Update(GameTime *gameTime);

		/// <summary>
		/// Spawns birds in circular pattern around player at flying height
		/// </summary>
	private:
		void SpawnBirds(Vector3 *heroPosition);

		/// <summary>
		/// Applies weak boid behavior - birds fly in loose flocks
		/// </summary>
		void ApplyBoidBehavior(BirdObject *bird, int birdIndex, GameTime *gameTime);

		/// <summary>
		/// Checks terrain boundaries and turns bird around if needed
		/// Birds avoid NoMove, Height, and SafeZone areas
		/// </summary>
		void CheckBoundaries(BirdObject *bird);

		/// <summary>
		/// Clears all birds from the world
		/// </summary>
	public:
		void Clear();
	};
}
