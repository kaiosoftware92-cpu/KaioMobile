#pragma once

#include "../EffectObject.h"

using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Effects
{
	/// <summary>
	/// Top-level container that spawns magic circle + flares
	/// and destroys itself after _lifetime_ seconds.
	/// </summary>
	class LevelUpEffect : public EffectObject
	{
	private:
		static constexpr float _lifetimeTotal = 3.5f;
		float _lifetime = _lifetimeTotal;

	public:
		LevelUpEffect(Vector3 *position);

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
		Task *Load() override;

		void Update(GameTime *gameTime) override;
	};
}
