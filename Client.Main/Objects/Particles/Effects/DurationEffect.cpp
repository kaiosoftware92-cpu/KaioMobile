#include "DurationEffect.h"
#include "../Particle.h"
#include "../../../MuGame.h"

using namespace Client::Main::Controllers;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Particles::Effects
{

	float DurationEffect::getDuration() const
	{
		return Duration;
	}

	void DurationEffect::setDuration(float value)
	{
		Duration = value;
	}

	float DurationEffect::getMinDuration() const
	{
		return MinDuration;
	}

	void DurationEffect::setMinDuration(float value)
	{
		MinDuration = value;
	}

	float DurationEffect::getMaxDuration() const
	{
		return MaxDuration;
	}

	void DurationEffect::setMaxDuration(float value)
	{
		MaxDuration = value;
	}

	std::function<void(Client::Main::Objects::Particles::Particle*)> DurationEffect::getOnExpired() const
	{
		return OnExpired;
	}

	void DurationEffect::setOnExpired(const std::function<void(Client::Main::Objects::Particles::Particle*)> &value)
	{
		OnExpired = value;
	}

	void DurationEffect::Init()
	{
		setDuration(static_cast<float>(getMinDuration() + (MuGame::getRandom()->NextDouble() * (getMaxDuration() - getMinDuration()))));
	}

	void DurationEffect::Update(GameTime *time)
	{
		setDuration(getDuration() - FPSCounter::getInstance()->getFpsAnimationFactor());

		if (getDuration() <= 0)
		{
			if (getOnExpired() != nullptr && getParticle() != nullptr)
			{
				OnExpired(getParticle());
			}
			else
			{
				getParticle() == nullptr ? nullptr : getParticle()->Dispose();
			}
			return;
		}
	}

	BaseEffect *DurationEffect::Copy()
	{
		return Create(getMinDuration(), getMaxDuration());
	}

	DurationEffect *DurationEffect::Create(float minDuration, float maxDuration)
	{
		DurationEffect *tempVar = new DurationEffect();
		tempVar->setMinDuration(minDuration);
		tempVar->setMaxDuration(maxDuration);

//C# TO C++ CONVERTER TODO TASK: A 'delete tempVar' statement was not added since tempVar was used in a 'return' or 'throw' statement.
		return tempVar;
	}
}
