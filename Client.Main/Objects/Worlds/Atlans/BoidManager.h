#pragma once

#define _USE_MATH_DEFINES
#include <vector>
#include <cmath>

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Objects::Worlds::Atlans { class FishObject; }

using namespace Client::Main::Controls;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Worlds::Atlans
{
	/// <summary>
	/// Manages fish boid behavior in Atlans world.
	/// Based on original client's MoveBoid and MoveBoidGroup algorithms.
	/// </summary>
	class BoidManager
	{
	private:
		static constexpr int MAX_BOIDS = 20; // Maximum number of fish in the area
		static constexpr float NEIGHBOR_RADIUS = 200.0f; // Distance to consider as neighbor
		static constexpr float SEPARATION_DISTANCE = 80.0f; // Minimum distance between fish
		static constexpr float COHESION_STRENGTH = 0.15f; // Attraction to group center
		static constexpr float ALIGNMENT_STRENGTH = 0.3f; // Alignment with neighbors
		static constexpr float SEPARATION_STRENGTH = 3.0f; // Repulsion from neighbors
		static constexpr float SPAWN_DISTANCE = 2000.0f; // Spawn radius around player
		static constexpr int MAX_SPAWN_PER_FRAME = 3; // Spawn 3 fish per frame for faster population
		static constexpr float NORMAL_SPAWN_COOLDOWN = 0.5f; // Spawn every 0.5 seconds

		std::vector<FishObject*> _fishes = std::vector<FishObject*>();
		Random *_random = new Random();
		WorldControl *_world;
		WalkableWorldControl *_walkableWorld;
		bool _isSpawning = false;
		float _spawnCooldown = 0.0f;

	public:
		virtual ~BoidManager()
		{
			delete _random;
			delete _world;
			delete _walkableWorld;
		}

		BoidManager(WorldControl *world);

		void Update(GameTime *gameTime);

		/// <summary>
		/// Spawns fish around the player when underwater (Y &lt; 128 in scaled coords).
		/// In original MU: Position[1] is Y axis (depth), Position[2] is Z axis (height).
		/// Spawns gradually to avoid blocking the main thread
		/// </summary>
	private:
		void SpawnFish(Vector3 *heroPosition);

		/// <summary>
		/// Applies Boid algorithm (separation, alignment, cohesion) to a fish.
		/// NEW: Works with velocity-based system - modifies desired direction only.
		/// </summary>
		 void ApplyBoidBehavior(FishObject *fish, int fishIndex, GameTime *gameTime);

		/// <summary>
		/// Checks terrain boundaries and turns fish around if needed
		/// Based on original wall detection logic
		/// Fish avoid NoMove, Height, and SafeZone areas
		/// </summary>
		void CheckBoundaries(FishObject *fish, float terrainHeight);

		/// <summary>
		/// Clears all fish from the world
		/// </summary>
	public:
		void Clear();

		int getFishCount() const;
	};
}
