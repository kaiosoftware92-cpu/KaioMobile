#pragma once

#include "../../UIControl.h"
#include <vector>

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Controls::UI::Game::Buffs { class BuffSlotControl; }

#nullable enable
using namespace Client::Main::Core::Client;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Controls::UI::Game::Buffs
{
	/// <summary>
	/// Panel displaying all active buffs in the top-left corner of the game screen.
	/// Shows buffs in a horizontal row without borders.
	/// </summary>
	class ActiveBuffsPanel : public UIControl
	{
	private:
		CharacterState *const _characterState;
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private readonly List<BuffSlotControl> _buffSlots = new();
		std::vector<BuffSlotControl*> _buffSlots = std::vector<BuffSlotControl*>();
		static constexpr int MAX_VISIBLE_BUFFS = 10;
		static constexpr int BUFF_SPACING = 4;

	public:
		ActiveBuffsPanel(CharacterState *characterState);

	private:
		void OnActiveBuffsChanged();

		void UpdateBuffDisplay();

	public:
		virtual ~ActiveBuffsPanel();
	};
}
