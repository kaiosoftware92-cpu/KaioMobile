//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "ButterflyManager.h"
#include "ButterflyObject.h"
#include "../../../Constants.h"
#include "../../../../Client.Data/ATT/TWFlags.h"

using namespace Client::Main::Controls;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Worlds::Noria
{

	ButterflyManager::ButterflyManager(WalkableWorldControl *world)
	{
		_world = world;
	}

	void ButterflyManager::Update(GameTime *gameTime)
	{
		if (_world == nullptr ? nullptr : _world->getWalker() == nullptr)
		{
			return;
		}

		Vector3 *heroPosition = _world->getWalker()->getPosition();
		float deltaTime = static_cast<float>(gameTime->ElapsedGameTime.TotalSeconds);

		// Update spawn cooldown
		_spawnCooldown -= deltaTime;

		// Spawn butterflies if needed
		if (_butterflies.size() < MAX_BUTTERFLIES && _spawnCooldown <= 0.0f && !_isSpawning)
		{
			SpawnButterflies(heroPosition);
			_spawnCooldown = NORMAL_SPAWN_COOLDOWN;
		}

		// Update all butterflies
		for (int i = _butterflies.size() - 1; i >= 0; i--)
		{
			auto butterfly = _butterflies[i];

			// Check if butterfly is too far from hero - despawn
			float distanceFromHero = butterfly->GetDistanceFromHero(heroPosition);
			if (distanceFromHero > 1500.0f)
			{
				_world->getObjects()->Remove(butterfly);
				_butterflies.erase(_butterflies.begin() + i);
				delete butterfly;
				continue;
			}

			// Get terrain height at butterfly position
			float terrainHeight = _world->getTerrain()->RequestTerrainHeight(butterfly->getPosition()->X, butterfly->getPosition()->Y);

			// Update movement behavior
			butterfly->UpdateMovement(gameTime, heroPosition, terrainHeight);

			// Apply weak boid behavior (butterflies are less social than fish)
			ApplyBoidBehavior(butterfly, i, gameTime);

			// Check boundaries (walls, safe zones)
			CheckBoundaries(butterfly, terrainHeight);

			// Apply final movement
			butterfly->ApplyMovement(gameTime, terrainHeight);
		}
	}

	void ButterflyManager::SpawnButterflies(Vector3 *heroPosition)
	{
		_isSpawning = true;

		int spawnCount = 0;
		int maxAttempts = MAX_SPAWN_PER_FRAME * 5; // Try 5 times per butterfly

		for (int attempt = 0; attempt < maxAttempts && spawnCount < MAX_SPAWN_PER_FRAME; attempt++)
		{
			if (_butterflies.size() >= MAX_BUTTERFLIES)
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

			// Random initial height above terrain (50-300)
			float initialHeight = terrainHeight + 50.0f + static_cast<float>(_random->NextDouble() * 250.0f);

			spawnPos = new Vector3(spawnPos->X, spawnPos->Y, initialHeight);

			// Random initial angle
			float randomAngle = static_cast<float>(_random->NextDouble() * MathF::PI * 2.0f);
			Vector3 *initialAngle = new Vector3(0.0f, 0.0f, randomAngle);

			// Calculate initial direction from angle
			float angleRad = initialAngle->Z;
			Vector3 *initialDirection = new Vector3(MathF::Cos(angleRad), MathF::Sin(angleRad), 0.0f);

			// Random scale variation: 0.8 to 1.2
			float randomScale = 0.7f + static_cast<float>(_random->NextDouble()) * 0.4f;

			auto butterfly = new ButterflyObject();
			butterfly->setPosition(spawnPos);
			butterfly->setScale(randomScale);
			butterfly->setAngle(initialAngle);
			butterfly->setDirection(initialDirection);

			_butterflies.push_back(butterfly);
			_world->getObjects()->Add(butterfly);

			spawnCount++;

//C# TO C++ CONVERTER TODO TASK: A 'delete butterfly' statement was not added since butterfly was passed to a method or constructor. Handle memory management manually.
//C# TO C++ CONVERTER TODO TASK: A 'delete initialDirection' statement was not added since initialDirection was assigned to another object. Handle memory management manually.
//C# TO C++ CONVERTER TODO TASK: A 'delete initialAngle' statement was not added since initialAngle was assigned to another object. Handle memory management manually.
//C# TO C++ CONVERTER TODO TASK: A 'delete spawnPos' statement was not added since spawnPos was assigned to another object. Handle memory management manually.
		}

		_isSpawning = false;
	}

	void ButterflyManager::ApplyBoidBehavior(ButterflyObject *butterfly, int butterflyIndex, GameTime *gameTime)
	{
		Vector3 *separation = Vector3::Zero;
		Vector3 *alignment = Vector3::Zero;
		Vector3 *cohesion = Vector3::Zero;
		int neighborCount = 0;

		float deltaTime = static_cast<float>(gameTime->ElapsedGameTime.TotalSeconds);

		// Find neighbors
		for (int i = 0; i < _butterflies.size(); i++)
		{
			if (i == butterflyIndex)
			{
				continue;
			}

			auto other = _butterflies[i];
			float distance = Vector3::Distance(butterfly->getPosition(), other->getPosition());

			if (distance < NEIGHBOR_RADIUS && distance > 0.1f)
			{
				neighborCount++;

				// Separation: avoid collisions
				if (distance < SEPARATION_DISTANCE)
				{
					Vector3 *away = butterfly->getPosition() - other->getPosition();
					if (away->LengthSquared() > 0.001f)
					{
						away->Normalize();
						separation += away / distance;
					}
				}

				// Weak alignment
				alignment += other->getDirection();

				// Weak cohesion
				cohesion += other->getPosition();
			}
		}

		if (neighborCount > 0)
		{
			alignment /= neighborCount;
			cohesion /= neighborCount;

			cohesion = cohesion - butterfly->getPosition();
			if (cohesion->LengthSquared() > 0.001f)
			{
				cohesion->Normalize();
			}

			// Apply very weak forces (butterflies are independent)
			Vector3 *boidInfluence = separation * SEPARATION_STRENGTH + alignment * ALIGNMENT_STRENGTH + cohesion * COHESION_STRENGTH;

			boidInfluence *= deltaTime;

			Vector3 *currentDir = butterfly->getDirection();
			if (currentDir->LengthSquared() < 0.001f)
			{
				currentDir = Vector3::UnitX;
			}

			butterfly->setDirection(currentDir + boidInfluence);
		}
	}

	void ButterflyManager::CheckBoundaries(ButterflyObject *butterfly, float terrainHeight)
	{

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
