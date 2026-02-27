#pragma once

#include "../MonsterObject.h"
#include <string>

using namespace Client::Main::Content;
using namespace Client::Main::Objects::Player;
using namespace Client::Main::Core::Utilities;

namespace Client::Main::Objects::Monsters
{
	class CursedKing : public MonsterObject
	{
	private:
		WeaponObject *_rightHandWeapon;
		WeaponObject *_leftHandWeapon;

	public:
		virtual ~CursedKing()
		{
			delete _rightHandWeapon;
			delete _leftHandWeapon;
		}

		CursedKing();

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
		Task *Load() override;
	};
}
