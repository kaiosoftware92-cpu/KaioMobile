#include "Goblin.h"

using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Controls;
using namespace Client::Main::Models;
using namespace Client::Main::Objects::Player;
using namespace Client::Main::Core::Utilities;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Monsters
{

	Goblin::Goblin()
	{
		setRenderShadow(true);
		setScale(0.8f); // Set according to C++ Setting_Monster
		_rightHandWeapon = new WeaponObject();
		_rightHandWeapon->setLinkParentAnimation(false);
		_rightHandWeapon->setParentBoneLink(31);
		getChildren()->Add(_rightHandWeapon);
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *Goblin::Load()
	{
		// Model Loading Type: 19 -> File Number: 19 + 1 = 20
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(std::wstring::Format(L"Monster/Monster20.bmd")));
		auto item = ItemDatabase::GetItemDefinition(1, 0); // Axe
		if (item != nullptr)
		{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
			_rightHandWeapon->setModel(await BMDLoader::getInstance()->Prepare(item->TexturePath));
		}
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await MonsterObject::Load();

		// Specific PlaySpeed adjustment from C++ OpenMonsterModel
		if (getModel() == nullptr ? nullptr :!getModel()->getActions().empty())
		{
			constexpr int MONSTER_ACTION_WALK = static_cast<int>(MonsterActionType::Walk);
			if (MONSTER_ACTION_WALK < getModel()->getActions().size() && getModel()->getActions()[MONSTER_ACTION_WALK] != nullptr)
			{
				SetActionSpeed(MonsterActionType::Walk, 0.6f);
				// C++: Models[MODEL_MONSTER01+Type].BoneHead = 6;
			}
		}
	}

	void Goblin::OnIdle()
	{
		MonsterObject::OnIdle();
		Vector3 *listenerPosition = (static_cast<WalkableWorldControl*>(getWorld()))->getWalker()->getPosition();
		SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/mGoblin1.wav", getPosition(), listenerPosition); // Index 0 -> Sound 72
																											  // SoundController.Instance.PlayBufferWithAttenuation("Sound/mGoblin2.wav", Position, listenerPosition); // Index 1 -> Sound 73
	}

	void Goblin::OnPerformAttack(int attackType)
	{
		MonsterObject::OnPerformAttack(attackType);
		Vector3 *listenerPosition = (static_cast<WalkableWorldControl*>(getWorld()))->getWalker()->getPosition();
		SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/mGoblinAttack1.wav", getPosition(), listenerPosition); // Index 2 -> Sound 74
																													// SoundController.Instance.PlayBufferWithAttenuation("Sound/mGoblinAttack2.wav", Position, listenerPosition); // Index 3 -> Sound 75
	}

	void Goblin::OnDeathAnimationStart()
	{
		MonsterObject::OnDeathAnimationStart();
		Vector3 *listenerPosition = (static_cast<WalkableWorldControl*>(getWorld()))->getWalker()->getPosition();
		SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/mGoblinDie.wav", getPosition(), listenerPosition); // Index 4 -> Sound 76
	}
}
