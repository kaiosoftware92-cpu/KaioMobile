#include "StoneGolem.h"

using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Controls;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Monsters
{

	StoneGolem::StoneGolem()
	{
		setRenderShadow(true);
		setScale(1.0f); // Default
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *StoneGolem::Load()
	{
		// Model Loading Type: 25 -> File Number: 25 + 1 = 26
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(std::wstring::Format(L"Monster/Monster26.bmd")));
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await MonsterObject::Load();
		// C++: PlaySpeed *= 0.7f for actions Stop1 to Die (except Die itself) if Type == 25
		// Apply if needed based on action indices
		SetActionSpeed(MonsterActionType::Stop1, 0.25f * 0.7f);
		SetActionSpeed(MonsterActionType::Stop2, 0.20f * 0.7f);
		SetActionSpeed(MonsterActionType::Walk, 0.34f * 0.7f);
		SetActionSpeed(MonsterActionType::Attack1, 0.33f * 0.7f);
		SetActionSpeed(MonsterActionType::Attack2, 0.33f * 0.7f);
		SetActionSpeed(MonsterActionType::Shock, 0.5f * 0.7f);
		// C++: Models[MODEL_MONSTER01+Type].BoneHead = 5;
	}

	void StoneGolem::OnIdle()
	{
		MonsterObject::OnIdle();
		Vector3 *listenerPosition = (static_cast<WalkableWorldControl*>(getWorld()))->getWalker()->getPosition();
		SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/mGolem1.wav", getPosition(), listenerPosition); // Index 0 -> Sound 100
																											 // SoundController.Instance.PlayBufferWithAttenuation("Sound/mGolem2.wav", Position, listenerPosition); // Index 1 -> Sound 101
	}

	void StoneGolem::OnPerformAttack(int attackType)
	{
		MonsterObject::OnPerformAttack(attackType);
		Vector3 *listenerPosition = (static_cast<WalkableWorldControl*>(getWorld()))->getWalker()->getPosition();
		SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/mGolemAttack1.wav", getPosition(), listenerPosition); // Index 2 -> Sound 102
																												   // SoundController.Instance.PlayBufferWithAttenuation("Sound/mGolemAttack2.wav", Position, listenerPosition); // Index 3 -> Sound 103
	}

	void StoneGolem::OnDeathAnimationStart()
	{
		MonsterObject::OnDeathAnimationStart();
		Vector3 *listenerPosition = (static_cast<WalkableWorldControl*>(getWorld()))->getWalker()->getPosition();
		SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/mGolemDie.wav", getPosition(), listenerPosition); // Index 4 -> Sound 104
	}
}
