#pragma once

#include "../NPCObject.h"

using namespace Client::Main::Content;
using namespace Client::Main::Models;
using namespace Client::Main::Networking;

namespace Client::Main::Objects::NPCS
{
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [NpcInfo(229, "Marlon")] public class Marlon : NPCObject
	class Marlon : public NPCObject
	{
	public:
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
		Task *Load() override;
	protected:
		void HandleClick() override;
	};
}
