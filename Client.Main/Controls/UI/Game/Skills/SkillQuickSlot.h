#pragma once

#include "../../UIControl.h"
#include <string>

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Controls::UI::Game::Skills { class SkillSelectionPanel; }
namespace Client::Main::Controls::UI::Game::Skills { class SkillSlotControl; }

#nullable enable
using namespace Client::Main::Core::Client;
using namespace Client::Main::Core::Utilities;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Controls::UI::Game::Skills
{
	/// <summary>
	/// Main skill quick slot displayed in the center of the screen.
	/// Shows the currently selected skill and opens the skill selection panel on click.
	/// </summary>
	class SkillQuickSlot : public UIControl
	{
	private:
		SkillEntryState *SelectedSkill;

		CharacterState *const _characterState;
//C# TO C++ CONVERTER WARNING: Nullable reference types have no equivalent in C++:
//ORIGINAL LINE: private SkillSelectionPanel? _selectionPanel;
		SkillSelectionPanel *_selectionPanel;
		SkillSlotControl *const _currentSkillSlot;
		// private readonly LabelControl _hintLabel;

		static constexpr int SLOT_SIZE = 52; // Compact size

//C# TO C++ CONVERTER WARNING: Nullable reference types have no equivalent in C++:
//ORIGINAL LINE: public SkillEntryState? SelectedSkill {get;private set;}
	public:
		virtual ~SkillQuickSlot()
		{
			delete _characterState;
			delete _selectionPanel;
			delete _currentSkillSlot;
		}

		SkillEntryState *getSelectedSkill() const;
		void setSelectedSkill(SkillEntryState *value);

		SkillQuickSlot(CharacterState *characterState);

		/// <summary>
		/// Connects the selection panel (must be called from parent scene).
		/// </summary>
		void SetSelectionPanel(SkillSelectionPanel *panel);

	private:
		void OnSkillSelectedFromPanel(SkillEntryState *skill);

	public:
		bool OnClick() override;

		void Update(GameTime *gameTime) override;
	};
}
