#pragma once

#include "../../Client.Main.Objects.ModelObject.h"

using namespace Client::Main::Objects::Effects; // Contains the particle system.
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Worlds::SelectWrold
{
	class WaterSplashObject : public ModelObject
	{
		// Reference to the water mist particle system.
	private:
		WaterMistParticleSystem *_particleSystem;
	public:
		virtual ~WaterSplashObject()
		{
			delete _particleSystem;
		}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
		Task *Load() override;
	};
}
