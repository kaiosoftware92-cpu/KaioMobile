#pragma once

#include "../NPCObject.h"
#include <string>
#include <cmath>

using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Objects::Effects;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::NPCS
{
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [NpcInfo(237, "Charon")] public class Charon : NPCObject
	class Charon : public NPCObject
	{
	private:
		Lightning2Effect *const _ligh1;
		Lightning2Effect *const _ligh2;

	public:
		virtual ~Charon()
		{
			delete _ligh1;
			delete _ligh2;
		}

		Charon();

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
		Task *Load() override;

		void Update(GameTime *gameTime) override;
	protected:
		void HandleClick() override;
	};
}
