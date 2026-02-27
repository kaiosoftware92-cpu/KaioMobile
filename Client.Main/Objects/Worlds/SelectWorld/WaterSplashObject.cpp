#include "WaterSplashObject.h"

using namespace Client::Main::Objects::Effects;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Worlds::SelectWrold
{

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *WaterSplashObject::Load()
	{
		_particleSystem = new WaterMistParticleSystem();
		_particleSystem->setEmissionRate(8.0f);
		Vector2 tempVar(0.1f, 3.0f);
		_particleSystem->setScaleRange(&tempVar);
		Vector2 tempVar2(5.0f, 13.0f);
		_particleSystem->setLifetimeRange(&tempVar2);
		Vector2 tempVar3(-8.0f, 8.0f);
		_particleSystem->setHorizontalVelocityRange(&tempVar3);
		Vector2 tempVar4(12.0f, 18.0f);
		_particleSystem->setUpwardVelocityRange(&tempVar4);
		Vector2 tempVar5(30.0f, 30.0f);
		_particleSystem->setSpawnRadius(&tempVar5);
		_particleSystem->setMaxDistance(5000.0f);
		_particleSystem->setScaleGrowth(0.5f);
		Color tempVar6(static_cast<unsigned char>(150), static_cast<unsigned char>(170), static_cast<unsigned char>(200), static_cast<unsigned char>(60));
		_particleSystem->setParticleColor(&tempVar6);
		_particleSystem->setPosition(getPosition());
		_particleSystem->setWorld(getWorld()); // Set World BEFORE Load()
		getWorld()->getObjects()->Add(_particleSystem);
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await _particleSystem->Load();
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await ModelObject::Load();
	}
}
