#include "ParticleSystem.h"
#include "Particle.h"
#include "../../MuGame.h"
#include "../../Models/GameControlStatus.h"

using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Particles
{

	ParticleSystem::ParticleSystem()
	{
	}

	float ParticleSystem::RandomRegenerationTime()
	{
		return static_cast<float>(MuGame::getRandom()->NextDouble() * (_regenerationMax - _regenerationMin) + _regenerationMin);
	}

	void ParticleSystem::Update(GameTime *gameTime)
	{
		WorldObject::Update(gameTime);

		if (!getVisible())
		{
			return;
		}

		_regenerationTimer -= static_cast<float>(gameTime->ElapsedGameTime.TotalSeconds);

		if (_regenerationTimer <= 0 && getChildren()->getCount() < _maxParticles)
		{
			EmitParticle();
			_regenerationTimer = RandomRegenerationTime();
		}
	}

	void ParticleSystem::EmitParticle()
	{
		if (_particles.size() > 0 && getChildren()->getCount() < _maxParticles)
		{
			int randomIndex = MuGame::getRandom()->Next(_particles.size());
			auto particleType = _particles[randomIndex];
			auto particle = particleType->Emit();
			getChildren()->Add(particle);

			if (particle->getStatus() == Models::GameControlStatus::NonInitialized)
			{
				Task::Run([&] ()
				{
					particle->Load();
				});
			}
		}
	}

	ParticleSystem *ParticleSystem::SetMaxParticles(int max)
	{
		_maxParticles = max;
		return this;
	}

	ParticleSystem *ParticleSystem::SetRegeneration(float min, float max)
	{
		_regenerationMin = min;
		_regenerationMax = max;
		return this;
	}

	ParticleSystem *ParticleSystem::Create()
	{
		return new ParticleSystem();
	}

	void ParticleSystem::RecycleParticle(Particle *particle)
	{
		if (particle == nullptr)
		{
			return;
		}

		// Detach without disposing so we can reuse the instance.
		bool detached = getChildren()->Detach(particle);
		if (!detached)
		{
			return;
		}

		particle->getOwnerRegister() == nullptr ? nullptr : particle->getOwnerRegister()->ReturnToPool(particle);
	}
}
