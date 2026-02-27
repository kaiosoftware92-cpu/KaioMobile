#pragma once

#include "../Particle.h"
#include <type_traits>

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Objects::Particles { class Particle; }

using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Particles::Effects
{
	class BaseEffect
	{
	private:
		Client::Main::Objects::Particles::Particle *Particle;

	public:
		Client::Main::Objects::Particles::Particle *getParticle() const;
		void setParticle(Client::Main::Objects::Particles::Particle *value);
		virtual void Init() = 0;
		virtual void Update(GameTime *time) = 0;

		template<typename T>
		T GetEffect()
		{
			static_assert(std::is_base_of<BaseEffect, T>::value, L"T must inherit from BaseEffect");

			return getParticle()->getEffects().OfType<T>().FirstOrDefault();
		}

		virtual BaseEffect *Copy() = 0;
	};
}
