#include "ServerGroupButton.h"
#include "../LabelControl.h"

using namespace Client::Main::Graphics;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework::Input;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Controls::UI::Login
{

	unsigned char ServerGroupButton::getIndex() const
	{
		return Index;
	}

	void ServerGroupButton::setIndex(unsigned char value)
	{
		Index = value;
	}

	std::wstring ServerGroupButton::getName() const
	{
		return _label->getText();
	}

	void ServerGroupButton::setName(const std::wstring &value)
	{
		_label->setText(value);
	}

	bool ServerGroupButton::getSelected() const
	{
		return Selected;
	}

	void ServerGroupButton::setSelected(bool value)
	{
		Selected = value;
	}

	ServerGroupButton::ServerGroupButton()
	{
		LabelControl *tempVar = new LabelControl();
		tempVar->setAlign(ControlAlign::HorizontalCenter);
		tempVar->setY(6);
		getControls()->Add(_label = tempVar);

		setInteractive(true);
		setTileWidth(110);
		setTileHeight(26);
		setTileY(0);
		setBlendState(Blendings::Alpha);
		setTexturePath(L"Interface/cha_bt.tga");

//C# TO C++ CONVERTER TODO TASK: A 'delete tempVar' statement was not added since tempVar was passed to a method or constructor. Handle memory management manually.
	}

	void ServerGroupButton::Update(GameTime *gameTime)
	{
		SpriteControl::Update(gameTime);

		if (getScene() == nullptr)
		{
			setTileY(0);
			return;
		}

		if (getSelected())
		{
			setTileY(3);
		}
		else if (getIsMouseOver() && getIsMousePressed()) // check IsMousePressed for click visual
		{
			setTileY(2);
		}
		else if (getIsMouseOver()) // hover state
		{
			setTileY(1);
		}
		else
		{
			setTileY(0);
		}
	}
}
