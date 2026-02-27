#pragma once

#include "ParticleSystem.h"
#include <vector>
#include <deque>
#include <typeinfo>

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Objects::Particles { class ParticleSystem; }
namespace Client::Main::Objects::Particles { class Particle; }

using namespace Client::Main::Models;
using namespace Client::Main::Objects::Particles::Effects;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Particles
{
	class ParticleSystemRegister(ParticleSystem issuer)
	{
	private:
		ParticleSystem *System = issuer;
		std::type_info ParticleType;
		Vector3 *PositionMin = new Vector3(0, 0, 0);
		Vector3 *PositionMax = new Vector3(0, 0, 0);
		float ScaleMin = 1.0f;
		float ScaleMax = 1.0f;
		bool Rotation = false;
		std::vector<BaseEffect*> Effects = [];

	public:
		ParticleSystem *getSystem() const;
		std::type_info getParticleType() const;
		void setParticleType(const std::type_info &value);
		Vector3 *getPositionMin() const;
		void setPositionMin(Vector3 *value);
		Vector3 *getPositionMax() const;
		void setPositionMax(Vector3 *value);
		float getScaleMin() const;
		void setScaleMin(float value);
		float getScaleMax() const;
		void setScaleMax(float value);
		bool getRotation() const;
		void setRotation(bool value);
		std::vector<BaseEffect*> getEffects() const;
		void setEffects(const std::vector<BaseEffect*> &value);
	private:
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private readonly Queue<Particle> _pool = new();
		std::deque<Particle*> _pool = std::deque<Particle*>();

	public:
		Particle *Emit();

		ParticleSystemRegister *UseEffect(BaseEffect *effect);

		ParticleSystemRegister *SetPosition(Vector3 *min, Vector3 *max);

		ParticleSystemRegister *SetScale(float min, float max);

		ParticleSystemRegister *EnableRotation();

	private:
		float RandomScale();

		Vector3 *RandomPosition();

		Vector3 *RandomAngle();

		Particle *RentParticle();

	public:
		void ReturnToPool(Particle *particle);
	};
}
