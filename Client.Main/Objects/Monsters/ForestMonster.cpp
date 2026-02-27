#include "ForestMonster.h"

using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Controls;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Monsters
{

	ForestMonster::ForestMonster()
	{
		setRenderShadow(true);
		setScale(0.75f); // Set according to C++ Setting_Monster
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *ForestMonster::Load()
	{
		// Model Loading Type: 23 -> File Number: 23 + 1 = 24
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(std::wstring::Format(L"Monster/Monster24.bmd")));
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await MonsterObject::Load();
		// No specific PlaySpeed adjustments mentioned
		// C++: Models[MODEL_MONSTER01+Type].BoneHead = 6;
	}

	void ForestMonster::OnIdle()
	{
		MonsterObject::OnIdle();
		Vector3 *listenerPosition = (static_cast<WalkableWorldControl*>(getWorld()))->getWalker()->getPosition();
		SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/mWoodMon1.wav", getPosition(), listenerPosition); // Index 0 -> Sound 90
																											   // SoundController.Instance.PlayBufferWithAttenuation("Sound/mWoodMon2.wav", Position, listenerPosition); // Index 1 -> Sound 91
	}

	void ForestMonster::OnPerformAttack(int attackType)
	{
		MonsterObject::OnPerformAttack(attackType);
		Vector3 *listenerPosition = (static_cast<WalkableWorldControl*>(getWorld()))->getWalker()->getPosition();
		SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/mWoodMonAttack1.wav", getPosition(), listenerPosition); // Index 2 -> Sound 92
																													 // SoundController.Instance.PlayBufferWithAttenuation("Sound/mWoodMonAttack2.wav", Position, listenerPosition); // Index 3 -> Sound 93
	}

	void ForestMonster::OnDeathAnimationStart()
	{
		MonsterObject::OnDeathAnimationStart();
		Vector3 *listenerPosition = (static_cast<WalkableWorldControl*>(getWorld()))->getWalker()->getPosition();
		SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/mWoodMonDie.wav", getPosition(), listenerPosition); // Index 4 -> Sound 94
	}
}
