#include "DialogControl.h"
#include "../../MuGame.h"

using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Controls::UI
{

	DialogControl::DialogControl()
	{
		setAlign(ControlAlign::HorizontalCenter | ControlAlign::VerticalCenter);
	}

	void DialogControl::Close()
	{
		Closed +== nullptr ? nullptr : Closed::Invoke(this, EventArgs::Empty);
		delete this;
	}

	void DialogControl::ShowDialog()
	{
		MuGame::getInstance()->getActiveScene()->getControls()->Add(this);
		AlignControl();
	}
}
