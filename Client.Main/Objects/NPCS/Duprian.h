#pragma once

#include "../NPCObject.h"
#include <string>

using namespace Client::Main::Content;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::NPCS
{
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [NpcInfo(543, "Gens Duprian Steward")] public class Duprian : NPCObject
	class Duprian : public NPCObject
	{
	private:
		static constexpr float ANIMATION_SPEED_MULTIPLIER = 2.0f;
		Random *const _rng = Random::Shared;
		int _loopsTarget = 0;
		float _idleSecondsRemaining = 0;

	public:
		virtual ~Duprian()
		{
			delete _rng;
		}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
		Task *Load() override;

	protected:
		void HandleClick() override;

	public:
		void Update(GameTime *gameTime) override;

	private:
		void ResetSequence();

		void PlayRandomGesture();
	};
}
