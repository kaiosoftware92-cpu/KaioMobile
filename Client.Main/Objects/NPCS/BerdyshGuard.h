#pragma once

#include "../NPCObject.h"

using namespace Client::Main::Content;
using namespace Client::Main::Core::Utilities;
using namespace Client::Main::Models;
using namespace Client::Main::Objects::Player;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::NPCS
{
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [NpcInfo(249, "Berdysh Guard")] public class BerdyshGuard : NPCObject
	class BerdyshGuard : public NPCObject
	{
	private:
		WeaponObject *_leftHandWeapon;

	public:
		virtual ~BerdyshGuard()
		{
			delete _leftHandWeapon;
		}

		BerdyshGuard();
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
		Task *Load() override;

		void Update(GameTime *gameTime) override;

	protected:
		void HandleClick() override;
	};
}
