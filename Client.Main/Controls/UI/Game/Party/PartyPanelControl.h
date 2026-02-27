#pragma once

#include "../../UIControl.h"
#include <string>

using namespace Client::Main::Core::Client;
using namespace Client::Main::Models;
using namespace Microsoft::Extensions::Logging;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Controls::UI::Game::Party
{
	class PartyPanelControl : public UIControl
	{
	private:
		static constexpr int VerticalSpacing = 3;
		static constexpr double UpdateIntervalSeconds = 5.0;

		PartyManager *_partyManager;
		ILogger<PartyPanelControl*> *const _logger;
		CharacterState *_characterState;

		double _timeSinceLastUpdate = 0; // Timer

	public:
		PartyPanelControl();

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
		Task *Load() override;

	private:
		void OnPartyUpdated();

		bool IsCurrentPlayer(PartyMemberInfo *member);

	public:
		void Update(GameTime *gameTime) override;

		virtual ~PartyPanelControl();
	};
}
