#pragma once

#include "../../UIControl.h"
#include <string>
#include "stringhelper.h"
#include "tangible_event.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Controls::UI { class LabelControl; }

#nullable enable
using namespace Client::Main::Core::Client;
using namespace Client::Main::Core::Utilities;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Controls::UI::Game::Skills
{
	/// <summary>
	/// Single skill slot display - shows skill icon and basic info.
	/// </summary>
	class SkillSlotControl : public UIControl
	{
	private:
		bool IsTooltipEnabled = true;

//C# TO C++ CONVERTER WARNING: Nullable reference types have no equivalent in C++:
//ORIGINAL LINE: private SkillEntryState? _skill;
		SkillEntryState *_skill;
		LabelControl *const _skillIdLabel;
		LabelControl *const _skillLevelLabel;
		LabelControl *const _tooltipLabel;
		bool _isSelected = false;
		bool _wasHovered = false;

	public:
		static constexpr int SLOT_WIDTH = 28;
		static constexpr int SLOT_HEIGHT = 48;

		virtual ~SkillSlotControl()
		{
			delete _skill;
			delete _skillIdLabel;
			delete _skillLevelLabel;
			delete _tooltipLabel;
		}

//C# TO C++ CONVERTER WARNING: Nullable reference types have no equivalent in C++:
//ORIGINAL LINE: public SkillEntryState? Skill
		SkillEntryState *getSkill() const;
		void setSkill(SkillEntryState *value);

		bool getIsSelected() const;
		void setIsSelected(bool value);

		bool getIsTooltipEnabled() const;
		void setIsTooltipEnabled(bool value);

//C# TO C++ CONVERTER WARNING: Nullable reference types have no equivalent in C++:
//ORIGINAL LINE: public event System.Action<System.Nullable<SkillEntryState>>? HoverChanged;
		TangibleEvent<System.Action<SkillEntryState>> *HoverChanged = new TangibleEvent<System.Action<SkillEntryState>>();

		SkillSlotControl();

	private:
		void UpdateDisplay();

	public:
		void Update(GameTime *gameTime) override;

	private:
		void RenderTooltip();
	};
}
