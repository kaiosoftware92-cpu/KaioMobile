#include "ServerButton.h"
#include "../LabelControl.h"

using namespace Client::Main::Graphics;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework::Input;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Controls::UI::Login
{

	unsigned char ServerButton::getGauge() const
	{
		return Gauge;
	}

	void ServerButton::setGauge(unsigned char value)
	{
		Gauge = value;
	}

	bool ServerButton::getAvailable() const
	{
		return getGauge() < 100.0f;
	}

	unsigned char ServerButton::getIndex() const
	{
		return Index;
	}

	void ServerButton::setIndex(unsigned char value)
	{
		Index = value;
	}

	std::wstring ServerButton::getName() const
	{
		return _label->getText();
	}

	void ServerButton::setName(const std::wstring &value)
	{
		_label->setText(value);
	}

	ServerButton::ServerButton()
	{
		setAutoViewSize(false);
		Point tempVar(192, 26);
		setViewSize(&tempVar);

		setInteractive(true);
		setTileWidth(192);
		setTileHeight(26);
		setTileY(0);
		setBlendState(Blendings::Alpha);
		setTexturePath(L"Interface/server_b2_all.tga");

		LabelControl *tempVar2 = new LabelControl();
		tempVar2->setAlign(ControlAlign::HorizontalCenter);
		tempVar2->setY(4);
		getControls()->Add(_label = tempVar2);

		SpriteControl *tempVar3 = new SpriteControl();
		tempVar3->setTexturePath(L"Interface/server_b2_loding.jpg");
		tempVar3->setX(9);
		tempVar3->setY(19);
		tempVar3->setTileWidth(18);
		tempVar3->setTileHeight(4);
		getControls()->Add(_status = tempVar3);

//C# TO C++ CONVERTER TODO TASK: A 'delete tempVar3' statement was not added since tempVar3 was passed to a method or constructor. Handle memory management manually.
//C# TO C++ CONVERTER TODO TASK: A 'delete tempVar2' statement was not added since tempVar2 was passed to a method or constructor. Handle memory management manually.
	}

	void ServerButton::Update(GameTime *gameTime)
	{
		SpriteControl::Update(gameTime);

		setInteractive(getAvailable());
		_status->setTileWidth(167 * getGauge());
		_status->setVisible(getGauge() > 0);

		if (!getAvailable())
		{
			setTileY(2);
		}
		else if (getIsMouseOver() && getIsMousePressed()) // check IsMousePressed from GameControl
		{
			setTileY(1); // typically, a "pressed" state might be different, but C++ logic was Scene.MouseControl == this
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
