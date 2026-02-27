#include "DarkKnight.h"

using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Controls;
using namespace Client::Main::Models;
using namespace Client::Main::Objects::Player;
using namespace Client::Main::Core::Utilities;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Monsters
{

	DarkKnight::DarkKnight()
	{
		setRenderShadow(true);
		setScale(0.8f); // Set according to C++ Setting_Monster
		_rightHandWeapon = new WeaponObject();
		_rightHandWeapon->setLinkParentAnimation(false);
		_rightHandWeapon->setParentBoneLink(26);
		getChildren()->Add(_rightHandWeapon);
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *DarkKnight::Load()
	{
		// Model Loading Type: 3 -> File Number: 3 + 1 = 4
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(std::wstring::Format(L"Monster/Monster04.bmd")));
		auto item = ItemDatabase::GetItemDefinition(0, 13); // Double Blade
		if (item != nullptr)
		{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
			_rightHandWeapon->setModel(await BMDLoader::getInstance()->Prepare(item->TexturePath));
		}
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await MonsterObject::Load();
		SetActionSpeed(MonsterActionType::Stop1, 0.25f * 1.2f);
		SetActionSpeed(MonsterActionType::Stop2, 0.20f * 1.2f);
		SetActionSpeed(MonsterActionType::Walk, 0.34f * 1.2f);
		SetActionSpeed(MonsterActionType::Attack1, 0.33f * 1.2f);
		SetActionSpeed(MonsterActionType::Attack2, 0.33f * 1.2f);
		SetActionSpeed(MonsterActionType::Shock, 0.5f * 1.2f);
	}

	void DarkKnight::OnIdle()
	{
		MonsterObject::OnIdle();
		Vector3 *listenerPosition = (static_cast<WalkableWorldControl*>(getWorld()))->getWalker()->getPosition();
		SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/mDarkKnight1.wav", getPosition(), listenerPosition); // Index 0 -> Sound 15
	}

	void DarkKnight::OnPerformAttack(int attackType)
	{
		MonsterObject::OnPerformAttack(attackType);
		Vector3 *listenerPosition = (static_cast<WalkableWorldControl*>(getWorld()))->getWalker()->getPosition();
		SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/mDarkKnightAttack1.wav", getPosition(), listenerPosition); // Index 2 -> Sound 17
	}

	void DarkKnight::OnDeathAnimationStart()
	{
		MonsterObject::OnDeathAnimationStart();
		Vector3 *listenerPosition = (static_cast<WalkableWorldControl*>(getWorld()))->getWalker()->getPosition();
		SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/mDarkKnightDie.wav", getPosition(), listenerPosition); // Index 4 -> Sound 19
	}
}
