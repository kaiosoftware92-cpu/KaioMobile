//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "NoriaLeafAmbientEffect.h"
#include "../../../Models/GameControlStatus.h"
#include "../../../MuGame.h"

using namespace Client::Main::Configuration;
using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Controls;
using namespace Client::Main::Graphics;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Worlds::Noria
{

	NoriaLeafAmbientEffect::NoriaLeafAmbientEffect(WalkableWorldControl *world, NoriaLeafEffectSettings *settings) : _world(world), _spawnRate(MathF::Max(0.0f, settings->getSpawnRate())), _maxParticles(std::max(1, settings->getMaxParticles())), _minLifetime(minLifetime), _maxLifetime(maxLifetime), _fadeInDuration(MathF::Max(0.0f, settings->getFadeInDuration())), _fadeOutDuration(MathF::Max(0.0f, settings->getFadeOutDuration())), _minHorizontalSpeed(MathF::Max(0.0f, MathF::Min(settings->getMinHorizontalSpeed(), settings->getMaxHorizontalSpeed()))), _maxHorizontalSpeed(MathF::Max(_minHorizontalSpeed + 0.01f, MathF::Max(settings->getMinHorizontalSpeed(), settings->getMaxHorizontalSpeed()))), _verticalSpeedRange(MathF::Max(0.0f, settings->getVerticalSpeedRange())), _driftStrength(MathF::Max(0.0f, settings->getDriftStrength())), _gravity(MathF::Max(0.0f, settings->getGravity())), _groundFadeTime(MathF::Max(0.1f, settings->getGroundFadeTime())), _maxDistanceSq(distance * distance), _baseScale(MathF::Max(3.0f, settings->getBaseScale())), _scaleVariance(MathF::Max(0.0f, settings->getScaleVariance())), _tiltStrength(MathF::Max(0.0f, settings->getTiltStrength())), _swayStrength(MathF::Max(0.0f, settings->getSwayStrength())), _texturePath(settings->getTexturePath();
_texturePath = texturePaths != nullptr && texturePaths->Length > 0 ? texturePaths[MuGame::getRandom()->Next(texturePaths->Length)] : (tempVar != nullptr) ? tempVar : L"World4/leaf01.tga")
{

		float minLifetime = MathF::Max(0.5f, settings->getMinLifetime());
		float maxLifetime = MathF::Max(minLifetime, settings->getMaxLifetime());

		float distance = MathF::Max(100.0f, settings->getMaxDistance());

		auto texturePaths = settings->getTexturePaths();

		setIsTransparent(true);
		BoundingBox tempVar2(new Vector3(-SpawnOffsetX, -SpawnOffsetBack, -(SpawnHeightMin + 200.0f)), new Vector3(SpawnOffsetX, SpawnOffsetForward, SpawnHeightMax + 200.0f));
		setBoundingBoxLocal(&tempVar2);
}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async override Task LoadContent()
	Task *NoriaLeafAmbientEffect::LoadContent()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await TextureLoader::getInstance()->Prepare(_texturePath);
		Texture2D tempVar = TextureLoader.getInstance().GetTexture2D(_texturePath);
		_texture = (tempVar != nullptr) ? tempVar : GraphicsManager::getInstance()->getPixel();

		_vertices = std::vector<VertexPositionColorTexture*>(_maxParticles * 4);
		_indices = std::vector<short>(_maxParticles * 6);

		for (int i = 0; i < _maxParticles; i++)
		{
			int v = i * 4;
			int idx = i * 6;
			_indices[idx] = static_cast<short>(v);
			_indices[idx + 1] = static_cast<short>(v + 1);
			_indices[idx + 2] = static_cast<short>(v + 2);
			_indices[idx + 3] = static_cast<short>(v);
			_indices[idx + 4] = static_cast<short>(v + 2);
			_indices[idx + 5] = static_cast<short>(v + 3);
		}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await EffectObject::LoadContent();
	}

	void NoriaLeafAmbientEffect::Update(GameTime *gameTime)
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
				particle.RollSpeed = 0.0f;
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

	void NoriaLeafAmbientEffect::ApplyAirForces(LeafParticle &particle, float dt)
	{
		Vector3 *randomDrift = new Vector3(RandomRange(-1.0f, 1.0f) * (_driftStrength * 0.25f), RandomRange(-1.0f, 1.0f) * (_driftStrength * 0.25f), RandomRange(-0.5f, 0.5f) * (_driftStrength * 0.18f));
		particle.Velocity += randomDrift * dt;

		particle.Velocity->X = MathHelper::Lerp(particle.Velocity->X, 0.0f, 0.2f * dt);
		particle.Velocity->Y = MathHelper::Lerp(particle.Velocity->Y, 0.0f, 0.2f * dt);

		particle.Velocity->Z -= _gravity * dt;
		float maxFallSpeed = _verticalSpeedRange;
		particle.Velocity->Z = MathHelper::Clamp(particle.Velocity->Z, -maxFallSpeed, maxFallSpeed * 0.25f);

		float sway = MathF::Sin((_time * particle.SwaySpeed) + particle.SwayPhase);
		float lift = MathF::Cos((_time * particle.SwaySpeed * 0.7f) + particle.SwayPhase * 0.35f);
		particle.Position->X += sway * (_swayStrength * dt * 0.45f);
		particle.Position->Y += sway * (_swayStrength * dt * 0.35f);
		particle.Position->Z += lift * (_swayStrength * dt * 0.22f);

		Vector2 *softWind = new Vector2(18.0f, -12.0f);
		particle.Velocity->X += softWind->X * dt * 0.15f;
		particle.Velocity->Y += softWind->Y * dt * 0.15f;

		particle.RollAngle += particle.RollSpeed * dt * 0.4f;
		if (particle.RollAngle > MathF::Tau)
		{
			particle.RollAngle -= MathF::Tau;
		}
		else if (particle.RollAngle < 0.0f)
		{
			particle.RollAngle += MathF::Tau;
		}

		delete softWind;

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
