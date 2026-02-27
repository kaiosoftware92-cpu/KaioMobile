#include "Cyclops.h"

using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Controls;
using namespace Client::Main::Models;
using namespace Client::Main::Objects::Player;
using namespace Client::Main::Core::Utilities;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Monsters
{

	Cyclops::Cyclops()
	{
		setRenderShadow(true);
		setScale(1.0f); // Default
		_rightHandWeapon = new WeaponObject();
		_rightHandWeapon->setLinkParentAnimation(false);
		_rightHandWeapon->setParentBoneLink(41);
		getChildren()->Add(_rightHandWeapon);
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *Cyclops::Load()
	{
		// Model Loading Type: 10 -> File Number: 10 + 1 = 11
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(std::wstring::Format(L"Monster/Monster11.bmd")));
		auto item = ItemDatabase::GetItemDefinition(1, 8); // Crescent Axe
		if (item != nullptr)
		{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
			_rightHandWeapon->setModel(await BMDLoader::getInstance()->Prepare(item->TexturePath));
		}
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await MonsterObject::Load();
		SetActionSpeed(MonsterActionType::Walk, 0.28f);
		// C++: Models[MODEL_MONSTER01+Type].BoneHead = 20; (Additional info)
	}

	void Cyclops::OnIdle()
	{
		MonsterObject::OnIdle();
		Vector3 *listenerPosition = (static_cast<WalkableWorldControl*>(getWorld()))->getWalker()->getPosition();
		// Play one of the idle sounds (index 0 or 1)
		SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/mOgre1.wav", getPosition(), listenerPosition); // Index 0 -> Sound 40
		// SoundController.Instance.PlayBufferWithAttenuation("Sound/mOgre2.wav", Position, listenerPosition); // Index 1 -> Sound 41
	}

	void Cyclops::OnPerformAttack(int attackType)
	{
		MonsterObject::OnPerformAttack(attackType);
		Vector3 *listenerPosition = (static_cast<WalkableWorldControl*>(getWorld()))->getWalker()->getPosition();
		// Play one of the attack sounds (index 2 or 3)
		SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/mOgreAttack1.wav", getPosition(), listenerPosition); // Index 2 -> Sound 42
		// SoundController.Instance.PlayBufferWithAttenuation("Sound/mOgreAttack2.wav", Position, listenerPosition); // Index 3 -> Sound 43
	}

	void Cyclops::OnDeathAnimationStart()
	{
		MonsterObject::OnDeathAnimationStart();
		Vector3 *listenerPosition = (static_cast<WalkableWorldControl*>(getWorld()))->getWalker()->getPosition();
		SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/mOgreDie.wav", getPosition(), listenerPosition); // Index 4 -> Sound 44
	}
}
