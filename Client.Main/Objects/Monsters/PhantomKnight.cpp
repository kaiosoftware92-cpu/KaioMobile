#include "PhantomKnight.h"

using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Controls;
using namespace Client::Main::Objects::Player;
using namespace Client::Main::Core::Utilities;
using namespace Microsoft::Xna::Framework;
using namespace Client::Main::Models;

namespace Client::Main::Objects::Monsters
{

	PhantomKnight::PhantomKnight()
	{
		setScale(1.45f);
		_rightHandWeapon = new WeaponObject();
		_rightHandWeapon->setLinkParentAnimation(false);
		_rightHandWeapon->setParentBoneLink(30);
		_rightHandWeapon->setItemLevel(5);
		getChildren()->Add(_rightHandWeapon);
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *PhantomKnight::Load()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(std::wstring::Format(L"Monster/Monster54.bmd")));
		auto item = ItemDatabase::GetItemDefinition(0, 17); // Dark Breaker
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
			constexpr int MONSTER_ACTION_DIE = static_cast<int>(MonsterActionType::Die);
			if (MONSTER_ACTION_DIE < getModel()->getActions().size() && getModel()->getActions()[MONSTER_ACTION_DIE] != nullptr)
			{
				getModel()->getActions()[MONSTER_ACTION_DIE]->PlaySpeed = 0.22f;
			}
		}
	}

	void PhantomKnight::OnIdle()
	{
		MonsterObject::OnIdle();
		Vector3 *listenerPosition = (static_cast<WalkableWorldControl*>(getWorld()))->getWalker()->getPosition();
		SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/mPhantom1.wav", getPosition(), listenerPosition); // Sound 168
	}

	void PhantomKnight::OnPerformAttack(int attackType)
	{
		MonsterObject::OnPerformAttack(attackType);
		Vector3 *listenerPosition = (static_cast<WalkableWorldControl*>(getWorld()))->getWalker()->getPosition();
		SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/mPhantomAttack1.wav", getPosition(), listenerPosition); // Sound 169
	}

	void PhantomKnight::OnDeathAnimationStart()
	{
		MonsterObject::OnDeathAnimationStart();
		Vector3 *listenerPosition = (static_cast<WalkableWorldControl*>(getWorld()))->getWalker()->getPosition();
		SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/mPhantomDie.wav", getPosition(), listenerPosition); // Sound 170
	}
}
