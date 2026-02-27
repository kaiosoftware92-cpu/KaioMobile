#include "BloodyWolf.h"

using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Controls;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Monsters
{

	BloodyWolf::BloodyWolf()
	{
		setScale(2.2f);
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *BloodyWolf::Load()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(std::wstring::Format(L"Monster/Monster44.bmd")));
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await MonsterObject::Load();
		// C++: Models[MODEL_MONSTER01+Type].BoneHead = 7;
	}

	void BloodyWolf::OnIdle()
	{
		MonsterObject::OnIdle();
		Vector3 *listenerPosition = (static_cast<WalkableWorldControl*>(getWorld()))->getWalker()->getPosition();
		SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/blood1.wav", getPosition(), listenerPosition); // Sound 150
	}

	void BloodyWolf::OnPerformAttack(int attackType)
	{
		MonsterObject::OnPerformAttack(attackType);
		Vector3 *listenerPosition = (static_cast<WalkableWorldControl*>(getWorld()))->getWalker()->getPosition();
		if (attackType == 1)
		{
			SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/blood_attack1.wav", getPosition(), listenerPosition); // Sound 151
		}
		else
		{
			SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/blood_attack2.wav", getPosition(), listenerPosition); // Sound 152
		}
	}

	void BloodyWolf::OnDeathAnimationStart()
	{
		MonsterObject::OnDeathAnimationStart();
		Vector3 *listenerPosition = (static_cast<WalkableWorldControl*>(getWorld()))->getWalker()->getPosition();
		SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/blood_die.wav", getPosition(), listenerPosition); // Sound 153
	}
}
