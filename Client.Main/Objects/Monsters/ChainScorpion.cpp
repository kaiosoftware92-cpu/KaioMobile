#include "ChainScorpion.h"

using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Controls;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Monsters
{

	ChainScorpion::ChainScorpion()
	{
		setRenderShadow(true);
		setScale(1.1f); // Set according to C++ Setting_Monster
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *ChainScorpion::Load()
	{
		// Model Loading Type: 20 -> File Number: 20 + 1 = 21
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(std::wstring::Format(L"Monster/Monster21.bmd")));
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await MonsterObject::Load();
		SetActionSpeed(MonsterActionType::Walk, 0.4f);
	}

	void ChainScorpion::OnIdle()
	{
		MonsterObject::OnIdle();
		Vector3 *listenerPosition = (static_cast<WalkableWorldControl*>(getWorld()))->getWalker()->getPosition();
		SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/mScorpion1.wav", getPosition(), listenerPosition); // Index 0 -> Sound 77
		// SoundController.Instance.PlayBufferWithAttenuation("Sound/mScorpion2.wav", Position, listenerPosition); // Index 1 -> Sound 78
	}

	void ChainScorpion::OnPerformAttack(int attackType)
	{
		MonsterObject::OnPerformAttack(attackType);
		Vector3 *listenerPosition = (static_cast<WalkableWorldControl*>(getWorld()))->getWalker()->getPosition();
		SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/mScorpionAttack1.wav", getPosition(), listenerPosition); // Index 2 -> Sound 79
		// SoundController.Instance.PlayBufferWithAttenuation("Sound/mScorpionAttack2.wav", Position, listenerPosition); // Index 3 -> Sound 80
	}

	void ChainScorpion::OnDeathAnimationStart()
	{
		MonsterObject::OnDeathAnimationStart();
		Vector3 *listenerPosition = (static_cast<WalkableWorldControl*>(getWorld()))->getWalker()->getPosition();
		SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/mScorpionDie.wav", getPosition(), listenerPosition); // Index 4 -> Sound 81
	}
}
