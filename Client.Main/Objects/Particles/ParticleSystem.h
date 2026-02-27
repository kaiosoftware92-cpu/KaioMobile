#pragma once

#include "../WorldObject.h"
#include "ParticleSystemRegister.h"
#include <vector>
#include <type_traits>

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Objects::Particles { class ParticleSystemRegister; }
namespace Client::Main::Objects::Particles { class Particle; }

using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Particles
{
	class ParticleSystem : public WorldObject
	{
	private:
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private readonly List<ParticleSystemRegister> _particles = [];
		std::vector<ParticleSystemRegister*> _particles = [];

		int _maxParticles = 100;
		float _regenerationTimer = 0;
		float _regenerationMin = 0.5f;
		float _regenerationMax = 2.0f;

	public:
		ParticleSystem();

	private:
		float RandomRegenerationTime();

	public:
		void Update(GameTime *gameTime) override;

	private:
		void EmitParticle();

	public:
		template<typename T>
		ParticleSystemRegister *Register()
		{
			static_assert(std::is_base_of<WorldObject, T>::value, L"T must inherit from WorldObject");

			auto register_Keyword = new ParticleSystemRegister(this);
			register_Keyword->setParticleType(typeid(T));
			_particles.push_back(register_Keyword);

//C# TO C++ CONVERTER TODO TASK: A 'delete @register' statement was not added since @register was passed to a method or constructor. Handle memory management manually.
			return register_Keyword;
		}

		ParticleSystem *SetMaxParticles(int max);

		ParticleSystem *SetRegeneration(float min, float max);

		static ParticleSystem *Create();

		void RecycleParticle(Particle *particle);
	};
}
