#include "CrossbowGuard.h"

using namespace Client::Main::Content;
using namespace Client::Main::Core::Utilities;
using namespace Client::Main::Models;
using namespace Client::Main::Objects::Player;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::NPCS
{

	CrossbowGuard::CrossbowGuard()
	{
		_backWeapon = new WeaponObject();
		_backWeapon->setLinkParentAnimation(false);
		_backWeapon->setParentBoneLink(47);
		_leftHandWeapon = new WeaponObject();
		_leftHandWeapon->setLinkParentAnimation(false);
		_leftHandWeapon->setParentBoneLink(33);
		getChildren()->Add(_backWeapon);
		getChildren()->Add(_leftHandWeapon);
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *CrossbowGuard::Load()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(L"Player/Player.bmd"));
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await SetBodyPartsAsync(L"Player/", L"HelmMale", L"ArmorMale", L"PantMale", L"GloveMale", L"BootMale", 10); // Plate Set
		auto crossbowItem = ItemDatabase::GetItemDefinition(4, 10); // Light Crossbow
		auto boltItem = ItemDatabase::GetItemDefinition(4, 7); // Bolt
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		_leftHandWeapon->setModel(await BMDLoader::getInstance()->Prepare(crossbowItem->TexturePath));
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		_backWeapon->setModel(await BMDLoader::getInstance()->Prepare(boltItem->TexturePath));
		// Set bolt position and rotation on back, similar to weapon holster
		Vector3 tempVar(-10.0f, 8.0f, 0.0f);
		_backWeapon->setPosition(&tempVar); // Left side holster offset
		Vector3 tempVar2(MathHelper::ToRadians(80.0f), 0.0f, MathHelper::ToRadians(90.0f));
		_backWeapon->setAngle(&tempVar2); // Left side holster rotation
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await NPCObject::Load();
		setAnimationSpeed(25.0f);
		setCurrentAction(static_cast<int>(PlayerAction::PlayerStopCrossbow)); // Appropriate idle animation for crossbow
	}

	void CrossbowGuard::Update(GameTime *gameTime)
	{
		NPCObject::Update(gameTime);

		// Set appropriate animation based on movement state
		if (getIsMoving())
		{
			if (getCurrentAction() != static_cast<int>(PlayerAction::PlayerWalkCrossbow))
			{
				setCurrentAction(static_cast<int>(PlayerAction::PlayerWalkCrossbow));
			}
		}
		else
		{
			if (getCurrentAction() != static_cast<int>(PlayerAction::PlayerStopCrossbow))
			{
				setCurrentAction(static_cast<int>(PlayerAction::PlayerStopCrossbow));
			}
		}
	}

	void CrossbowGuard::HandleClick()
	{
	}
}
