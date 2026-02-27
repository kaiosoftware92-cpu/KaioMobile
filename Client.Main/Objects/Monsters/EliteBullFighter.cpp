#include "EliteBullFighter.h"

using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Controls;
using namespace Client::Main::Core::Utilities;
using namespace Client::Main::Models;
using namespace Client::Main::Objects::Player;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Monsters
{

	EliteBullFighter::EliteBullFighter()
	{
		setRenderShadow(true);
		setScale(1.15f);

		setEnableCustomShader(true);
		setSimpleColorMode(true);
		Vector3 tempVar(0.25f, 0.15f, 0.0f);
		setGlowColor(&tempVar);
		setGlowIntensity(7.0f);

		_rightHandWeapon = new WeaponObject();
		_rightHandWeapon->setLinkParentAnimation(false);
		_rightHandWeapon->setParentBoneLink(42);
		_rightHandWeapon->setItemLevel(1);
		getChildren()->Add(_rightHandWeapon);
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *EliteBullFighter::Load()
	{
		// Model Loading Type: 0 -> File Number: 0 + 1 = 1
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(std::wstring::Format(L"Monster/Monster01.bmd")));
		auto item = ItemDatabase::GetItemDefinition(3, 7); // Berdysh
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		_rightHandWeapon->setModel(await BMDLoader::getInstance()->Prepare(item->TexturePath));
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await MonsterObject::Load();
	}

	void EliteBullFighter::OnIdle()
	{
		MonsterObject::OnIdle();
		Vector3 *listenerPosition = (static_cast<WalkableWorldControl*>(getWorld()))->getWalker()->getPosition();
		// Play one of the idle sounds (index 0 or 1)
		SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/mBull1.wav", getPosition(), listenerPosition);
	}

	void EliteBullFighter::OnPerformAttack(int attackType)
	{
		MonsterObject::OnPerformAttack(attackType);
		Vector3 *listenerPosition = (static_cast<WalkableWorldControl*>(getWorld()))->getWalker()->getPosition();
		// Play one of the attack sounds (index 2 or 3)
		SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/mBullAttack1.wav", getPosition(), listenerPosition);
	}

	void EliteBullFighter::OnDeathAnimationStart()
	{
		MonsterObject::OnDeathAnimationStart();
		Vector3 *listenerPosition = (static_cast<WalkableWorldControl*>(getWorld()))->getWalker()->getPosition();
		SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/mBullDie.wav", getPosition(), listenerPosition); // Death sound (index 4)
	}
}
