#include "Tantalos.h"

using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Controls;
using namespace Client::Main::Objects::Player;
using namespace Client::Main::Core::Utilities;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Monsters
{

	Tantalos::Tantalos()
	{
		setScale(1.8f);
		setBlendMesh(2); // Normal blending, not full transparency like Zaikan
		setBlendMeshLight(1.0f);
		_rightHandWeapon = new WeaponObject();
		_rightHandWeapon->setLinkParentAnimation(false);
		_rightHandWeapon->setParentBoneLink(43);
		getChildren()->Add(_rightHandWeapon);
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *Tantalos::Load()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(std::wstring::Format(L"Monster/Monster43.bmd")));
		auto weapon = ItemDatabase::GetItemDefinition(0, 16); // Sword of Destruction
		if (weapon != nullptr)
		{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
			_rightHandWeapon->setModel(await BMDLoader::getInstance()->Prepare(weapon->TexturePath));
		}
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await MonsterObject::Load();
		// C++: Models[MODEL_MONSTER01+Type].BoneHead = 20;
	}

	void Tantalos::OnIdle()
	{
		MonsterObject::OnIdle();
		Vector3 *listenerPosition = (static_cast<WalkableWorldControl*>(getWorld()))->getWalker()->getPosition();
		SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/jaikan1.wav", getPosition(), listenerPosition); // Sound 145
		// Consider adding logic for Sound 146 (jaikan2.wav) if desired
	}

	void Tantalos::OnPerformAttack(int attackType)
	{
		MonsterObject::OnPerformAttack(attackType);
		Vector3 *listenerPosition = (static_cast<WalkableWorldControl*>(getWorld()))->getWalker()->getPosition();
		if (attackType == 1)
		{
			SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/jaikan_attack1.wav", getPosition(), listenerPosition); // Sound 147
		}
		else
		{
			SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/jaikan_attack2.wav", getPosition(), listenerPosition); // Sound 148
		}
	}

	void Tantalos::OnDeathAnimationStart()
	{
		MonsterObject::OnDeathAnimationStart();
		Vector3 *listenerPosition = (static_cast<WalkableWorldControl*>(getWorld()))->getWalker()->getPosition();
		SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/jaikan_die.wav", getPosition(), listenerPosition); // Sound 149
	}
}
