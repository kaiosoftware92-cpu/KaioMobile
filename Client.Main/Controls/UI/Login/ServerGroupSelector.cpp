#include "ServerGroupSelector.h"
#include "../SpriteControl.h"
#include "ServerGroupButton.h"

using namespace Client::Main::Graphics;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;
using namespace Microsoft::Xna::Framework::Input;

namespace Client::Main::Controls::UI::Login
{

	int ServerGroupSelector::getActiveIndex() const
	{
		return ActiveIndex;
	}

	void ServerGroupSelector::setActiveIndex(int value)
	{
		ActiveIndex = value;
	}

	bool ServerGroupSelector::getIsEventList() const
	{
		return IsEventList;
	}

	void ServerGroupSelector::setIsEventList(bool value)
	{
		IsEventList = value;
	}

	SpriteControl *ServerGroupSelector::getIndicatorActive() const
	{
		return IndicatorActive;
	}

	ServerGroupSelector::ServerGroupSelector(bool eventList)
	{
		setIsEventList(eventList);
		setVisible(false);

		SpriteControl *tempVar = new SpriteControl();
		tempVar->setTexturePath(L"Interface/server_deco_all.tga");
		tempVar->setTileWidth(67);
		tempVar->setTileHeight(97);
		tempVar->setTileX(eventList ? 1 : 0);
		tempVar->setX(eventList ? 70 : 0);
		tempVar->setBlendState(Blendings::Alpha);
		getControls()->Add(tempVar);

		SpriteControl *tempVar2 = new SpriteControl();
		tempVar2->setX(eventList ? 0 : 114);
		tempVar2->setY(15);
		tempVar2->setTexturePath(L"Interface/server_deco_all.tga");
		Point tempVar3(136, 0);
		tempVar2->setTileOffset(&tempVar3);
		tempVar2->setTileWidth(23);
		tempVar2->setTileHeight(29);
		tempVar2->setTileY(eventList ? 1 : 0);
		tempVar2->setVisible(false);
		tempVar2->setBlendState(Blendings::Alpha);
		getControls()->Add(IndicatorActive = tempVar2);

//C# TO C++ CONVERTER TODO TASK: A 'delete tempVar2' statement was not added since tempVar2 was passed to a method or constructor. Handle memory management manually.
//C# TO C++ CONVERTER TODO TASK: A 'delete tempVar' statement was not added since tempVar was passed to a method or constructor. Handle memory management manually.
	}

	void ServerGroupSelector::AddServer(unsigned char index, const std::wstring &name)
	{
		if (!getVisible())
		{
			setVisible(true);
		}

		auto button = new ServerGroupButton();
		button->setIndex(index);
		button->setName(name);
		button->setX(getIsEventList() ? 23 : 8);
		button->setY(19 + index * 27);

		button->Click->addListener(L"ServerGroupButton_Click", [&] (std::any sender, System::EventArgs e) {ServerGroupButton_Click(sender, e);});

		_buttons.push_back(button);

		getControls()->Add(button);

		getIndicatorActive()->BringToFront();

//C# TO C++ CONVERTER TODO TASK: A 'delete button' statement was not added since button was passed to a method or constructor. Handle memory management manually.
	}

	void ServerGroupSelector::UnselectServer()
	{
		if (getActiveIndex() >= 0)
		{
			_buttons[getActiveIndex()]->setSelected(false);
			setActiveIndex(-1);
			getIndicatorActive()->setVisible(false);
		}
	}

	void ServerGroupSelector::ServerGroupButton_Click(std::any sender, EventArgs *e)
	{
		if (getActiveIndex() >= 0)
		{
			_buttons[getActiveIndex()]->setSelected(false);
		}

		auto button = std::any_cast<ServerGroupButton*>(sender);
		button->setSelected(true);
		setActiveIndex(button->getIndex());

		getIndicatorActive()->setVisible(true);
		getIndicatorActive()->setY(17 + getActiveIndex() * 27);

		SelectedIndexChanged +== nullptr ? nullptr : SelectedIndexChanged::Invoke(this, EventArgs::Empty);
	}
}
