#pragma once

#include "../../UIControl.h"
#include <string>

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Controls::UI { class LabelControl; }

#nullable enable
using namespace Client::Main::Core::Client;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Controls::UI::Game::Hud
{
	/// <summary>
	/// Experience bar control - displays current level progress as percentage.
	/// Positioned near the skill quick slot at the bottom of the screen.
	/// </summary>
	class ExperienceBarControl : public UIControl
	{
	private:
		CharacterState *const _characterState;
		LabelControl *const _expLabel;

	public:
		virtual ~ExperienceBarControl()
		{
			delete _characterState;
			delete _expLabel;
		}

		ExperienceBarControl(CharacterState *characterState);

		void Update(GameTime *gameTime) override;

	private:
		void UpdateExpLabel();
	};
}
