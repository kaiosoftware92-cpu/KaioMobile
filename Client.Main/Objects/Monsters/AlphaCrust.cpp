#include "AlphaCrust.h"

using namespace Client::Main::Content;
using namespace Client::Main::Objects::Player;
using namespace Client::Main::Core::Utilities;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Monsters
{

	AlphaCrust::AlphaCrust()
	{
		setScale(1.3f);
		setBlendMesh(1);
		setBlendMeshLight(1.0f);

		// Enable simple color mode for cool blue-cyan tint (corresponding to BITMAP_ROBE + 5)
		setEnableCustomShader(true);
		setSimpleColorMode(true);
		Microsoft::Xna::Framework::Vector3 tempVar(1.0f, 1.4f, 1.6f);
		setGlowColor(&tempVar); // Cool blue-cyan tint (brighter)
		setGlowIntensity(8.0f); // Test with brighter GlowColor
		_rightHandWeapon = new WeaponObject();
		_rightHandWeapon->setLinkParentAnimation(false);
		_rightHandWeapon->setParentBoneLink(36);
		_rightHandWeapon->setItemLevel(9);
		_leftHandWeapon = new WeaponObject();
		_leftHandWeapon->setLinkParentAnimation(false);
		_leftHandWeapon->setParentBoneLink(45);
		_leftHandWeapon->setItemLevel(9);
		getChildren()->Add(_rightHandWeapon);
		getChildren()->Add(_leftHandWeapon);
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *AlphaCrust::Load()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(std::wstring::Format(L"Monster/Monster53.bmd"))); // TODO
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
	}
}
