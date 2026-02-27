#pragma once

#include "BaseEffect.h"
#include <functional>

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Objects::Particles { class Particle; }
namespace Client::Main::Objects::Particles::Effects { class BaseEffect; }

using namespace Client::Main::Controllers;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Particles::Effects
{
	class DurationEffect : public BaseEffect
	{
	private:
		float Duration = 0;
		float MinDuration = 0;
		float MaxDuration = 0;
		std::function<void(Client::Main::Objects::Particles::Particle*)> OnExpired;

	public:
		float getDuration() const;
		void setDuration(float value);
		float getMinDuration() const;
		void setMinDuration(float value);
		float getMaxDuration() const;
		void setMaxDuration(float value);
		std::function<void(Client::Main::Objects::Particles::Particle*)> getOnExpired() const;
		void setOnExpired(std::function<void(Client::Main::Objects::Particles::Particle*)> value);

		void Init() override;

		void Update(GameTime *time) override;

		BaseEffect *Copy() override;

		static DurationEffect *Create(float minDuration, float maxDuration);
	};
}
