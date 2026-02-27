#include "RedDragon.h"

using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Controls;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Monsters
{

	RedDragon::RedDragon()
	{
		setRenderShadow(true);
		setScale(1.3f); // Set according to C++ Setting_Monster
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *RedDragon::Load()
	{
		// Model Loading Type: 31 -> File Number: 31 + 1 = 32
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(std::wstring::Format(L"Monster/Monster32.bmd")));
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await MonsterObject::Load();

		// Specific PlaySpeed adjustments from C++ Setting_Monster
		if (getModel() == nullptr ? nullptr :!getModel()->getActions().empty())
		{
			// Indices might need adjustment based on actual MonsterActionType enum
			constexpr int ATTACK1_INDEX = static_cast<int>(MonsterActionType::Attack1); // Example
			constexpr int ATTACK2_INDEX = static_cast<int>(MonsterActionType::Attack2); // Example
			//const int STOP2_INDEX = ...; // Need mapping for Stop2
			//const int DIE_PLUS_1_INDEX = ...; // Need mapping for Die+1

			if (ATTACK1_INDEX < getModel()->getActions().size() && getModel()->getActions()[ATTACK1_INDEX] != nullptr)
			{
				getModel()->getActions()[ATTACK1_INDEX]->PlaySpeed = 0.5f;
			}
			if (ATTACK2_INDEX < getModel()->getActions().size() && getModel()->getActions()[ATTACK2_INDEX] != nullptr)
			{
				getModel()->getActions()[ATTACK2_INDEX]->PlaySpeed = 0.7f;
			}
			//if (STOP2_INDEX < Model.Actions.Length && Model.Actions[STOP2_INDEX] != null)
			//    Model.Actions[STOP2_INDEX].PlaySpeed = 0.8f;
			//if (DIE_PLUS_1_INDEX < Model.Actions.Length && Model.Actions[DIE_PLUS_1_INDEX] != null)
			//    Model.Actions[DIE_PLUS_1_INDEX].PlaySpeed = 0.8f;
		}
	}

	void RedDragon::OnIdle()
	{
		MonsterObject::OnIdle();
		Vector3 *listenerPosition = (static_cast<WalkableWorldControl*>(getWorld()))->getWalker()->getPosition();
		SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/mYeti1.wav", getPosition(), listenerPosition); // Index 0 -> Sound 123
	}

	void RedDragon::OnPerformAttack(int attackType)
	{
		MonsterObject::OnPerformAttack(attackType);
		Vector3 *listenerPosition = (static_cast<WalkableWorldControl*>(getWorld()))->getWalker()->getPosition();
		SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/mBullAttack1.wav", getPosition(), listenerPosition); // Index 2 -> Sound 124
	}

	void RedDragon::OnDeathAnimationStart()
	{
		MonsterObject::OnDeathAnimationStart();
		Vector3 *listenerPosition = (static_cast<WalkableWorldControl*>(getWorld()))->getWalker()->getPosition();
		SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/mYetiDie.wav", getPosition(), listenerPosition); // Index 4 -> Sound 125
	}
}
