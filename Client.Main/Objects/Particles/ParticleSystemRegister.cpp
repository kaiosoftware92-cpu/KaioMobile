#include "ParticleSystemRegister.h"
#include "Particle.h"
#include "../../MuGame.h"
#include "../../Models/GameControlStatus.h"

using namespace Client::Main::Models;
using namespace Client::Main::Objects::Particles::Effects;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Particles
{

	ParticleSystem *ParticleSystemRegister::getSystem() const
	{
		return System;
	}

	std::type_info ParticleSystemRegister::getParticleType() const
	{
		return ParticleType;
	}

	void ParticleSystemRegister::setParticleType(const std::type_info &value)
	{
		ParticleType = value;
	}

	Vector3 *ParticleSystemRegister::getPositionMin() const
	{
		return PositionMin;
	}

	void ParticleSystemRegister::setPositionMin(Vector3 *value)
	{
		PositionMin = value;
	}

	Vector3 *ParticleSystemRegister::getPositionMax() const
	{
		return PositionMax;
	}

	void ParticleSystemRegister::setPositionMax(Vector3 *value)
	{
		PositionMax = value;
	}

	float ParticleSystemRegister::getScaleMin() const
	{
		return ScaleMin;
	}

	void ParticleSystemRegister::setScaleMin(float value)
	{
		ScaleMin = value;
	}

	float ParticleSystemRegister::getScaleMax() const
	{
		return ScaleMax;
	}

	void ParticleSystemRegister::setScaleMax(float value)
	{
		ScaleMax = value;
	}

	bool ParticleSystemRegister::getRotation() const
	{
		return Rotation;
	}

	void ParticleSystemRegister::setRotation(bool value)
	{
		Rotation = value;
	}

	std::vector<BaseEffect*> ParticleSystemRegister::getEffects() const
	{
		return Effects;
	}

	void ParticleSystemRegister::setEffects(const std::vector<BaseEffect*> &value)
	{
		Effects = value;
	}

	Particle *ParticleSystemRegister::Emit()
	{
		auto particle = RentParticle();

		return particle;
	}

	ParticleSystemRegister *ParticleSystemRegister::UseEffect(BaseEffect *effect)
	{
		getEffects().push_back(effect);
		return this;
	}

	ParticleSystemRegister *ParticleSystemRegister::SetPosition(Vector3 *min, Vector3 *max)
	{
		setPositionMin(min);
		setPositionMax(max);
		return this;
	}

	ParticleSystemRegister *ParticleSystemRegister::SetScale(float min, float max)
	{
		setScaleMin(min);
		setScaleMax(max);
		return this;
	}

	ParticleSystemRegister *ParticleSystemRegister::EnableRotation()
	{
		setRotation(true);
		return this;
	}

	float ParticleSystemRegister::RandomScale()
	{
		return static_cast<float>(MuGame::getRandom()->NextDouble() * (getScaleMax() - getScaleMin()) + getScaleMin());
	}

	Vector3 *ParticleSystemRegister::RandomPosition()
	{
		return new Vector3(getPositionMin()->X + static_cast<float>(MuGame::getRandom()->NextDouble() * (getPositionMax()->X - getPositionMin()->X)), getPositionMin()->Y + static_cast<float>(MuGame::getRandom()->NextDouble() * (getPositionMax()->Y - getPositionMin()->Y)), getPositionMin()->Z + static_cast<float>(MuGame::getRandom()->NextDouble() * (getPositionMax()->Z - getPositionMin()->Z)));
	}

	Vector3 *ParticleSystemRegister::RandomAngle()
	{
		if (!getRotation())
		{
			return new Vector3(0, 0, 0);
		}

		return new Vector3(static_cast<float>(MuGame::getRandom()->NextDouble() * MathF::PI * 2), static_cast<float>(MuGame::getRandom()->NextDouble() * MathF::PI * 2), static_cast<float>(MuGame::getRandom()->NextDouble() * MathF::PI * 2));
	}

	Particle *ParticleSystemRegister::RentParticle()
	{
		auto position = RandomPosition();
		auto angle = RandomAngle();
		auto scale = RandomScale();
		auto effects = getEffects().Select([&] (std::any x)
		{
			x::Copy();
		})->ToArray();

		for (int i = 0; i < effects.size(); i++)
		{
//C# TO C++ CONVERTER TODO TASK: C++ has no equivalent to C# pattern variables in 'is' expressions:
//ORIGINAL LINE: if (effects[i] is DurationEffect duration)
			if (effects[i]->type() == typeidstatic_cast<DurationEffect*>(duration))
			{
				duration->OnExpired = getSystem()->RecycleParticle;
			}
		}

		Particle *particle;
		if (_pool.size() > 0)
		{
			particle = _pool.pop_front();
			particle->setOwnerRegister(this);
			particle->setHidden(false);
			bool initNow = particle->getStatus() == Models::GameControlStatus::Ready;
			particle->ConfigureForReuse(position, angle, scale, effects, initNow);
		}
		else
		{
			particle = new Particle(getParticleType());
			particle->setOwnerRegister(this);
			particle->ConfigureForReuse(position, angle, scale, effects, false);
		}

//C# TO C++ CONVERTER TODO TASK: A 'delete particle' statement was not added since particle was used in a 'return' or 'throw' statement.
		return particle;
	}

	void ParticleSystemRegister::ReturnToPool(Particle *particle)
	{
		if (particle == nullptr)
		{
			return;
		}

		particle->setHidden(true);
		particle->setEffects(Array::Empty<BaseEffect*>());
		particle->setOwnerRegister(this);
		_pool.push_back(particle);
	}
}
