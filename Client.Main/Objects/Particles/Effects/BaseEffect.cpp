#include "BaseEffect.h"

using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Particles::Effects
{

	Client::Main::Objects::Particles::Particle *BaseEffect::getParticle() const
	{
		return Particle;
	}

	void BaseEffect::setParticle(Client::Main::Objects::Particles::Particle *value)
	{
		Particle = value;
	}
}
