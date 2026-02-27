#include "BudgeDragon.h"
#include "../../Controls/WalkableWorldControl.h"

using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Models;
using namespace Microsoft::Extensions::Logging;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Monsters
{

	BudgeDragon::BudgeDragon()
	{
		setRenderShadow(true);
		setScale(0.5f);
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *BudgeDragon::Load()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(std::wstring::Format(L"Monster/Monster03.bmd")));
		Vector3 tempVar(getPosition()->X, getPosition()->Y, getPosition()->Z - 40.0f);
		setPosition(&tempVar);
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await MonsterObject::Load();
		SetActionSpeed(MonsterActionType::Walk, 0.7f);
	}

	void BudgeDragon::OnIdle()
	{
		MonsterObject::OnIdle();
		Vector3 *listenerPosition = (static_cast<Controls::WalkableWorldControl*>(getWorld()))->getWalker()->getPosition();
		SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/mBudge1.wav", getPosition(), listenerPosition);
	}

	void BudgeDragon::OnStartWalk()
	{
		MonsterObject::OnStartWalk();
		Vector3 *listenerPosition = (static_cast<Controls::WalkableWorldControl*>(getWorld()))->getWalker()->getPosition();
		// SoundController.Instance.PlayBufferWithAttenuation("Sound/mBudge1.wav", Position, listenerPosition);
	}

	void BudgeDragon::OnPerformAttack(int attackType)
	{
		MonsterObject::OnPerformAttack(attackType);
		Vector3 *listenerPosition = (static_cast<Controls::WalkableWorldControl*>(getWorld()))->getWalker()->getPosition();
		SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/mBudgeAttack1.wav", getPosition(), listenerPosition);
	}

	void BudgeDragon::OnReceiveDamage()
	{
		MonsterObject::OnReceiveDamage();
		Vector3 *listenerPosition = (static_cast<Controls::WalkableWorldControl*>(getWorld()))->getWalker()->getPosition();
		SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/mBudgeAttack1.wav", getPosition(), listenerPosition); // In C++ it was the same sound as the attack
	}

	void BudgeDragon::OnDeathAnimationStart()
	{
		MonsterObject::OnDeathAnimationStart();
		Vector3 *listenerPosition = (static_cast<Controls::WalkableWorldControl*>(getWorld()))->getWalker()->getPosition();
		SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/mBudgeDie.wav", getPosition(), listenerPosition);
	}
}
