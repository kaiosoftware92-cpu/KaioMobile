#pragma once

#include "../MonsterObject.h"
#include "../Client.Main.Objects.ModelObject.h"
#include <string>
#include "stringhelper.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Objects { class MonsterObject; }

using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Controls;
using namespace Client::Main::Models;
using namespace Client::Main::Objects::Player;
using namespace Client::Main::Core::Utilities;
using namespace Microsoft::Extensions::Logging;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Monsters
{
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [NpcInfo(7, "Giant")] public class Giant : MonsterObject
	class Giant : public MonsterObject
	{
	private:
		WeaponObject *_rightHandWeapon;
		WeaponObject *_leftHandWeapon;
		ILogger *_logger = ModelObject::getAppLoggerFactory() == nullptr ? nullptr : ModelObject::getAppLoggerFactory()->CreateLogger<MonsterObject*>();

	public:
		virtual ~Giant()
		{
			delete _rightHandWeapon;
			delete _leftHandWeapon;
			delete _logger;
		}

		Giant();

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
		Task *Load() override;

		// --- Sound handling methods (mapping from C++) ---

		// Sound mapping based on C++ SetMonsterSound(MODEL_MONSTER01 + Type, 25, 26, 27, 28, 29);
		// Sound index 0 -> Sound ID 25 (mGiant1.wav)
		// Sound index 1 -> Sound ID 26 (mGiant2.wav)
		// Sound index 2 -> Sound ID 27 (mGiantAttack1.wav)
		// Sound index 3 -> Sound ID 28 (mGiantAttack2.wav)
		// Sound index 4 -> Sound ID 29 (mGiantDie.wav)

	protected:
		void OnIdle() override;

	public:
		void OnPerformAttack(int attackType = 1) override;

		void OnReceiveDamage() override;

		void OnDeathAnimationStart() override;

		// --- Helper method for setting speed (same as in BudgeDragon) ---
	private:
		bool IsValidAction(int actionIndex);

		void SetActionSpeed(MonsterActionType actionType, float speed);
	};
}
