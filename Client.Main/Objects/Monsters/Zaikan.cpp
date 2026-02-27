#include "Zaikan.h"

using namespace Client::Main::Content;
using namespace Client::Main::Objects::Player;
using namespace Client::Main::Core::Utilities;

namespace Client::Main::Objects::Monsters
{

	Zaikan::Zaikan()
	{
		setScale(2.1f);
		setBlendMesh(-2); // Makes the entire monster semi-transparent like in original
		setBlendMeshLight(1.0f);
		setType(1); // SubType equivalent
		_rightHandWeapon = new WeaponObject();
		_rightHandWeapon->setLinkParentAnimation(false);
		_rightHandWeapon->setParentBoneLink(43);
		getChildren()->Add(_rightHandWeapon);
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *Zaikan::Load()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(std::wstring::Format(L"Monster/Monster43.bmd")));
		auto weapon = ItemDatabase::GetItemDefinition(5, 8); // Staff of Destruction
		if (weapon != nullptr)
		{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
			_rightHandWeapon->setModel(await BMDLoader::getInstance()->Prepare(weapon->TexturePath));
		}
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await MonsterObject::Load();
		//TODO Zaikan uses tantalos model with some different blending options
	}
}
