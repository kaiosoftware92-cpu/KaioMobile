#pragma once

#include "../NPCObject.h"

using namespace Client::Data;
using namespace Client::Main::Content;
using namespace Client::Main::Models;
using namespace Client::Main::Objects::Player;
using namespace Client::Main::Objects::Wings;
using namespace Client::Main::Objects::Effects;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Extensions::Logging;

namespace Client::Main::Objects::NPCS
{
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [NpcInfo(257, "Elf Soldier")] public class ElfSoldier : NPCObject
	class ElfSoldier : public NPCObject
	{
	private:
		ILogger<ElfSoldier*> *const _logger;
		WingObject *_wings;

	public:
		virtual ~ElfSoldier()
		{
			delete _logger;
			delete _wings;
		}

		ElfSoldier();

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
		Task *Load() override;

	protected:
		void HandleClick() override;
	};
}
