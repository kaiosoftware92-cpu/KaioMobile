#pragma once

#include "../NPCObject.h"
#include <vector>

using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Controls;
using namespace Client::Main::Controls::UI::Game;
using namespace Client::Main::Models;
using namespace Client::Main::Networking;
using namespace Client::Main::Objects::Effects;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::NPCS
{
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [NpcInfo(251, "Hanzo The Blacksmith")] public class Hanzo : NPCObject
	class Hanzo : public NPCObject
	{
	public:
		virtual ~Hanzo()
		{
			delete _rng;
		}

		bool getCanRepair() const override;

	private:
		static const std::vector<unsigned short> Sequence;

		int _loopsTarget = 0;
		float _idleSecondsRemaining = 0;
		int _lastFrame = -1;

		Random *const _rng = Random::Shared;

	public:
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
		Task *Load() override;

	protected:
		void HandleClick() override;

	public:
		void Update(GameTime *gameTime) override;

	private:
		void ResetSequence();

		void PlayStepOne();

		void PlayStepTwo();
	};
}
