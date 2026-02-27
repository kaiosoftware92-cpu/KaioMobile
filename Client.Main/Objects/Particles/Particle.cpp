#include "Particle.h"
#include "ParticleSystemRegister.h"
#include "../../Models/GameControlStatus.h"

using namespace Client::Main::Objects::Particles::Effects;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Particles
{

	WorldObject *Particle::getObject() const
	{
		return Object;
	}

	void Particle::setObject(WorldObject *value)
	{
		Object = value;
	}

	std::vector<BaseEffect*> Particle::getEffects() const
	{
		return Effects;
	}

	void Particle::setEffects(const std::vector<BaseEffect*> &value)
	{
		Effects = value;
	}

	std::type_info Particle::getParticleType() const
	{
		return ParticleType;
	}

	ParticleSystemRegister *Particle::getOwnerRegister() const
	{
		return OwnerRegister;
	}

	void Particle::setOwnerRegister(ParticleSystemRegister *value)
	{
		OwnerRegister = value;
	}

	Particle::Particle(std::type_info particleType)
	{
		ParticleType = particleType;
		setObject(dynamic_cast<WorldObject*>(Activator::CreateInstance(getParticleType())));
		getChildren()->Add(getObject());
	}

	void Particle::ConfigureForReuse(Vector3 *position, Vector3 *angle, float scale, std::vector<BaseEffect*> &effects, bool initializeEffects)
	{
		setPosition(position);
		setAngle(angle);
		setScale(scale);
		setAlpha(1.0f);
		setHidden(false);
		setEffects(effects ? effects : Array::Empty<BaseEffect*>());

		if (getEffects().size() > 0)
		{
			for (auto i = 0; i < getEffects().size(); i++)
			{
				getEffects()[i]->setParticle(this);
				if (initializeEffects)
				{
					getEffects()[i]->Init();
				}
			}
		}
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *Particle::Load()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await WorldObject::Load();

		for (auto i = 0; i < getEffects().size(); i++)
		{
			getEffects()[i]->setParticle(this);
			getEffects()[i]->Init();
		}
	}

	void Particle::Update(GameTime *gameTime)
	{
		WorldObject::Update(gameTime);

		if (getStatus() != Models::GameControlStatus::Ready)
		{
			return;
		}

		for (auto i = 0; i < getEffects().size(); i++)
		{
			getEffects()[i]->Update(gameTime);
		}
	}
}
