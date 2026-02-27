#include "UIControl.h"
#include "../../MuGame.h"

using namespace Client::Main;
using namespace Microsoft::Xna::Framework::Input;

namespace Client::Main::Controls::UI
{

	MouseState *UIControl::getCurrentMouseState() const
	{
		return MuGame::getInstance()->getUiMouseState();
	}

	MouseState *UIControl::getPreviousMouseState() const
	{
		return MuGame::getInstance()->getPrevUiMouseState();
	}

	UIControl::UIControl()
	{
	}
}
