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
//ORIGINAL LINE: [NpcInfo(247, "Crossbow Guard")] public class CrossbowGuard : NPCObject
	class CrossbowGuard : public NPCObject
	{
	private:
		WeaponObject *_backWeapon; // For bolt on back
		WeaponObject *_leftHandWeapon; // For crossbow

	public:
		virtual ~CrossbowGuard()
		{
			delete _backWeapon;
			delete _leftHandWeapon;
		}

		CrossbowGuard();

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
		Task *Load() override;

		void Update(GameTime *gameTime) override;

	protected:
		void HandleClick() override;
	};
}
