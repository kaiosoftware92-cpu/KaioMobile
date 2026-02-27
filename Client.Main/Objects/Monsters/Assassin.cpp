#include "Assassin.h"

using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Controls;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Monsters
{

	Assassin::Assassin()
	{
		setRenderShadow(true);
		setScale(0.95f); // Set according to C++ Setting_Monster
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *Assassin::Load()
	{
		// Model Loading Type: 14 -> File Number: 14 + 1 = 15
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(std::wstring::Format(L"Monster/Monster15.bmd")));
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await MonsterObject::Load();
		SetActionSpeed(MonsterActionType::Stop2, 0.35f);
		// C++: Models[MODEL_MONSTER01+Type].BoneHead = 20; (Additional info)
	}

	void Assassin::OnPerformAttack(int attackType)
	{
		MonsterObject::OnPerformAttack(attackType);
		Vector3 *listenerPosition = (static_cast<WalkableWorldControl*>(getWorld()))->getWalker()->getPosition();
		SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/mAssassinAttack1.wav", getPosition(), listenerPosition); // Index 2 -> Sound 65
		// SoundController.Instance.PlayBufferWithAttenuation("Sound/mAssassinAttack2.wav", Position, listenerPosition); // Index 3 -> Sound 66
	}

	void Assassin::OnDeathAnimationStart()
	{
		MonsterObject::OnDeathAnimationStart();
		Vector3 *listenerPosition = (static_cast<WalkableWorldControl*>(getWorld()))->getWalker()->getPosition();
		SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/mAssassinDie.wav", getPosition(), listenerPosition); // Index 4 -> Sound 67
	}
}
