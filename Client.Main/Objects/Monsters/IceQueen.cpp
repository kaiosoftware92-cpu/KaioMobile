#include "IceQueen.h"

using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Controls;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Monsters
{

	IceQueen::IceQueen()
	{
		setRenderShadow(true);
		setBlendMesh(2);
		setScale(1.1f); // Set according to C++ Setting_Monster
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *IceQueen::Load()
	{
		// Model Loading Type: 18 -> File Number: 18 + 1 = 19
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(std::wstring::Format(L"Monster/Monster19.bmd")));
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await MonsterObject::Load();
		// No specific PlaySpeed adjustments mentioned
		// C++: Models[MODEL_MONSTER01+Type].BoneHead = 16;
	}

	void IceQueen::OnIdle()
	{
		MonsterObject::OnIdle();
		Vector3 *listenerPosition = (static_cast<WalkableWorldControl*>(getWorld()))->getWalker()->getPosition();
		SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/mIceQueen1.wav", getPosition(), listenerPosition);
		// SoundController.Instance.PlayBufferWithAttenuation("Sound/mIceQueen2.wav", Position, listenerPosition);
	}

	void IceQueen::OnPerformAttack(int attackType)
	{
		MonsterObject::OnPerformAttack(attackType);
		Vector3 *listenerPosition = (static_cast<WalkableWorldControl*>(getWorld()))->getWalker()->getPosition();
		SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/mIceQueenAttack1.wav", getPosition(), listenerPosition);
		// SoundController.Instance.PlayBufferWithAttenuation("Sound/mIceQueenAttack2.wav", Position, listenerPosition);
	}

	void IceQueen::OnDeathAnimationStart()
	{
		MonsterObject::OnDeathAnimationStart();
		Vector3 *listenerPosition = (static_cast<WalkableWorldControl*>(getWorld()))->getWalker()->getPosition();
		SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/mIceQueenDie.wav", getPosition(), listenerPosition);
	}
}
