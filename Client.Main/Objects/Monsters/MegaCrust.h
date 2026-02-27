#pragma once

#include "../MonsterObject.h"
#include <string>

using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Controls;
using namespace Microsoft::Xna::Framework;
using namespace Client::Main::Objects::Player;
using namespace Client::Main::Core::Utilities;
using namespace Client::Main::Models;

namespace Client::Main::Objects::Monsters
{
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [NpcInfo(71, "Mega Crust")] public class MegaCrust : MonsterObject
	class MegaCrust : public MonsterObject
	{
	private:
		WeaponObject *_rightHandWeapon;
		WeaponObject *_leftHandWeapon;
	public:
		virtual ~MegaCrust()
		{
			delete _rightHandWeapon;
			delete _leftHandWeapon;
		}

		MegaCrust();

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
		Task *Load() override;

		// Sound mapping based on C++ SetMonsterSound(MODEL_MONSTER01 + Type, 180, 180, 181, 181, 182);
	protected:
		void OnIdle() override;

	public:
		void OnPerformAttack(int attackType = 1) override;

		void OnDeathAnimationStart() override;
	};
}
