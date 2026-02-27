#include "Hound.h"

using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Controls;
using namespace Client::Main::Models;
using namespace Client::Main::Objects::Player;
using namespace Client::Main::Core::Utilities;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Monsters
{

	Hound::Hound()
	{
		setRenderShadow(true);
		setScale(0.85f); // Set according to C++ Setting_Monster
		_rightHandWeapon = new WeaponObject();
		_rightHandWeapon->setLinkParentAnimation(false);
		_rightHandWeapon->setParentBoneLink(19);
		getChildren()->Add(_rightHandWeapon);
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *Hound::Load()
	{
		// Model Loading Type: 1 -> File Number: 1 + 1 = 2
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(std::wstring::Format(L"Monster/Monster02.bmd")));
		auto item = ItemDatabase::GetItemDefinition(0, 4); // Sword of Assassin
		if (item != nullptr)
		{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
			_rightHandWeapon->setModel(await BMDLoader::getInstance()->Prepare(item->TexturePath));
		}
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await MonsterObject::Load();
		// No specific PlaySpeed adjustments mentioned for this monster in OpenMonsterModel's switch
	}

	void Hound::OnIdle()
	{
		MonsterObject::OnIdle();
		Vector3 *listenerPosition = (static_cast<WalkableWorldControl*>(getWorld()))->getWalker()->getPosition();
		// Play one of the idle sounds (index 0 or 1)
		SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/mHound1.wav", getPosition(), listenerPosition); // Index 0 -> Sound 5
		// SoundController.Instance.PlayBufferWithAttenuation("Sound/mHound2.wav", Position, listenerPosition); // Index 1 -> Sound 6
	}

	void Hound::OnPerformAttack(int attackType)
	{
		MonsterObject::OnPerformAttack(attackType);
		Vector3 *listenerPosition = (static_cast<WalkableWorldControl*>(getWorld()))->getWalker()->getPosition();
		// Play one of the attack sounds (index 2 or 3)
		SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/mHoundAttack1.wav", getPosition(), listenerPosition); // Index 2 -> Sound 7
		// SoundController.Instance.PlayBufferWithAttenuation("Sound/mHoundAttack2.wav", Position, listenerPosition); // Index 3 -> Sound 8
	}

	void Hound::OnDeathAnimationStart()
	{
		MonsterObject::OnDeathAnimationStart();
		Vector3 *listenerPosition = (static_cast<WalkableWorldControl*>(getWorld()))->getWalker()->getPosition();
		SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/mHoundDie.wav", getPosition(), listenerPosition); // Index 4 -> Sound 9
	}
}
