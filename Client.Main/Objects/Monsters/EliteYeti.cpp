#include "EliteYeti.h"

using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Controls;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Monsters
{

	EliteYeti::EliteYeti()
	{
		setRenderShadow(true);
		setScale(1.4f); // Set according to C++ Setting_Monster
		setBlood(true);
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *EliteYeti::Load()
	{
		// Model Loading Type: 13 -> File Number: 13 + 1 = 14
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(std::wstring::Format(L"Monster/Monster14.bmd")));
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await MonsterObject::Load();

		// Animation speeds from C++ OpenMonsterModel base defaults + Elite Yeti walk override
		// No special multiplier applies (type 13 is not 3/5/25/37/42)
		SetActionSpeed(MonsterActionType::Stop1, 0.25f);
		SetActionSpeed(MonsterActionType::Stop2, 0.20f);
		SetActionSpeed(MonsterActionType::Walk, 0.28f); // Override from default 0.34f
		SetActionSpeed(MonsterActionType::Attack1, 0.33f);
		SetActionSpeed(MonsterActionType::Attack2, 0.33f);
		SetActionSpeed(MonsterActionType::Shock, 0.5f);
		SetActionSpeed(MonsterActionType::Die, 0.55f);
		// C++: Models[MODEL_ELITE_YETI].BoneHead = 20;
	}

	void EliteYeti::OnIdle()
	{
		MonsterObject::OnIdle();
		Vector3 *listenerPosition = (static_cast<WalkableWorldControl*>(getWorld()))->getWalker()->getPosition();
		// Play one of the idle sounds (index 0 or 1 -> sound 68 or 69)
		SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/mYeti1.wav", getPosition(), listenerPosition); // Sound 68
		// Consider adding logic for Sound 69 (mYeti2.wav) if desired
	}

	void EliteYeti::OnPerformAttack(int attackType)
	{
		MonsterObject::OnPerformAttack(attackType);
		Vector3 *listenerPosition = (static_cast<WalkableWorldControl*>(getWorld()))->getWalker()->getPosition();
		SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/mYetiAttack1.wav", getPosition(), listenerPosition); // Index 2 -> Sound 70
	}

	void EliteYeti::OnDeathAnimationStart()
	{
		MonsterObject::OnDeathAnimationStart();
		Vector3 *listenerPosition = (static_cast<WalkableWorldControl*>(getWorld()))->getWalker()->getPosition();
		SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/mYetiDie.wav", getPosition(), listenerPosition); // Index 4 -> Sound 71
	}
}
