//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "NPCObject.h"
#include "../Core/Utilities/NpcInfoAttribute.h"
#include "../MuGame.h"
#include "Client.Main.Objects.ModelObject.h"

using namespace Client::Main::Objects::Player;
using namespace Client::Main::Objects::Wings;
using namespace Client::Main::Controls;
using namespace Microsoft::Extensions::Logging;
using namespace Client::Main::Content;
using namespace Microsoft::Xna::Framework;
using namespace Client::Main::Models;

namespace Client::Main::Objects
{

	bool NPCObject::getCanRepair() const
	{
		return false;
	}

	std::wstring NPCObject::getDisplayName() const
	{
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
		auto attrs = GetType()->GetCustomAttributes(typeof(NpcInfoAttribute), inherit: false);
		for (auto a : attrs)
		{
			NpcInfoAttribute *attr = dynamic_cast<NpcInfoAttribute*>(a);
			if (attr != nullptr)
			{
				return attr->getDisplayName();
			}
		}
		return WalkerObject::getDisplayName();
	}

	PlayerMaskHelmObject *NPCObject::getHelmMask() const
	{
		return HelmMask;
	}

	void NPCObject::setHelmMask(PlayerMaskHelmObject *value)
	{
		HelmMask = value;
	}

	PlayerHelmObject *NPCObject::getHelm() const
	{
		return Helm;
	}

	void NPCObject::setHelm(PlayerHelmObject *value)
	{
		Helm = value;
	}

	PlayerArmorObject *NPCObject::getArmor() const
	{
		return Armor;
	}

	void NPCObject::setArmor(PlayerArmorObject *value)
	{
		Armor = value;
	}

	PlayerPantObject *NPCObject::getPants() const
	{
		return Pants;
	}

	void NPCObject::setPants(PlayerPantObject *value)
	{
		Pants = value;
	}

	PlayerGloveObject *NPCObject::getGloves() const
	{
		return Gloves;
	}

	void NPCObject::setGloves(PlayerGloveObject *value)
	{
		Gloves = value;
	}

	PlayerBootObject *NPCObject::getBoots() const
	{
		return Boots;
	}

	void NPCObject::setBoots(PlayerBootObject *value)
	{
		Boots = value;
	}

	WeaponObject *NPCObject::getWeapon1() const
	{
		return Weapon1;
	}

	void NPCObject::setWeapon1(WeaponObject *value)
	{
		Weapon1 = value;
	}

	WeaponObject *NPCObject::getWeapon2() const
	{
		return Weapon2;
	}

	void NPCObject::setWeapon2(WeaponObject *value)
	{
		Weapon2 = value;
	}

	WingObject *NPCObject::getWings() const
	{
		return Wings;
	}

	void NPCObject::setWings(WingObject *value)
	{
		Wings = value;
	}

	NPCObject::NPCObject()
	{
		_logger = getAppLoggerFactory() == nullptr ? nullptr : getAppLoggerFactory()->CreateLogger(GetType());
		setInteractive(true);
		setAnimationSpeed(6.0f);

		// Initialize body part objects and link their animations to this parent object
		PlayerMaskHelmObject tempVar();
		setHelmMask(&tempVar);
		getHelmMask()->setLinkParentAnimation(true);
		getHelmMask()->setHidden(true);
		PlayerHelmObject tempVar2();
		setHelm(&tempVar2);
		getHelm()->setLinkParentAnimation(true);
		PlayerArmorObject tempVar3();
		setArmor(&tempVar3);
		getArmor()->setLinkParentAnimation(true);
		PlayerPantObject tempVar4();
		setPants(&tempVar4);
		getPants()->setLinkParentAnimation(true);
		PlayerGloveObject tempVar5();
		setGloves(&tempVar5);
		getGloves()->setLinkParentAnimation(true);
		PlayerBootObject tempVar6();
		setBoots(&tempVar6);
		getBoots()->setLinkParentAnimation(true);
		setWeapon1(new WeaponObject { });
		setWeapon2(new WeaponObject { });
		WingObject tempVar7();
		setWings(&tempVar7);
		getWings()->setLinkParentAnimation(true);
		getWings()->setHidden(true);

		getChildren()->Add(getHelmMask());
		getChildren()->Add(getHelm());
		getChildren()->Add(getArmor());
		getChildren()->Add(getPants());
		getChildren()->Add(getGloves());
		getChildren()->Add(getBoots());
		getChildren()->Add(getWeapon1());
		getChildren()->Add(getWeapon2());
		getChildren()->Add(getWings());
	}

	void NPCObject::OnClick()
	{
		WalkerObject::OnClick();
		// Prevent world click-to-move from triggering on NPC clicks
		MuGame::getInstance() == nullptr ? nullptr : (MuGame::getInstance()->getActiveScene() == nullptr ? nullptr : MuGame::getInstance()->getActiveScene()->SetMouseInputConsumed());

		// Debounce clicks - prevent spam
		auto now = DateTime::UtcNow;
		auto timeSinceLastClick = (now - _lastClickTime).TotalSeconds;

		if (timeSinceLastClick < CLICK_COOLDOWN_SECONDS)
		{
			_logger == nullptr ? nullptr : _logger->LogDebug(L"NPC click ignored - cooldown active ({TimeRemaining:F2}s remaining)", CLICK_COOLDOWN_SECONDS - timeSinceLastClick);
			return;
		}

		_lastClickTime = now;

		// Track the NPC type for repair mode detection

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
