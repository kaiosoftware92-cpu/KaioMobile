#pragma once

#include "../NPCObject.h"
#include <string>

using namespace Client::Main::Content;

namespace Client::Main::Objects::NPCS
{
	/// <summary>
	/// Archangel NPC - gives rewards after successful Blood Castle completion.
	/// </summary>
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [NpcInfo(232, "Archangel")] public class Archangel : NPCObject
	class Archangel : public NPCObject
	{
	public:
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
		Task *Load() override;

	protected:
		void HandleClick() override;
	};
}
