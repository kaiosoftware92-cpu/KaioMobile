#include "BerdyshGuard.h"

using namespace Client::Main::Content;
using namespace Client::Main::Core::Utilities;
using namespace Client::Main::Models;
using namespace Client::Main::Objects::Player;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::NPCS
{

	BerdyshGuard::BerdyshGuard()
	{
		_leftHandWeapon = new WeaponObject();
		_leftHandWeapon->setLinkParentAnimation(false);
		_leftHandWeapon->setParentBoneLink(33);
		getChildren()->Add(_leftHandWeapon);
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *BerdyshGuard::Load()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(L"Player/Player.bmd"));
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await SetBodyPartsAsync(L"Player/", L"HelmMale", L"ArmorMale", L"PantMale", L"GloveMale", L"BootMale", 10); // Plate Set
		auto item = ItemDatabase::GetItemDefinition(3, 7); // Berdysh
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		_leftHandWeapon->setModel(await BMDLoader::getInstance()->Prepare(item->TexturePath));
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await NPCObject::Load();
		setAnimationSpeed(25.0f);
		setCurrentAction(static_cast<int>(PlayerAction::PlayerStopSpear)); // Appropriate idle animation for spear
	}

	void BerdyshGuard::Update(GameTime *gameTime)
	{
		NPCObject::Update(gameTime);

		// Set appropriate animation based on movement state
		if (getIsMoving())
		{
			if (getCurrentAction() != static_cast<int>(PlayerAction::PlayerWalkSpear))
			{
				setCurrentAction(static_cast<int>(PlayerAction::PlayerWalkSpear));
			}
		}
		else
		{
			if (getCurrentAction() != static_cast<int>(PlayerAction::PlayerStopSpear))
			{
				setCurrentAction(static_cast<int>(PlayerAction::PlayerStopSpear));
			}
		}
	}

	void BerdyshGuard::HandleClick()
	{
	}
}
