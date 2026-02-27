#pragma once

#include "../UIControl.h"
#include <string>
#include <vector>
#include <any>
#include "tangible_event.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Controls::UI { class SpriteControl; }
namespace Client::Main::Controls::UI::Login { class ServerGroupButton; }

using namespace Client::Main::Graphics;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;
using namespace Microsoft::Xna::Framework::Input;

namespace Client::Main::Controls::UI::Login
{
	class ServerGroupSelector : public UIControl
	{
	private:
		int ActiveIndex = -1;
		bool IsEventList = false;
		SpriteControl *IndicatorActive;

		std::vector<ServerGroupButton*> _buttons = [];

	public:
		int getActiveIndex() const;
		void setActiveIndex(int value);
		bool getIsEventList() const;
		void setIsEventList(bool value);
		SpriteControl *getIndicatorActive() const;

		TangibleEvent<EventHandler> *SelectedIndexChanged = new TangibleEvent<EventHandler>();

		ServerGroupSelector(bool eventList);

		void AddServer(unsigned char index, const std::wstring &name);

		void UnselectServer();

	private:
		void ServerGroupButton_Click(std::any sender, EventArgs *e);
	};
}
