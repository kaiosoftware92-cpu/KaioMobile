#pragma once

#include "../GameControl.h"

using namespace Client::Main;
using namespace Microsoft::Xna::Framework::Input;

namespace Client::Main::Controls::UI
{
	class UIControl : public GameControl
	{
	protected:
		MouseState *getCurrentMouseState() const override;
		MouseState *getPreviousMouseState() const override;

	public:
		UIControl();
	};
}
