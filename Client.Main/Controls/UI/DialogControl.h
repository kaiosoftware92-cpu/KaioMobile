#pragma once

#include "UIControl.h"
#include "tangible_event.h"

using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Controls::UI
{
	class DialogControl : public UIControl
	{
	public:
		TangibleEvent<EventHandler> *Closed = new TangibleEvent<EventHandler>();

		DialogControl();

		void Close();

		void ShowDialog();
	};
}
