#pragma once

#include "Lich.h"

using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Models;
using namespace Client::Main::Objects::Player;
using namespace Client::Main::Core::Utilities;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Monsters
{
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [NpcInfo(9, "Thunder Lich")] public class ThunderLich : Lich
	class ThunderLich : public Lich // Inherits from Lich
	{
	private:
		WeaponObject *_rightHandWeapon;
	public:
		virtual ~ThunderLich()
		{
			delete _rightHandWeapon;
		}

		ThunderLich();
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
		Task *Load() override;
		// Load() and sound methods inherited
		// Sounds are inherited from Lich
	};
}
