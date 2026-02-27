//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "BirdManager.h"
#include "BirdObject.h"
#include "../../../Constants.h"
#include "../../../../Client.Data/ATT/TWFlags.h"

using namespace Client::Main::Controls;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Worlds::Lorencia
{

	BirdManager::BirdManager(WalkableWorldControl *world)
	{
		_world = world;
	}

	void BirdManager::Update(GameTime *gameTime)
	{
		if (_world == nullptr ? nullptr : _world->getWalker() == nullptr)
		{
			return;
		}

		Vector3 *heroPosition = _world->getWalker()->getPosition();
		float deltaTime = static_cast<float>(gameTime->ElapsedGameTime.TotalSeconds);

		// Update spawn cooldown
		_spawnCooldown -= deltaTime;

		// Spawn birds if needed
		if (_birds.size() < MAX_BIRDS && _spawnCooldown <= 0.0f && !_isSpawning)
		{
			SpawnBirds(heroPosition);
			_spawnCooldown = NORMAL_SPAWN_COOLDOWN;
		}

		// Update all birds
		for (int i = _birds.size() - 1; i >= 0; i--)
		{
			auto bird = _birds[i];

			// Check if bird is too far from hero - despawn
			float distanceFromHero = bird->GetDistanceFromHero(heroPosition);
			if (distanceFromHero > 2000.0f)
			{
				_world->getObjects()->Remove(bird);
				_birds.erase(_birds.begin() + i);
				delete bird;
				continue;
			}

			// Update movement behavior
			bird->UpdateMovement(gameTime, heroPosition);

			// Apply weak boid behavior (only when flying, not when landing/taking off)
			if (bird->getAIState() == BirdObject::BirdAIState::Flying)
			{
				ApplyBoidBehavior(bird, i, gameTime);
			}

			// Check boundaries (walls, safe zones)
			CheckBoundaries(bird);

			// Apply final movement
			bird->ApplyMovement(gameTime);
		}
	}

	void BirdManager::SpawnBirds(Vector3 *heroPosition)
	{
		_isSpawning = true;

		int spawnCount = 0;
		int maxAttempts = MAX_SPAWN_PER_FRAME * 5;

		for (int attempt = 0; attempt < maxAttempts && spawnCount < MAX_SPAWN_PER_FRAME; attempt++)
		{
			if (_birds.size() >= MAX_BIRDS)
			{
				break;
			}

			// Circular spawn distribution around hero
			float angle = static_cast<float>(_random->NextDouble() * M_PI * 2);
			float distance = static_cast<float>(_random->NextDouble() * SPAWN_DISTANCE * 0.5f) + SPAWN_DISTANCE * 0.5f;
			float offsetX = MathF::Cos(angle) * distance;
			float offsetY = MathF::Sin(angle) * distance;

			Vector3 *spawnPos = new Vector3(heroPosition->X + offsetX, heroPosition->Y + offsetY, 0.0f);

			// Validate spawn position is within terrain bounds
			constexpr int TERRAIN_SIZE = 256;
			float terrainScale = Constants::TERRAIN_SCALE;
			int spawnX = static_cast<int>(spawnPos->X / terrainScale);
			int spawnY = static_cast<int>(spawnPos->Y / terrainScale);

			// Skip if out of bounds
			if (spawnX < 0 || spawnX >= TERRAIN_SIZE || spawnY < 0 || spawnY >= TERRAIN_SIZE)
			{
				delete spawnPos;
				continue;
			}

			// Check terrain flags - avoid NoMove, Height, and SafeZone
			auto spawnTerrainFlag = _world->getTerrain()->RequestTerrainFlag(spawnX, spawnY);
			if (spawnTerrainFlag->HasFlag(Client::Data::ATT::TWFlags::NoMove) || spawnTerrainFlag->HasFlag(Client::Data::ATT::TWFlags::Height) || spawnTerrainFlag->HasFlag(Client::Data::ATT::TWFlags::SafeZone))
			{
				delete spawnPos;
				continue;
			}

			// Get terrain height
			float terrainHeight = _world->getTerrain()->RequestTerrainHeight(spawnPos->X, spawnPos->Y);

			// Spawn at flying height (200-600 above terrain)
			float spawnHeight = terrainHeight + 200.0f + static_cast<float>(_random->NextDouble() * 400.0f);

			spawnPos = new Vector3(spawnPos->X, spawnPos->Y, spawnHeight);

			// Random initial angle
			float randomAngle = static_cast<float>(_random->NextDouble() * MathF::PI * 2.0f);
			Vector3 *initialAngle = new Vector3(0.0f, 0.0f, randomAngle);

			// Calculate initial direction from angle
			float angleRad = initialAngle->Z;
			Vector3 *initialDirection = new Vector3(MathF::Cos(angleRad), MathF::Sin(angleRad), 0.0f);

			// Random scale variation: 0.75 to 1.0 (smaller birds)
			float randomScale = 0.75f + static_cast<float>(_random->NextDouble()) * 0.25f;

			auto bird = new BirdObject();
			bird->setPosition(spawnPos);
			bird->setScale(randomScale);
			bird->setAngle(initialAngle);
			bird->setDirection(initialDirection);

			_birds.push_back(bird);
			_world->getObjects()->Add(bird);

			spawnCount++;

//C# TO C++ CONVERTER TODO TASK: A 'delete bird' statement was not added since bird was passed to a method or constructor. Handle memory management manually.
//C# TO C++ CONVERTER TODO TASK: A 'delete initialDirection' statement was not added since initialDirection was assigned to another object. Handle memory management manually.
//C# TO C++ CONVERTER TODO TASK: A 'delete initialAngle' statement was not added since initialAngle was assigned to another object. Handle memory management manually.
//C# TO C++ CONVERTER TODO TASK: A 'delete spawnPos' statement was not added since spawnPos was assigned to another object. Handle memory management manually.
		}

		_isSpawning = false;
	}

	void BirdManager::ApplyBoidBehavior(BirdObject *bird, int birdIndex, GameTime *gameTime)
	{
		Vector3 *separation = Vector3::Zero;
		Vector3 *alignment = Vector3::Zero;
		Vector3 *cohesion = Vector3::Zero;
		int neighborCount = 0;

		float deltaTime = static_cast<float>(gameTime->ElapsedGameTime.TotalSeconds);

		// Find neighbors (only other flying birds)
		for (int i = 0; i < _birds.size(); i++)
		{
			if (i == birdIndex)
			{
				continue;
			}

			auto other = _birds[i];

			// Only flock with other flying birds
			if (other->getAIState() != BirdObject::BirdAIState::Flying)
			{
				continue;
			}

			float distance = Vector3::Distance(bird->getPosition(), other->getPosition());

			if (distance < NEIGHBOR_RADIUS && distance > 0.1f)
			{
				neighborCount++;

				// Separation: avoid collisions
				if (distance < SEPARATION_DISTANCE)
				{
					Vector3 *away = bird->getPosition() - other->getPosition();
					if (away->LengthSquared() > 0.001f)
					{
						away->Normalize();
						separation += away / distance;
					}
				}

				// Alignment
				alignment += other->getDirection();

				// Cohesion
				cohesion += other->getPosition();
			}
		}

		if (neighborCount > 0)
		{
			alignment /= neighborCount;
			cohesion /= neighborCount;

			cohesion = cohesion - bird->getPosition();
			if (cohesion->LengthSquared() > 0.001f)
			{
				cohesion->Normalize();
			}

			// Apply weak forces (birds have weak flocking)
			Vector3 *boidInfluence = separation * SEPARATION_STRENGTH + alignment * ALIGNMENT_STRENGTH + cohesion * COHESION_STRENGTH;

			boidInfluence *= deltaTime;

			Vector3 *currentDir = bird->getDirection();
			if (currentDir->LengthSquared() < 0.001f)
			{
				currentDir = Vector3::UnitX;
			}


//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
