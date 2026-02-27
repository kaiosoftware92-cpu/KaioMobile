#pragma once

#include "../../UIControl.h"
#include <vector>
#include <cmath>
#include <optional>
#include "stringhelper.h"
#include "stringbuilder.h"
#include "tangible_event.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Controls::UI::Game::Skills { class SkillSlotControl; }
namespace Client::Main::Controls::UI { class LabelControl; }
namespace Client::Main::Controls::UI { class UIControl; }

#nullable enable
using namespace Client::Data::BMD;
using namespace Client::Main::Core::Client;
using namespace Client::Main::Core::Utilities;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Controls::UI::Game::Skills
{
	/// <summary>
	/// Popup panel displaying all available skills in a grid layout.
	/// Allows player to select a skill for the quick slot.
	/// </summary>
	class SkillSelectionPanel : public UIControl
	{
	private:
		static constexpr int COLUMNS = 5;
		static constexpr int PADDING = 8;
		static constexpr int HEADER_HEIGHT = 36;
		static constexpr int DETAIL_WIDTH = 220;
		static constexpr int DETAIL_PADDING = 12;

//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private readonly List<SkillSlotControl> _skillSlots = new();
		std::vector<SkillSlotControl*> _skillSlots = std::vector<SkillSlotControl*>();
		LabelControl *const _titleLabel;
		UIControl *const _detailPanel;
		LabelControl *const _detailNameLabel;
		LabelControl *const _detailTypeLabel;
		LabelControl *const _detailStatsLabel;
		std::optional<unsigned short> _selectedSkillId;

	private:
		class PanelControl final : public UIControl
		{
		};

		/// <summary>
		/// Fired when a skill is selected from the panel.
		/// </summary>
	public:
//C# TO C++ CONVERTER WARNING: Nullable reference types have no equivalent in C++:
//ORIGINAL LINE: public event System.Action<SkillEntryState>? SkillSelected;
		TangibleEvent<System.Action<SkillEntryState>> *SkillSelected = new TangibleEvent<System.Action<SkillEntryState>>();

		virtual ~SkillSelectionPanel()
		{
			delete _titleLabel;
			delete _detailPanel;
			delete _detailNameLabel;
			delete _detailTypeLabel;
			delete _detailStatsLabel;
		}

		SkillSelectionPanel();

		/// <summary>
		/// Opens the panel and populates it with the character's skills.
		/// </summary>
		void Open(CharacterState *characterState);

		/// <summary>
		/// Closes the panel.
		/// </summary>
		void Close();

	private:
		void OnSkillSlotClicked(SkillSlotControl *slot);

	public:
		void HighlightSkill(unsigned short skillId);

	private:
//C# TO C++ CONVERTER WARNING: Nullable reference types have no equivalent in C++:
//ORIGINAL LINE: private void OnSkillSlotHover(SkillEntryState? skill)
		void OnSkillSlotHover(SkillEntryState *skill);

//C# TO C++ CONVERTER WARNING: Nullable reference types have no equivalent in C++:
//ORIGINAL LINE: private void UpdateDetail(SkillEntryState? skill)
		void UpdateDetail(SkillEntryState *skill);

	public:
		void Update(GameTime *gameTime) override;
	};
}
