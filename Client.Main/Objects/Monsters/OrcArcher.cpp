#include "OrcArcher.h"

using namespace Client::Main::Content;
using namespace Client::Main::Objects::Player;
using namespace Client::Main::Core::Utilities;

namespace Client::Main::Objects::Monsters
{

	OrcArcher::OrcArcher()
	{
		setScale(1.2f);
		_rightHandWeapon = new WeaponObject();
		_rightHandWeapon->setLinkParentAnimation(false);
		_rightHandWeapon->setParentBoneLink(39);
		_leftHandWeapon = new WeaponObject();
		_leftHandWeapon->setLinkParentAnimation(false);
		_leftHandWeapon->setParentBoneLink(39);
		_leftHandWeapon->setItemLevel(3);
		getChildren()->Add(_rightHandWeapon);
		getChildren()->Add(_leftHandWeapon);
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *OrcArcher::Load()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(std::wstring::Format(L"Monster/Monster47.bmd")));
		auto item = ItemDatabase::GetItemDefinition(4, 3); // Battle Bow
		if (item != nullptr)
		{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
			_rightHandWeapon->setModel(await BMDLoader::getInstance()->Prepare(item->TexturePath));
		}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await MonsterObject::Load();
	}
}
