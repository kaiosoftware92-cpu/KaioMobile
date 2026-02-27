#pragma once

#include "Hound.h"

using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Models;
using namespace Client::Main::Objects::Player;
using namespace Client::Main::Core::Utilities;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Monsters
{
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [NpcInfo(5, "Hell Hound")] public class HellHound : Hound
	class HellHound : public Hound // Inherits from Hound as it uses the same model/sounds
	{
	private:
		WeaponObject *_rightHandWeapon;
		WeaponObject *_leftHandWeapon;
	public:
		virtual ~HellHound()
		{
			delete _rightHandWeapon;
			delete _leftHandWeapon;
		}

		HellHound();

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
		Task *Load() override;

		// Load() and sound methods are inherited from Hound
		// Sounds are inherited from Hound
	};
}
