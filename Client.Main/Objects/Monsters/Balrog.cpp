#include "Balrog.h"

using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Controls;
using namespace Client::Main::Models;
using namespace Client::Main::Objects::Player;
using namespace Client::Main::Core::Utilities;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Monsters
{

	Balrog::Balrog()
	{
		setRenderShadow(true);
		setScale(1.6f); // Set according to C++ Setting_Monster
		_rightHandWeapon = new WeaponObject();
		_rightHandWeapon->setLinkParentAnimation(false);
		_rightHandWeapon->setParentBoneLink(17);
		getChildren()->Add(_rightHandWeapon);
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *Balrog::Load()
	{
		// Model Loading Type: 27 -> File Number: 27 + 1 = 28
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(std::wstring::Format(L"Monster/Monster28.bmd")));
		auto item = ItemDatabase::GetItemDefinition(3, 9); // Bill of Balrog
		if (item != nullptr)
		{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
			_rightHandWeapon->setModel(await BMDLoader::getInstance()->Prepare(item->TexturePath));
		}
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await MonsterObject::Load();
		// C++: Models[MODEL_MONSTER01+Type].BoneHead = 6;
		// C++: Models[MODEL_MONSTER01+Type].StreamMesh = 1; // May need special handling for streaming meshes if applicable
	}

	void Balrog::OnIdle()
	{
		MonsterObject::OnIdle();
		Vector3 *listenerPosition = (static_cast<WalkableWorldControl*>(getWorld()))->getWalker()->getPosition();
		SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/mBalrog1.wav", getPosition(), listenerPosition);
		// SoundController.Instance.PlayBufferWithAttenuation("Sound/mBalrog2.wav", Position, listenerPosition);
	}

	void Balrog::OnPerformAttack(int attackType)
	{
		MonsterObject::OnPerformAttack(attackType);
		Vector3 *listenerPosition = (static_cast<WalkableWorldControl*>(getWorld()))->getWalker()->getPosition();
		SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/mWizardAttack2.wav", getPosition(), listenerPosition);
		// SoundController.Instance.PlayBufferWithAttenuation("Sound/mGorgonAttack2.wav", Position, listenerPosition);
	}

	void Balrog::OnDeathAnimationStart()
	{
		MonsterObject::OnDeathAnimationStart();
		Vector3 *listenerPosition = (static_cast<WalkableWorldControl*>(getWorld()))->getWalker()->getPosition();
		SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/mBalrogDie.wav", getPosition(), listenerPosition); // Index 4 -> Sound 112
	}
}
