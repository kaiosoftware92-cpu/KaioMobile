#include "ActiveBuffsPanel.h"
#include "BuffSlotControl.h"
#include "../../../../MuGame.h"

using namespace Client::Main::Core::Client;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Controls::UI::Game::Buffs
{

	ActiveBuffsPanel::ActiveBuffsPanel(CharacterState *characterState) : _characterState(characterState)
	{

		setAutoViewSize(false);
		setInteractive(false);

		// Position in top-left corner (with small margin)
		setX(10);
		setY(10);

		// Initial size (will be adjusted based on active buffs)
		Point tempVar(0, BuffSlotControl::SLOT_SIZE);
		setControlSize(&tempVar);
		setViewSize(getControlSize());

		// No background or border
		setBackgroundColor(Color::Transparent);
		setBorderColor(Color::Transparent);
		setBorderThickness(0);

		// Create buff slot controls
		for (int i = 0; i < MAX_VISIBLE_BUFFS; i++)
		{
			auto slot = new BuffSlotControl();
			slot->setX(i * (BuffSlotControl::SLOT_SIZE + BUFF_SPACING));
			slot->setY(0);
			slot->setVisible(false);
			_buffSlots.push_back(slot);
			getControls()->Add(slot);

//C# TO C++ CONVERTER TODO TASK: A 'delete slot' statement was not added since slot was passed to a method or constructor. Handle memory management manually.
		}

		// Subscribe to buff changes
		_characterState->ActiveBuffsChanged->addListener(L"OnActiveBuffsChanged", [&] () {OnActiveBuffsChanged();});

		// Initial update
		UpdateBuffDisplay();
	}

	void ActiveBuffsPanel::OnActiveBuffsChanged()
	{
		// Schedule on main thread since this event comes from network thread
		MuGame::ScheduleOnMainThread([&] () {UpdateBuffDisplay();});
	}

	void ActiveBuffsPanel::UpdateBuffDisplay()
	{
		auto activeBuffs = _characterState->GetActiveBuffs().Take(MAX_VISIBLE_BUFFS)->ToList();

		// Update each slot
		for (int i = 0; i < _buffSlots.size(); i++)
		{
			if (i < activeBuffs.size())
			{
				_buffSlots[i]->setBuff(activeBuffs[i]);
				_buffSlots[i]->setVisible(true);
			}
			else
			{
				_buffSlots[i]->setBuff(nullptr);
				_buffSlots[i]->setVisible(false);
			}
		}

		// Adjust panel width based on number of active buffs
		int visibleCount = activeBuffs.size();
		if (visibleCount > 0)
		{
			int newWidth = visibleCount * BuffSlotControl::SLOT_SIZE + (visibleCount - 1) * BUFF_SPACING;
			Point tempVar(newWidth, BuffSlotControl::SLOT_SIZE);
			setControlSize(&tempVar);
			setViewSize(getControlSize());
		}
		else
		{
			Point tempVar2(0, BuffSlotControl::SLOT_SIZE);
			setControlSize(&tempVar2);
			setViewSize(getControlSize());
		}
	}

	ActiveBuffsPanel::~ActiveBuffsPanel()
	{
		delete _characterState;
		// Unsubscribe from events
		_characterState->ActiveBuffsChanged->removeListener(L"OnActiveBuffsChanged");
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//		base.Dispose();
	}
}
