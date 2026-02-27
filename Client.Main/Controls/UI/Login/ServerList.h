#pragma once

#include "../UIControl.h"
#include <string>
#include <vector>
#include "stringhelper.h"
#include "tangible_event.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Controls::UI::Login { class ServerButton; }

using namespace Client::Main::Core::Models;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Controls::UI::Login
{
	class ServerSelectEventArgs : public EventArgs
	{
	private:
		unsigned char Index = 0;
		std::wstring Name;

	public:
		unsigned char getIndex() const;
		void setIndex(unsigned char value);
		std::wstring getName() const;
		void setName(const std::wstring &value);
	};

	class ServerList : public UIControl
	{
	private:
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private readonly List<ServerButton> _serverButtons = new();
		std::vector<ServerButton*> _serverButtons = std::vector<ServerButton*>();

	public:
		TangibleEvent<EventHandler<ServerSelectEventArgs>> *ServerClick = new TangibleEvent<EventHandler<ServerSelectEventArgs>>();

		void AddServer(unsigned char index, const std::wstring &name, unsigned char gauge);

		void Clear();

		void SetServers(IReadOnlyList<ServerInfo*> *servers);
	};
}
