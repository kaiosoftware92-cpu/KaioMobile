//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "SkillSlotControl.h"
#include "../../LabelControl.h"

using namespace Client::Main::Core::Client;
using namespace Client::Main::Core::Utilities;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Controls::UI::Game::Skills
{

	SkillEntryState *SkillSlotControl::getSkill() const
	{
		return _skill;
	}

	void SkillSlotControl::setSkill(SkillEntryState *value)
	{
		_skill = value;
		UpdateDisplay();
	}

	bool SkillSlotControl::getIsSelected() const
	{
		return _isSelected;
	}

	void SkillSlotControl::setIsSelected(bool value)
	{
		_isSelected = value;
		UpdateDisplay();
	}

	bool SkillSlotControl::getIsTooltipEnabled() const
	{
		return IsTooltipEnabled;
	}

	void SkillSlotControl::setIsTooltipEnabled(bool value)
	{
		IsTooltipEnabled = value;
	}

	SkillSlotControl::SkillSlotControl() : _skillIdLabel(new LabelControl();
		_skillIdLabel->setText(L"?");
		_skillIdLabel->setTextColor(Color::White);
		_skillIdLabel->setX(2);
		_skillIdLabel->setY(8);
		Point tempVar(SLOT_WIDTH - 4, 22);
		_skillIdLabel->setViewSize(&tempVar);
		_skillIdLabel->setAlign(ControlAlign::HorizontalCenter)), _skillLevelLabel(new LabelControl();
		_skillLevelLabel->setText(L"");
		_skillLevelLabel->setTextColor(Color::Yellow);
		_skillLevelLabel->setX(std::max(0, SLOT_WIDTH - 18));
		_skillLevelLabel->setY(SLOT_HEIGHT - 16);
		Point tempVar2(16, 16);
		_skillLevelLabel->setViewSize(&tempVar2);
		_skillLevelLabel->setScale(0.55f)), _tooltipLabel(new LabelControl();
		_tooltipLabel->setText(L"");
		_tooltipLabel->setTextColor(Color::White);
		_tooltipLabel->setBackgroundColor(new Color(0, 0, 0) * 0.9f);
		_tooltipLabel->setBorderColor(Color::Gold);
		_tooltipLabel->setBorderThickness(1);
		_tooltipLabel->setX(SLOT_WIDTH + 5);
		_tooltipLabel->setY(0);
		Point tempVar3(200, 80);
		_tooltipLabel->setViewSize(&tempVar3);
		_tooltipLabel->setVisible(false);
		_tooltipLabel->setScale(0.75f))
		{
		setAutoViewSize(false);
		Point tempVar4(SLOT_WIDTH, SLOT_HEIGHT);
		setControlSize(&tempVar4);
		setViewSize(getControlSize());
		setInteractive(true);

		// Skill ID label (centered)
		getControls()->Add(_skillIdLabel);

		// Skill level label (bottom right corner)
		getControls()->Add(_skillLevelLabel);

		// Tooltip (hidden by default)
		getControls()->Add(_tooltipLabel);

		UpdateDisplay();
		}

	void SkillSlotControl::UpdateDisplay()
	{
		if (_skill != nullptr)
		{
			std::wstring skillName = SkillDatabase::GetSkillName(_skill->getSkillId());

			// Truncate long names to fit in slot
			if (skillName.length() > 10)
			{
				skillName = skillName.substr(0, 9) + L"...";
			}

			_skillIdLabel->setText(skillName);
			_skillIdLabel->setVisible(true);
			_skillIdLabel->setTextColor(Color::White);
			_skillLevelLabel->setText(StringHelper::formatSimple(L"Lv{0}", _skill->getSkillLevel()));
			_skillLevelLabel->setVisible(true);
		}
		else
		{
			_skillIdLabel->setText(L"EMPTY");
			_skillIdLabel->setVisible(true);
			_skillIdLabel->setTextColor(Color::Gray);
			_skillLevelLabel->setVisible(false);
		}

		// Update border/background based on selection
		if (_isSelected)
		{
			setBackgroundColor(new Color(255, 215, 0) * 0.5f); // Gold highlight (more visible)
			setBorderColor(Color::Gold);
			setBorderThickness(3);
		}
		else
		{
			setBackgroundColor(Color::Black * 0.7f);
			setBorderColor(Color::Gray);
			setBorderThickness(1);
		}
	}

	void SkillSlotControl::Update(GameTime *gameTime)
	{
		UIControl::Update(gameTime);

		// Hover effect and tooltip
		bool isHovered = getIsMouseOver();

		if (!getIsTooltipEnabled())
		{
			_tooltipLabel->setVisible(false);
		}

		if (isHovered && !_isSelected)
		{
			setBackgroundColor(Color::White * 0.2f);
			setBorderColor(Color::White);

			// Show tooltip with skill info
			if (getIsTooltipEnabled() && _skill != nullptr)
			{
				RenderTooltip();
			}
		}
		else if (!isHovered && !_isSelected)
		{
			setBackgroundColor(Color::Black * 0.7f);
			setBorderColor(Color::Gray);
			if (getIsTooltipEnabled())
			{
				_tooltipLabel->setVisible(false);
			}
		}

		// Also hide tooltip when selected
		if (_isSelected)
		{
			if (getIsTooltipEnabled())
			{
				_tooltipLabel->setVisible(false);
			}
		}

		if (_wasHovered != isHovered)
		{
			_wasHovered = isHovered;
			HoverChanged +== nullptr ? nullptr : (HoverChanged::Invoke(isHovered ? _skill : nullptr));
		}
	}

	void SkillSlotControl::RenderTooltip()
	{
		if (_skill == nullptr)
		{

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
