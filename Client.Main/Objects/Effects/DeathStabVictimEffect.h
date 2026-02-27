#pragma once

#include "../EffectObject.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Objects { class WalkerObject; }

#nullable enable
using namespace Client::Main::Controllers;
using namespace Client::Main::Core::Utilities;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Effects
{
	/// <summary>
	/// Death Stab victim impact effect - creates lightning bolts between random bones
	/// on the victim's body for 35 frames after being struck.
	/// </summary>
	class DeathStabVictimEffect final : public EffectObject
	{
	private:
		static constexpr float VictimEffectLifeFrames = 35.0f;
		static constexpr float LightningScale = 20.0f;
		static constexpr int MaxActiveLightningBolts = 12;

		WalkerObject *const _victim;
		float _lifeFrames = 0;

	public:
		virtual ~DeathStabVictimEffect()
		{
			delete _victim;
		}

//C# TO C++ CONVERTER TODO TASK: Throw expressions are not converted by C# to C++ Converter:
//ORIGINAL LINE: public DeathStabVictimEffect(WalkerObject victim)
		DeathStabVictimEffect(WalkerObject *victim);

		void Update(GameTime *gameTime) override;

	private:
		void SpawnLightningBetweenBones();

		void DestroyOldLightningBolts();

		void RemoveSelf();
	};
}
