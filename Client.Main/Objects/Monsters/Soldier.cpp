#include "Soldier.h"

using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Controls;
using namespace Client::Main::Objects::Player;
using namespace Client::Main::Core::Utilities;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Monsters
{

	Soldier::Soldier()
	{
		setScale(1.3f);
		_leftHandWeapon = new WeaponObject();
		_leftHandWeapon->setLinkParentAnimation(false);
		_leftHandWeapon->setParentBoneLink(33);
		getChildren()->Add(_leftHandWeapon);
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *Soldier::Load()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(std::wstring::Format(L"Monster/Monster41.bmd")));
		auto weapon = ItemDatabase::GetItemDefinition(4, 14); // Aquagold Crossbow
		if (weapon != nullptr)
		{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
			_leftHandWeapon->setModel(await BMDLoader::getInstance()->Prepare(weapon->TexturePath));
		}
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await MonsterObject::Load();
		// C++: Models[MODEL_MONSTER01+Type].BoneHead = 6; (for Soldier)
	}

	void Soldier::OnIdle()
	{
		MonsterObject::OnIdle();
		Vector3 *listenerPosition = (static_cast<WalkableWorldControl*>(getWorld()))->getWalker()->getPosition();
		SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/mLizardKing1.wav", getPosition(), listenerPosition); // Sound 138
	}

	void Soldier::OnPerformAttack(int attackType)
	{
		MonsterObject::OnPerformAttack(attackType);
		Vector3 *listenerPosition = (static_cast<WalkableWorldControl*>(getWorld()))->getWalker()->getPosition();
		if (attackType == 1)
		{
			SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/mLizardKing1.wav", getPosition(), listenerPosition); // Sound 138
		}
		else
		{
			SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/mLizardKing2.wav", getPosition(), listenerPosition); // Sound 139
		}
	}

	void Soldier::OnDeathAnimationStart()
	{
		MonsterObject::OnDeathAnimationStart();
		Vector3 *listenerPosition = (static_cast<WalkableWorldControl*>(getWorld()))->getWalker()->getPosition();
		SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/mGorgonDie.wav", getPosition(), listenerPosition); // Sound 140
	}
}
