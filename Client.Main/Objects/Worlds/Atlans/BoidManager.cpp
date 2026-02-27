//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "BoidManager.h"
#include "FishObject.h"
#include "../../../Constants.h"
#include "../../../../Client.Data/ATT/TWFlags.h"

using namespace Client::Main::Controls;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Worlds::Atlans
{

	BoidManager::BoidManager(WorldControl *world)
	{
		_world = world;
		_walkableWorld = dynamic_cast<WalkableWorldControl*>(world);
	}

	void BoidManager::Update(GameTime *gameTime)
	{
		if (_walkableWorld == nullptr ? nullptr : _walkableWorld->getWalker() == nullptr)
		{
			return;
		}

		if (_world->Status != GameControlStatus::Ready)
		{
			return;
		}

		Vector3 *heroPosition = _walkableWorld->getWalker()->getPosition();
		float deltaTime = static_cast<float>(gameTime->ElapsedGameTime.TotalSeconds);

		// Update spawn cooldown
		if (_spawnCooldown > 0.0f)
		{
			_spawnCooldown -= deltaTime;
		}

		// Spawn new fish if needed
		if (_spawnCooldown <= 0.0f && !_isSpawning)
		{
			SpawnFish(heroPosition);
			_spawnCooldown = NORMAL_SPAWN_COOLDOWN;
		}

		for (int i = _fishes.size() - 1; i >= 0; i--)
		{
			auto fish = _fishes[i];

			if (fish->getStatus() == GameControlStatus::Disposed || fish->getHidden())
			{
				// Remove dead/hidden fish
				_world->getObjects()->Remove(fish);
				_fishes.erase(_fishes.begin() + i);
				continue;
			}

			// Check distance from hero - despawn if too far
			float distanceFromHero = fish->GetDistanceFromHero(heroPosition);
			if (distanceFromHero > 1500.0f)
			{
				_world->getObjects()->Remove(fish);
				_fishes.erase(_fishes.begin() + i);
				delete fish;
				continue;
			}

			// Check if fish is within valid bounds before accessing terrain
			// Scale world coordinates to terrain grid
			constexpr int TERRAIN_SIZE = 256;
			float terrainScale = Constants::TERRAIN_SCALE;
			int terrainX = static_cast<int>(fish->getPosition()->X / terrainScale);
			int terrainY = static_cast<int>(fish->getPosition()->Y / terrainScale);

			if (terrainX < 0 || terrainX >= TERRAIN_SIZE || terrainY < 0 || terrainY >= TERRAIN_SIZE)
			{
				// Out of bounds - despawn
				_world->getObjects()->Remove(fish);
				_fishes.erase(_fishes.begin() + i);
				delete fish;
				continue;
			}

			// IMPORTANT: Don't update fish here - WorldControl.Update() will call fish.Update()
			// which loads the model and handles the base update logic
			// We only update movement AI here

			// Skip AI updates if fish is not ready yet
			if (fish->getStatus() != GameControlStatus::Ready)
			{
				continue;
			}

			// Get terrain height at fish position (using world coordinates)
			float terrainHeight = _world->getTerrain()->RequestTerrainHeight(fish->getPosition()->X, fish->getPosition()->Y);

			// Update fish movement and environment interaction
			fish->UpdateMovement(gameTime, heroPosition, terrainHeight);

			// Apply boid algorithm
			ApplyBoidBehavior(fish, i, gameTime);

			// Apply calculated movement
			fish->ApplyMovement(gameTime);

			// Check boundaries and turn around if needed
			CheckBoundaries(fish, terrainHeight);
		}
	}

	void BoidManager::SpawnFish(Vector3 *heroPosition)
	{
		if (_fishes.size() >= MAX_BOIDS)
		{
			return;
		}

		// Already spawning, skip this frame
		if (_isSpawning)
		{
			return;
		}

		_isSpawning = true;

		// Spawn only a few fish per frame to avoid blocking
		int spawnCount = 0;
		int targetSpawnPerFrame = MAX_SPAWN_PER_FRAME;
		int maxAttempts = targetSpawnPerFrame * 5; // Try a few times to find valid positions
		int attempts = 0;

		while (spawnCount < targetSpawnPerFrame && _fishes.size() < MAX_BOIDS && attempts < maxAttempts)
		{
			attempts++;

			// Spawn in a larger area around player (up to SPAWN_DISTANCE)
			// Use circular distribution for more natural spawning
			float angle = static_cast<float>(_random->NextDouble() * M_PI * 2);
			float distance = static_cast<float>(_random->NextDouble() * SPAWN_DISTANCE * 0.5f) + SPAWN_DISTANCE * 0.5f; // 50-100% of spawn distance
			float offsetX = MathF::Cos(angle) * distance;
			float offsetY = MathF::Sin(angle) * distance;
			Vector3 *spawnPos = new Vector3(heroPosition->X + offsetX, heroPosition->Y + offsetY, heroPosition->Z); // Z will be set from terrain height

			// IMPORTANT: Terrain uses SCALED coordinates!
			// Original code: RequestTerrainHeight(o->Position[0], o->Position[1])
			// Position is in world units, terrain grid is 256x256
			// We need to scale world position to terrain grid
			constexpr int TERRAIN_SIZE = 256;

			// Scale world coordinates to terrain grid (divide by terrain scale)
			float terrainScale = Constants::TERRAIN_SCALE; // Usually 100
			int spawnX = static_cast<int>(spawnPos->X / terrainScale);
			int spawnY = static_cast<int>(spawnPos->Y / terrainScale);

			// Skip this spawn if out of bounds
			if (spawnX < 0 || spawnX >= TERRAIN_SIZE || spawnY < 0 || spawnY >= TERRAIN_SIZE)
			{
				delete spawnPos;
				continue;
			}

			// Check terrain flags before spawning - avoid NoMove, Height, and SafeZone
			auto spawnTerrainFlag = _world->getTerrain()->RequestTerrainFlag(spawnX, spawnY);
			if (spawnTerrainFlag->HasFlag(Client::Data::ATT::TWFlags::NoMove) || spawnTerrainFlag->HasFlag(Client::Data::ATT::TWFlags::Height) || spawnTerrainFlag->HasFlag(Client::Data::ATT::TWFlags::SafeZone))
			{
				delete spawnPos;
				continue; // Skip this spawn location
			}

			// Get terrain height at XY position (using world coordinates)
			// Original: o->Position[2] = RequestTerrainHeight(o->Position[0], o->Position[1]) + (float)(rand() % 200 + 150);
			// RequestTerrainHeight expects world coordinates, not grid coordinates
			float terrainHeight = _world->getTerrain()->RequestTerrainHeight(spawnPos->X, spawnPos->Y);

			// Set initial spawn height to fixed swim height
			constexpr float INITIAL_SWIM_HEIGHT = 80.0f;
			spawnPos->Z = terrainHeight + INITIAL_SWIM_HEIGHT;

			// Create fish object
			// NOTE: Don't set World property manually - it's set automatically when adding to World.Objects

			// Initialize random direction using MU Online's Direction system
			auto randomDirections = std::vector<Client::Main::Models::Direction> {Direction::West, Direction::SouthWest, Direction::South, Direction::SouthEast, Direction::East, Direction::NorthEast, Direction::North, Direction::NorthWest};
			auto randomDir = randomDirections[_random->Next(randomDirections.size())];
			Vector3 *initialAngle = randomDir::ToAngle();

			// Calculate initial velocity direction from the isometric angle
			float angleRad = initialAngle->Z;
			Vector3 *initialDirection = new Vector3(MathF::Cos(angleRad), MathF::Sin(angleRad), 0.0f);

			// Random scale variation: 1.7 to 2.3 (base is 2.0)
			float randomScale = 1.7f + static_cast<float>(_random->NextDouble()) * 0.6f;

			auto fish = new FishObject();
			fish->setType(static_cast<short>(_random->Next(0, 2) + 1));
			fish->setPosition(spawnPos);
			fish->setScale(randomScale);
			fish->setAngle(initialAngle);
			fish->setDirection(initialDirection);

			_fishes.push_back(fish);

			// Add to world - this will automatically set fish.World and Load() will be called in Update()
			_world->getObjects()->Add(fish);

			spawnCount++;

//C# TO C++ CONVERTER TODO TASK: A 'delete fish' statement was not added since fish was passed to a method or constructor. Handle memory management manually.
//C# TO C++ CONVERTER TODO TASK: A 'delete initialDirection' statement was not added since initialDirection was assigned to another object. Handle memory management manually.
//C# TO C++ CONVERTER TODO TASK: A 'delete spawnPos' statement was not added since spawnPos was assigned to another object. Handle memory management manually.
		}

		_isSpawning = false;
	}

	void BoidManager::ApplyBoidBehavior(FishObject *fish, int fishIndex, GameTime *gameTime)
	{
	   Vector3 *separation = Vector3::Zero;
	   Vector3 *alignment = Vector3::Zero;
	   Vector3 *cohesion = Vector3::Zero;
	   int neighborCount = 0;

	   float deltaTime = static_cast<float>(gameTime->ElapsedGameTime.TotalSeconds);

	   // Find neighbors and calculate boid forces

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
