#include "MegaCrust.h"

using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Controls;
using namespace Microsoft::Xna::Framework;
using namespace Client::Main::Objects::Player;
using namespace Client::Main::Core::Utilities;
using namespace Client::Main::Models;

namespace Client::Main::Objects::Monsters
{

	MegaCrust::MegaCrust()
	{
		setScale(1.1f);
		setBlendMesh(1);
		setBlendMeshLight(1.0f);
		_rightHandWeapon = new WeaponObject();
		_rightHandWeapon->setLinkParentAnimation(false);
		_rightHandWeapon->setParentBoneLink(36);
		_rightHandWeapon->setItemLevel(5);
		_leftHandWeapon = new WeaponObject();
		_leftHandWeapon->setLinkParentAnimation(false);
		_leftHandWeapon->setParentBoneLink(45);
		_leftHandWeapon->setItemLevel(0);
		getChildren()->Add(_rightHandWeapon);
		getChildren()->Add(_leftHandWeapon);
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *MegaCrust::Load()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(std::wstring::Format(L"Monster/Monster53.bmd")));
		auto item = ItemDatabase::GetItemDefinition(0, 18); // Thunder Blade
		if (item != nullptr)
		{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
			_rightHandWeapon->setModel(await BMDLoader::getInstance()->Prepare(item->TexturePath));
		}
		auto shield = ItemDatabase::GetItemDefinition(6, 14); // Legendary Shield
		if (shield != nullptr)
		{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
			_leftHandWeapon->setModel(await BMDLoader::getInstance()->Prepare(shield->TexturePath));
		}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await MonsterObject::Load();

		// Specific PlaySpeed adjustment from C++ OpenMonsterModel
		if (getModel() == nullptr ? nullptr :!getModel()->getActions().empty())
		{
			constexpr int MONSTER_ACTION_DIE = static_cast<int>(MonsterActionType::Die);
			if (MONSTER_ACTION_DIE < getModel()->getActions().size() && getModel()->getActions()[MONSTER_ACTION_DIE] != nullptr)
			{
				getModel()->getActions()[MONSTER_ACTION_DIE]->PlaySpeed = 0.22f;
			}
		}
	}

	void MegaCrust::OnIdle()
	{
		MonsterObject::OnIdle();
		Vector3 *listenerPosition = (static_cast<WalkableWorldControl*>(getWorld()))->getWalker()->getPosition();
		SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/mMegaCrust1.wav", getPosition(), listenerPosition); // Sound 180
	}

	void MegaCrust::OnPerformAttack(int attackType)
	{
		MonsterObject::OnPerformAttack(attackType);
		Vector3 *listenerPosition = (static_cast<WalkableWorldControl*>(getWorld()))->getWalker()->getPosition();
		SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/mMegaCrustAttack1.wav", getPosition(), listenerPosition); // Sound 181
	}

	void MegaCrust::OnDeathAnimationStart()
	{
		MonsterObject::OnDeathAnimationStart();
		Vector3 *listenerPosition = (static_cast<WalkableWorldControl*>(getWorld()))->getWalker()->getPosition();
		SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/mMegaCrustDie.wav", getPosition(), listenerPosition); // Sound 182
	}
}
