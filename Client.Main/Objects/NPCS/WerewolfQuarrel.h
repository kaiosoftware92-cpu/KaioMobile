#pragma once

#include "../NPCObject.h"
#include <string>

using namespace Client::Main::Content;
using namespace Client::Main::Controls::UI;
using namespace Client::Main::Core::Client;
using namespace Client::Main::Networking;
using namespace MUnique::OpenMU::Network::Packets;

namespace Client::Main::Objects::NPCS
{
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [NpcInfo(407, "Werewolf Quarrel")] public class WerewolfQuarrel : NPCObject
	class WerewolfQuarrel : public NPCObject
	{
	public:
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
		Task *Load() override;
	protected:
		void HandleClick() override;
	};
}
