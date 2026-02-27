#pragma once

#include "../NPCObject.h"

using namespace Client::Main::Content;
using namespace Client::Main::Controls::UI::Game;
using namespace Client::Main::Networking;
using namespace Client::Main::Objects;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::NPCS
{
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [NpcInfo(255, "Lumen the Barmaid")] public class Lumen : NPCObject
	class Lumen : public NPCObject
	{
	public:
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
		Task *Load() override;
	protected:
		void HandleClick() override;
	};
}
