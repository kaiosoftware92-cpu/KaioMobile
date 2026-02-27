#include "BrightEffect.h"
#include "DurationEffect.h"
#include "../Particle.h"
#include "../../../MuGame.h"

using namespace Client::Main::Controllers;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Particles::Effects
{

	void BrightEffect::Init()
	{
		_durationEffect = GetEffect<DurationEffect*>();
		getParticle()->setAlpha(0);
	}

	void BrightEffect::Update(GameTime *time)
	{
		if (getParticle() == nullptr)
		{
			return;
		}

		if (_durationEffect != nullptr && _durationEffect->getDuration() < 15)
		{
			getParticle()->setAlpha(getParticle()->getAlpha() - FPSCounter::getInstance()->getFpsAnimationFactor() * 0.2f);
		}
		if (getParticle()->getAlpha() < 1)
		{
			getParticle()->setAlpha(getParticle()->getAlpha() + FPSCounter::getInstance()->getFpsAnimationFactor() * (MuGame::getRandom()->Next() % 2 + 2) * 0.1f);
		}
		else
		{
			getParticle()->setAlpha(1);
		}
	}

	BaseEffect *BrightEffect::Copy()
	{
		return Create();
	}

	BrightEffect *BrightEffect::Create()
	{
		return new BrightEffect();
	}
}
