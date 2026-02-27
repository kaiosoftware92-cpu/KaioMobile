#pragma once

#include "../NPCObject.h"
#include <string>

using namespace Client::Main::Content;

namespace Client::Main::Objects::NPCS
{
	/// <summary>
	/// Messenger of Archangel NPC - Blood Castle related NPC.
	/// </summary>
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [NpcInfo(233, "Messenger of Archangel")] public class MessengerOfArchangel : NPCObject
	class MessengerOfArchangel : public NPCObject
	{
	public:
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
		Task *Load() override;

	protected:
		void HandleClick() override;
	};
}
