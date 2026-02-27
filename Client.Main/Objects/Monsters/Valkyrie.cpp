#include "Valkyrie.h"

using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Controls;
using namespace Client::Main::Models;
using namespace Client::Main::Objects::Player;
using namespace Client::Main::Core::Utilities;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Monsters
{

	Valkyrie::Valkyrie()
	{
		setRenderShadow(true);
		setScale(1.1f); // Set according to C++ Setting_Monster
		setBlendMesh(0);
		setBlendMeshLight(1.0f);
		_rightHandWeapon = new WeaponObject();
		_rightHandWeapon->setLinkParentAnimation(false);
		_rightHandWeapon->setParentBoneLink(30);
		getChildren()->Add(_rightHandWeapon);
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *Valkyrie::Load()
	{
		// Model Loading Type: 35 -> File Number: 35 + 1 = 36
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(std::wstring::Format(L"Monster/Monster36.bmd")));
		auto weapon = ItemDatabase::GetItemDefinition(4, 13); // Bluewing Crossbow
		if (weapon != nullptr)
		{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
			_rightHandWeapon->setModel(await BMDLoader::getInstance()->Prepare(weapon->TexturePath));
		}
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await MonsterObject::Load();
		// No specific PlaySpeed adjustments mentioned
		// C++: Models[MODEL_MONSTER01+Type].BoneHead = 19;
	}

	void Valkyrie::OnIdle()
	{
		MonsterObject::OnIdle();
		Vector3 *listenerPosition = (static_cast<WalkableWorldControl*>(getWorld()))->getWalker()->getPosition();
		SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/mValkyrie1.wav", getPosition(), listenerPosition);
	}

	void Valkyrie::OnPerformAttack(int attackType)
	{
		MonsterObject::OnPerformAttack(attackType);
		Vector3 *listenerPosition = (static_cast<WalkableWorldControl*>(getWorld()))->getWalker()->getPosition();
		SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/mValkyrieAttack1.wav", getPosition(), listenerPosition); // Index 2 -> Sound 136
	}

	void Valkyrie::OnDeathAnimationStart()
	{
		MonsterObject::OnDeathAnimationStart();
		Vector3 *listenerPosition = (static_cast<WalkableWorldControl*>(getWorld()))->getWalker()->getPosition();
		SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/mValkyrieDie.wav", getPosition(), listenerPosition);
	}
}
