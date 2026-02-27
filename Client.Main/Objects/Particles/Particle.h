#pragma once

#include "../WorldObject.h"
#include <vector>
#include <typeinfo>

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Objects { class WorldObject; }
namespace Client::Main::Objects::Particles { class ParticleSystemRegister; }

using namespace Client::Main::Objects::Particles::Effects;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Particles
{
	class Particle : public WorldObject
	{
	private:
		WorldObject *Object;
		std::vector<BaseEffect*> Effects = [];
		std::type_info ParticleType;
		ParticleSystemRegister *OwnerRegister;

	public:
		WorldObject *getObject() const;
		void setObject(WorldObject *value);
		std::vector<BaseEffect*> getEffects() const;
		void setEffects(const std::vector<BaseEffect*> &value);
		std::type_info getParticleType() const;
		ParticleSystemRegister *getOwnerRegister() const;
		void setOwnerRegister(ParticleSystemRegister *value);

		Particle(std::type_info particleType);

		void ConfigureForReuse(Vector3 *position, Vector3 *angle, float scale, std::vector<BaseEffect*> &effects, bool initializeEffects);

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
		Task *Load() override;

		void Update(GameTime *gameTime) override;
	};
}
