#include "LevelUpEffect.h"
#include "LevelUpMagicCircle.h"
#include "LevelUpFlare.h"

using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Effects
{

	LevelUpEffect::LevelUpEffect(Vector3 *position)
	{
		setPosition(position);
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *LevelUpEffect::Load()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await EffectObject::Load();

		// magic circle - positioned slightly above ground
		Vector3 tempVar(0, 0, 10.0f);
		auto circle = new LevelUpMagicCircle(getPosition() + &tempVar);
		getWorld()->getObjects()->Add(circle);
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await circle->Load();

		// 20 flares - starting from slightly elevated position
		Vector3 *flareStartPos = getPosition() + new Vector3(0, 0, 25.0f);
		for (int i = 0; i < 30; i++)
		{
			auto flare = new LevelUpFlare(flareStartPos);
			getWorld()->getObjects()->Add(flare);
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
			await flare->Load();

//C# TO C++ CONVERTER TODO TASK: A 'delete flare' statement was not added since flare was passed to a method or constructor. Handle memory management manually.
		}

//C# TO C++ CONVERTER TODO TASK: A 'delete circle' statement was not added since circle was passed to a method or constructor. Handle memory management manually.
	}

	void LevelUpEffect::Update(GameTime *gameTime)
	{
		EffectObject::Update(gameTime);

		_lifetime -= static_cast<float>(gameTime->ElapsedGameTime.TotalSeconds);
		if (_lifetime <= 0.0f)
		{
			getWorld() == nullptr ? nullptr : getWorld()->RemoveObject(this);
			delete this;
		}
	}
}
