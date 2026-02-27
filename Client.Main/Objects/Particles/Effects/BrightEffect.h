#pragma once

#include "BaseEffect.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Objects::Particles::Effects { class DurationEffect; }
namespace Client::Main::Objects::Particles::Effects { class BaseEffect; }

using namespace Client::Main::Controllers;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Particles::Effects
{
	class BrightEffect : public BaseEffect
	{
	private:
		DurationEffect *_durationEffect;

	public:
		virtual ~BrightEffect()
		{
			delete _durationEffect;
		}

		void Init() override;

		void Update(GameTime *time) override;

		BaseEffect *Copy() override;

		static BrightEffect *Create();
	};
}
