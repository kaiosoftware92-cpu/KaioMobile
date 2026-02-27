//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "DeviasSnowAmbientEffect.h"
#include "../../../Models/GameControlStatus.h"
#include "../../../MuGame.h"

using namespace Client::Main::Configuration;
using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Controls;
using namespace Client::Main::Graphics;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Worlds::Devias
{

	DeviasSnowAmbientEffect::DeviasSnowAmbientEffect(WalkableWorldControl *world, DeviasSnowEffectSettings *settings) : _world(world), _spawnRate(MathF::Max(0.0f, settings->getSpawnRate())), _maxParticles(std::max(1, settings->getMaxParticles())), _minLifetime(minLifetime), _maxLifetime(maxLifetime), _fadeInDuration(MathF::Max(0.0f, settings->getFadeInDuration())), _fadeOutDuration(MathF::Max(0.0f, settings->getFadeOutDuration())), _minHorizontalSpeed(MathF::Max(0.0f, MathF::Min(settings->getMinHorizontalSpeed(), settings->getMaxHorizontalSpeed()))), _maxHorizontalSpeed(MathF::Max(_minHorizontalSpeed + 0.01f, MathF::Max(settings->getMinHorizontalSpeed(), settings->getMaxHorizontalSpeed()))), _verticalSpeedRange(MathF::Max(10.0f, settings->getVerticalSpeedRange())), _driftStrength(MathF::Max(0.0f, settings->getDriftStrength())), _gravity(MathF::Max(0.0f, settings->getGravity())), _groundFadeTime(MathF::Max(0.1f, settings->getGroundFadeTime())), _maxDistanceSq(distance * distance), _baseScale(MathF::Max(3.0f, settings->getBaseScale())), _scaleVariance(MathF::Max(0.0f, settings->getScaleVariance())), _tiltStrength(MathF::Max(0.0f, settings->getTiltStrength())), _swayStrength(MathF::Max(0.0f, settings->getSwayStrength())), _windBias(new Vector2(settings->getHorizontalBiasX(), settings->getHorizontalBiasY()))
	{

		float minLifetime = MathF::Max(0.5f, settings->getMinLifetime());
		float maxLifetime = MathF::Max(minLifetime, settings->getMaxLifetime());

		float distance = MathF::Max(200.0f, settings->getMaxDistance());

		auto configuredPaths = settings->getTexturePaths();
		if (!configuredPaths.empty() && configuredPaths.size() > 0)
		{
			auto unique = std::unordered_set<std::wstring>(StringComparer::OrdinalIgnoreCase);
			auto list = std::vector<std::wstring>();
			for (auto path : configuredPaths)
			{
				if (!StringHelper::isEmptyOrWhiteSpace(path) && unique.insert(path))
				{
					list.push_back(path);
				}
			}
			if (list.empty())
			{
				std::wstring tempVar = settings.getTexturePath();
				list.push_back((tempVar != nullptr) ? tempVar : L"World3/leaf01.OZJ");
			}
			_texturePaths = list.ToArray();
		}
		else
		{
			std::wstring tempVar2 = settings.getTexturePath();
			auto defaultList = std::unordered_set<std::wstring> {(tempVar2 != nullptr) ? tempVar2 : L"World3/leaf01.OZJ", L"World3/leaf02.OZJ"};
			_texturePaths = (std::vector<std::wstring>(defaultList))->ToArray();
		}

		setIsTransparent(true);
		BoundingBox tempVar3(new Vector3(-SpawnOffsetX, -SpawnOffsetBack, -(SpawnHeightMin + 200.0f)), new Vector3(SpawnOffsetX, SpawnOffsetForward, SpawnHeightMax + 220.0f));
		setBoundingBoxLocal(&tempVar3);
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async override Task LoadContent()
	Task *DeviasSnowAmbientEffect::LoadContent()
	{
		_textures = std::vector<Texture2D*>(_texturePaths.size());
		_verticesPerTexture = std::vector<std::vector<VertexPositionColorTexture*>>(_texturePaths.size());
		_indicesPerTexture = std::vector<std::vector<short>>(_texturePaths.size());
		_renderCounts = std::vector<int>(_texturePaths.size());

		for (int i = 0; i < _texturePaths.size(); i++)
		{
			std::wstring path = _texturePaths[i];
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
			await TextureLoader::getInstance()->Prepare(path);
			Texture2D tempVar = TextureLoader.getInstance().GetTexture2D(path);
			auto rawTexture = (tempVar != nullptr) ? tempVar : GraphicsManager::getInstance()->getPixel();
			_textures[i] = CreateMaskedTexture(rawTexture);

			auto vertices = std::vector<VertexPositionColorTexture*>(_maxParticles * 4);
			auto indices = std::vector<short>(_maxParticles * 6);
			for (int p = 0; p < _maxParticles; p++)
			{
				int vOffset = p * 4;
				int iOffset = p * 6;
				indices[iOffset] = static_cast<short>(vOffset);
				indices[iOffset + 1] = static_cast<short>(vOffset + 1);
				indices[iOffset + 2] = static_cast<short>(vOffset + 2);
				indices[iOffset + 3] = static_cast<short>(vOffset);
				indices[iOffset + 4] = static_cast<short>(vOffset + 2);
				indices[iOffset + 5] = static_cast<short>(vOffset + 3);
			}
			_verticesPerTexture[i] = vertices;
			_indicesPerTexture[i] = indices;
		}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await EffectObject::LoadContent();
	}

	void DeviasSnowAmbientEffect::Update(GameTime *gameTime)
	{
		auto walker = _world == nullptr ? nullptr : _world->getWalker();
		if (walker != nullptr)
		{
			setPosition(walker->getPosition());
		}

		EffectObject::Update(gameTime);
		if (getStatus() != Client::Main::Models::GameControlStatus::Ready || walker == nullptr)
		{
			return;
		}

		float dt = static_cast<float>(gameTime->ElapsedGameTime.TotalSeconds);
		if (dt <= 0.0f)
		{
			return;
		}

		_time += dt;
		Vector3 *heroPosition = walker->getPosition();

		if (_needsInitialFill)
		{
			PrefillParticles(heroPosition);
		}

		for (int i = _particles.size() - 1; i >= 0; i--)
		{
			auto particle = _particles[i];
			particle.Age += dt;

			if (!particle.Grounded && particle.Age >= particle.Lifetime)
			{
				RemoveParticle(i);
				continue;
			}

			if (!particle.Grounded)
			{
				ApplyAirForces(particle, dt);
			}

			particle.Position += particle.Velocity * dt;

			float terrainHeight = RequestTerrainHeight(particle.Position->X, particle.Position->Y, heroPosition->Z);
			if (!particle.Grounded && particle.Position->Z <= terrainHeight)
			{
				particle.Position->Z = terrainHeight;
				particle.Velocity = Vector3::Zero;
				particle.RollSpeed *= 0.4f;
				particle.SwaySpeed *= 0.5f;
				particle.TiltSpeed *= 0.5f;
				particle.Grounded = true;
				particle.GroundTimer = 0.0f;
			}

			if (particle.Grounded)
			{
				particle.GroundTimer += dt;
				if (particle.GroundTimer >= _groundFadeTime)
				{
					RemoveParticle(i);
					continue;
				}
			}

			Vector2 *planarOffset = new Vector2(particle.Position->X - heroPosition->X, particle.Position->Y - heroPosition->Y);
			if (planarOffset->LengthSquared() > _maxDistanceSq)
			{
				RemoveParticle(i);

				delete planarOffset;
				continue;
			}

			_particles[i] = particle;

			delete planarOffset;
		}

		EmitNewParticles(heroPosition, dt);
	}


//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
