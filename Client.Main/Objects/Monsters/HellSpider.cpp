#include "HellSpider.h"

using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Controls;
using namespace Client::Main::Models;
using namespace Client::Main::Objects::Player;
using namespace Client::Main::Core::Utilities;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Monsters
{

	HellSpider::HellSpider()
	{
		setRenderShadow(true);
		setScale(1.1f); // Set according to C++ Setting_Monster
		_rightHandWeapon = new WeaponObject();
		_rightHandWeapon->setLinkParentAnimation(true);
		_rightHandWeapon->setParentBoneLink(29);
		getChildren()->Add(_rightHandWeapon);
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *HellSpider::Load()
	{
		// Model Loading Type: 8 -> File Number: 8 + 1 = 9
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(std::wstring::Format(L"Monster/Monster09.bmd")));
		auto item = ItemDatabase::GetItemDefinition(5, 2); // Serpent Staff
		if (item != nullptr)
		{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
			_rightHandWeapon->setModel(await BMDLoader::getInstance()->Prepare(item->TexturePath));
		}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await MonsterObject::Load();

		// Specific PlaySpeed adjustment from C++
		SetActionSpeed(MonsterActionType::Walk, 0.7f);
	}

	void HellSpider::OnIdle()
	{
		MonsterObject::OnIdle();
		Vector3 *listenerPosition = (static_cast<WalkableWorldControl*>(getWorld()))->getWalker()->getPosition();
		SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/mHellSpider1.wav", getPosition(), listenerPosition); // Index 0 -> Sound 32
	}

	void HellSpider::OnPerformAttack(int attackType)
	{
		MonsterObject::OnPerformAttack(attackType);
		Vector3 *listenerPosition = (static_cast<WalkableWorldControl*>(getWorld()))->getWalker()->getPosition();
		SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/mHellSpiderAttack1.wav", getPosition(), listenerPosition); // Index 2 -> Sound 33
	}

	void HellSpider::OnDeathAnimationStart()
	{
		MonsterObject::OnDeathAnimationStart();
		Vector3 *listenerPosition = (static_cast<WalkableWorldControl*>(getWorld()))->getWalker()->getPosition();
		SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/mHellSpiderDie.wav", getPosition(), listenerPosition); // Index 4 -> Sound 34
	}
}
