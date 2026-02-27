#include "SkillQuickSlot.h"
#include "SkillSelectionPanel.h"
#include "SkillSlotControl.h"

using namespace Client::Main::Core::Client;
using namespace Client::Main::Core::Utilities;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Controls::UI::Game::Skills
{

	SkillEntryState *SkillQuickSlot::getSelectedSkill() const
	{
		return SelectedSkill;
	}

	void SkillQuickSlot::setSelectedSkill(SkillEntryState *value)
	{
		SelectedSkill = value;
	}

	SkillQuickSlot::SkillQuickSlot(CharacterState *characterState) : _characterState(characterState), _currentSkillSlot(new SkillSlotControl();
		_currentSkillSlot->setX(4);
		_currentSkillSlot->setY(2);
		_currentSkillSlot->setIsSelected(true);
		_currentSkillSlot->setSkill(nullptr))
		{

		// Position at bottom-center of screen - closer to edge
		setAlign(ControlAlign::HorizontalCenter | ControlAlign::Bottom);
		setMargin(Margin()); // Much closer to bottom
		getMargin().Bottom = 30;

		Point tempVar(SLOT_SIZE + 8, SLOT_SIZE + 22);
		setViewSize(&tempVar); // Compact
		setInteractive(true);

		// Current skill display
		// Scale it up to fit our slot
		_currentSkillSlot->setScale(SLOT_SIZE / static_cast<float>(SkillSlotControl::SLOT_HEIGHT));
		getControls()->Add(_currentSkillSlot);

		// Hint label - compact
		// _hintLabel = new LabelControl
		// {
		//     Text = "",
		//     TextColor = Color.Gray,
		//     X = 0,
		//     Y = SLOT_SIZE + 4,
		//     ViewSize = new Point(SLOT_SIZE + 8, 16),
		//     Scale = 0.65f
		// };
		// Controls.Add(_hintLabel);

		// Visual feedback - minimal background
		setBackgroundColor(Color::Transparent);
		setBorderColor(Color::Transparent);
		setBorderThickness(0);

		auto defaultSkill = _characterState->GetSkills().FirstOrDefault();
		if (defaultSkill != nullptr)
		{
			OnSkillSelectedFromPanel(defaultSkill);
		}
		}

	void SkillQuickSlot::SetSelectionPanel(SkillSelectionPanel *panel)
	{
		if (_selectionPanel != nullptr)
		{
			_selectionPanel->SkillSelected->removeListener(L"OnSkillSelectedFromPanel");
		}

		_selectionPanel = panel;
		_selectionPanel->SkillSelected->addListener(L"OnSkillSelectedFromPanel", [&] (SkillEntryState* obj) {OnSkillSelectedFromPanel(obj);});

		if (getSelectedSkill() != nullptr)
		{
			_selectionPanel->HighlightSkill(getSelectedSkill()->getSkillId());
		}
	}

	void SkillQuickSlot::OnSkillSelectedFromPanel(SkillEntryState *skill)
	{
		setSelectedSkill(skill);

		// IMPORTANT: Update the skill slot's Skill property!
		_currentSkillSlot->setSkill(skill);

		// Force display update
		_currentSkillSlot->setIsSelected(true);

		if (skill != nullptr)
		{
			std::wstring skillName = SkillDatabase::GetSkillName(skill->getSkillId());
			// _hintLabel.Text = $"{skillName} Lv{skill.SkillLevel}";
			// _hintLabel.TextColor = Color.Gold;
			_selectionPanel == nullptr ? nullptr : _selectionPanel->HighlightSkill(skill->getSkillId());
		}
		else
		{
			// _hintLabel.Text = "";
			// _hintLabel.TextColor = Color.Gray;
		}
	}

	bool SkillQuickSlot::OnClick()
	{
		UIControl::OnClick();

		// Toggle panel (only if panel is connected)
		if (_selectionPanel != nullptr)
		{
			if (_selectionPanel->getVisible())
			{
				_selectionPanel->Close();
			}
			else
			{
				_selectionPanel->Open(_characterState);
			}
		}

		return true; // Handled
	}

	void SkillQuickSlot::Update(GameTime *gameTime)
	{
		UIControl::Update(gameTime);

		// Hover effect on hint only
		bool tempVar = _selectionPanel.getVisible();
		bool panelVisible = _selectionPanel == nullptr ? nullptr : (tempVar != nullptr) ? tempVar : false;

		if (getIsMouseOver() && !panelVisible)
		{
			if (getSelectedSkill() != nullptr)
			{
				// _hintLabel.TextColor = Color.Yellow;
			}
		}
		else
		{
			if (getSelectedSkill() != nullptr)
			{
				// _hintLabel.TextColor = Color.Gold;
			}
		}
	}
}
