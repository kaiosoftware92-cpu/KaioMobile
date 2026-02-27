//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "SkillSelectionPanel.h"
#include "SkillSlotControl.h"
#include "../../LabelControl.h"

using namespace Client::Data::BMD;
using namespace Client::Main::Core::Client;
using namespace Client::Main::Core::Utilities;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Controls::UI::Game::Skills
{

	SkillSelectionPanel::SkillSelectionPanel() : _titleLabel(new LabelControl();
		_titleLabel->setText(L"Select Skill");
		_titleLabel->setTextColor(Color::Gold);
		_titleLabel->setX(PADDING);
		_titleLabel->setY(PADDING);
		Point tempVar(320, 22);
		_titleLabel->setViewSize(&tempVar);
		_titleLabel->setAlign(ControlAlign::HorizontalCenter)), _detailPanel(new PanelControl();
		_detailPanel->setAutoViewSize(false);
		Point tempVar2(DETAIL_WIDTH, 220);
		_detailPanel->setControlSize(&tempVar2);
		Point tempVar3(DETAIL_WIDTH, 220);
		_detailPanel->setViewSize(&tempVar3);
		_detailPanel->setBackgroundColor(new Color(12, 16, 28) * 0.95f);
		Color tempVar4(70, 70, 110);
		_detailPanel->setBorderColor(&tempVar4);
		_detailPanel->setBorderThickness(1);
		_detailPanel->setInteractive(false)), _detailNameLabel(new LabelControl();
		_detailNameLabel->setText(L"Skill Info");
		_detailNameLabel->setTextColor(Color::White);
		_detailNameLabel->setFontSize(14.0f);
		_detailNameLabel->setX(DETAIL_PADDING);
		_detailNameLabel->setY(DETAIL_PADDING);
		Point tempVar5(DETAIL_WIDTH - DETAIL_PADDING * 2, 24);
		_detailNameLabel->setViewSize(&tempVar5)), _detailTypeLabel(new LabelControl();
		_detailTypeLabel->setText(L"");
		_detailTypeLabel->setTextColor(Color::Gold);
		_detailTypeLabel->setFontSize(12.0f);
		_detailTypeLabel->setX(DETAIL_PADDING);
		_detailTypeLabel->setY(DETAIL_PADDING + 24);
		Point tempVar6(DETAIL_WIDTH - DETAIL_PADDING * 2, 20);
		_detailTypeLabel->setViewSize(&tempVar6)), _detailStatsLabel(new LabelControl();
		_detailStatsLabel->setText(L"Hover a skill to see details.");
		_detailStatsLabel->setTextColor(Color::Silver);
		_detailStatsLabel->setX(DETAIL_PADDING);
		_detailStatsLabel->setY(DETAIL_PADDING + 46);
		Point tempVar7(DETAIL_WIDTH - DETAIL_PADDING * 2, 150);
		_detailStatsLabel->setViewSize(&tempVar7);
		_detailStatsLabel->setScale(0.85f))
		{
		setInteractive(true);
		setBackgroundColor(new Color(20, 20, 30) * 0.95f);
		setBorderColor(Color::Gold);
		setBorderThickness(2);
		setVisible(false);

		// Center on screen
		setAlign(ControlAlign::HorizontalCenter | ControlAlign::VerticalCenter);

		// Title
		getControls()->Add(_titleLabel);

		getControls()->Add(_detailPanel);

		_detailPanel->getControls()->Add(_detailNameLabel);

		_detailPanel->getControls()->Add(_detailTypeLabel);

		_detailPanel->getControls()->Add(_detailStatsLabel);
		}

	void SkillSelectionPanel::Open(CharacterState *characterState)
	{
		if (characterState == nullptr)
		{
			return;
		}

		auto skills = characterState->GetSkills().OrderBy([&] (std::any s)
		{
			SkillDatabase::GetSkillName(s::SkillId);
		})->ThenBy([&] (std::any s)
		{
			s::SkillId;
		})->ToList();

		// Update title with skill count
		_titleLabel->setText(StringHelper::formatSimple(L"Select Skill ({0} available)", skills.size()));

		// Clear existing skill slots
		for (auto slot : _skillSlots)
		{
			slot->HoverChanged->removeListener(L"OnSkillSlotHover");
			getControls()->Remove(slot);
		}
		_skillSlots.clear();

		// Calculate panel size
		int rows = static_cast<int>(std::ceil(skills.size() / static_cast<float>(COLUMNS)));
		if (rows == 0)
		{
			rows = 1; // At least one row even if no skills
		}

		int gridWidth = (COLUMNS * SkillSlotControl::SLOT_WIDTH) + ((COLUMNS + 1) * PADDING);
		int gridHeight = HEADER_HEIGHT + PADDING + (rows * (SkillSlotControl::SLOT_HEIGHT + PADDING)) + PADDING;

		int totalWidth = gridWidth + DETAIL_WIDTH + (PADDING * 3);
		int totalHeight = gridHeight + PADDING;

		Point tempVar(totalWidth, totalHeight);
		setViewSize(&tempVar);
		setControlSize(getViewSize());

		Point tempVar2(totalWidth - (PADDING * 2), 24);
		_titleLabel->setViewSize(&tempVar2);
		_titleLabel->setX(PADDING);

		// Create skill slots in grid
		for (int i = 0; i < skills.size(); i++)
		{
			int row = i / COLUMNS;
			int col = i % COLUMNS;

			auto slot = new SkillSlotControl();
			slot->setSkill(skills[i]);
			slot->setX(PADDING + (col * (SkillSlotControl::SLOT_WIDTH + PADDING)));
			slot->setY(HEADER_HEIGHT + PADDING + (row * (SkillSlotControl::SLOT_HEIGHT + PADDING)));
			slot->setIsTooltipEnabled(false);

			slot->Click->addListener([&] (sender, args)
			{
				OnSkillSlotClicked(slot);
			});
			slot->HoverChanged->addListener(L"OnSkillSlotHover", [&] (SkillEntryState* obj) {OnSkillSlotHover(obj);});
			slot->setIsSelected(_selectedSkillId && slot->getSkill() == nullptr ? nullptr : slot->getSkill()->getSkillId() == _selectedSkillId.value());
			_skillSlots.push_back(slot);
			getControls()->Add(slot);

//C# TO C++ CONVERTER TODO TASK: A 'delete slot' statement was not added since slot was passed to a method or constructor. Handle memory management manually.
		}

		// Position detail panel
		int detailHeight = std::max(gridHeight - HEADER_HEIGHT - (PADDING * 2), 160);
		_detailPanel->setX(gridWidth + (PADDING * 2));
		_detailPanel->setY(HEADER_HEIGHT);

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
