#include "ServerList.h"
#include "ServerButton.h"

using namespace Client::Main::Core::Models;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Controls::UI::Login
{

	unsigned char ServerSelectEventArgs::getIndex() const
	{
		return Index;
	}

	void ServerSelectEventArgs::setIndex(unsigned char value)
	{
		Index = value;
	}

	std::wstring ServerSelectEventArgs::getName() const
	{
		return Name;
	}

	void ServerSelectEventArgs::setName(const std::wstring &value)
	{
		Name = value;
	}

	void ServerList::AddServer(unsigned char index, const std::wstring &name, unsigned char gauge)
	{
		auto button = new ServerButton();
		button->setIndex(index);
		button->setName(name);
		button->setX(0);
		button->setY(index * 26);
		button->setGauge(gauge);
		button->Click->addListener([&] (s, e)
		{
		delete button;
			ServerSelectEventArgs *tempVar = new ServerSelectEventArgs();
			tempVar->setIndex(index);
			tempVar->setName(name);

		delete tempVar;
			return ServerClick == nullptr ? nullptr : ServerClick::Invoke(this, tempVar);
		});
		_serverButtons.push_back(button);
		getControls()->Add(button);

//C# TO C++ CONVERTER TODO TASK: A 'delete button' statement was not added since button was passed to a method or constructor. Handle memory management manually.
	}

	void ServerList::Clear()
	{
		_serverButtons.clear();
		getControls()->Clear();
	}

	void ServerList::SetServers(IReadOnlyList<ServerInfo*> *servers)
	{
		Clear();
		if (servers == nullptr)
		{
			return;
		}

		for (int i = 0; i < servers->Count; i++)
		{
			auto server = servers[i];
			unsigned char gauge = server->getLoadPercentage();
			std::wstring tempVar = server.getServerName();
			AddServer(static_cast<unsigned char>(server->getServerId()), (tempVar != nullptr) ? tempVar : StringHelper::formatSimple(L"Server {0}", server->getServerId()), gauge);
		}
	}
}
