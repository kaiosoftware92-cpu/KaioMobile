#pragma once

#include "../NPCObject.h"
#include <string>

using namespace Client::Main::Content;

namespace Client::Main::Objects::NPCS
{
	/// <summary>
	/// Gens Vanert NPC - Vanert Gens faction NPC.
	/// </summary>
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [NpcInfo(544, "Gens Vanert")] public class GensVanert : NPCObject
	class GensVanert : public NPCObject
	{
	public:
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
		Task *Load() override;

	protected:
		void HandleClick() override;
	};
}
