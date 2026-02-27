//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "PlayerObject.h"
#include "PlayerMaskHelmObject.h"
#include "PlayerHelmObject.h"
#include "PlayerArmorObject.h"
#include "PlayerPantObject.h"
#include "PlayerGloveObject.h"
#include "PlayerBootObject.h"
#include "WeaponObject.h"
#include "../Vehicle/VehicleObject.h"
#include "../../Controllers/SoundController.h"
#include "../../MuGame.h"
#include "../../Core/Utilities/AppearanceConfig.h"
#include "../../Constants.h"
#include "../MonsterObject.h"
#include "../NPCObject.h"
#include "../Client.Main.Objects.ModelObject.h"
#include "HelmModelRules.h"

using namespace Client::Main::Content;
using namespace Client::Main::Controls;
using namespace Client::Main::Data;
using namespace Client::Main::Models;
using namespace Client::Main::Objects;
using namespace Client::Main::Objects::Wings;
using namespace Microsoft::Extensions::Logging;
using namespace Microsoft::Xna::Framework;
using namespace MUnique::OpenMU::Network::Packets;
using namespace Client::Main::Core::Utilities;
using namespace Client::Main::Networking::Services;
using namespace Client::Main::Networking;
using namespace Client::Data::ATT;
using namespace Client::Data::BMD;
using namespace Microsoft::Xna::Framework::Graphics;
using namespace Client::Main::Controllers;
using namespace Client::Main::Graphics;
using namespace Client::Main::Helpers;
using namespace Client::Main::Objects::Vehicle;
using namespace Client::Main::Controls::UI::Game::Inventory;
using namespace Client::Main::Scenes;
using GameDirection = Client::Main::Models::Direction;

namespace Client::Main::Objects::Player
{

	bool PlayerObject::getRequiresPerFrameAnimation() const
	{
		return getIsMainWalker();
	}

	PlayerMaskHelmObject *PlayerObject::getHelmMask() const
	{
		return HelmMask;
	}

	void PlayerObject::setHelmMask(PlayerMaskHelmObject *value)
	{
		HelmMask = value;
	}

	PlayerHelmObject *PlayerObject::getHelm() const
	{
		return Helm;
	}

	void PlayerObject::setHelm(PlayerHelmObject *value)
	{
		Helm = value;
	}

	PlayerArmorObject *PlayerObject::getArmor() const
	{
		return Armor;
	}

	void PlayerObject::setArmor(PlayerArmorObject *value)
	{
		Armor = value;
	}

	PlayerPantObject *PlayerObject::getPants() const
	{
		return Pants;
	}

	void PlayerObject::setPants(PlayerPantObject *value)
	{
		Pants = value;
	}

	PlayerGloveObject *PlayerObject::getGloves() const
	{
		return Gloves;
	}

	void PlayerObject::setGloves(PlayerGloveObject *value)
	{
		Gloves = value;
	}

	PlayerBootObject *PlayerObject::getBoots() const
	{
		return Boots;
	}

	void PlayerObject::setBoots(PlayerBootObject *value)
	{
		Boots = value;
	}

	WeaponObject *PlayerObject::getWeapon1() const
	{
		return Weapon1;
	}

	void PlayerObject::setWeapon1(WeaponObject *value)
	{
		Weapon1 = value;
	}

	WeaponObject *PlayerObject::getWeapon2() const
	{
		return Weapon2;
	}

	void PlayerObject::setWeapon2(WeaponObject *value)
	{
		Weapon2 = value;
	}

	WingObject *PlayerObject::getEquippedWings() const
	{
		return EquippedWings;
	}

	void PlayerObject::setEquippedWings(WingObject *value)
	{
		EquippedWings = value;
	}

	VehicleObject *PlayerObject::getVehicle() const
	{
		return Vehicle;
	}

	void PlayerObject::setVehicle(VehicleObject *value)
	{
		Vehicle = value;
	}

const std::vector<Vector3*> PlayerObject::WeaponHolsterOffsets =
{
	new Vector3(-20.0f, 8.0f, 50.0f),
	new Vector3(20.0f, 8.0f, 50.0f)
};
const std::vector<Vector3*> PlayerObject::WeaponHolsterRotationDegrees =
{
	new Vector3(60.0f, 0.0f, 90.0f),
	new Vector3(60.0f, 0.0f, -90.0f)
};

	bool PlayerObject::getIsResting() const
	{
		return IsResting;
	}

	void PlayerObject::setIsResting(bool value)
	{
		IsResting = value;
	}

	bool PlayerObject::getIsSitting() const
	{
		return IsSitting;
	}

	void PlayerObject::setIsSitting(bool value)
	{
		IsSitting = value;
	}

	std::optional<Vector2*> PlayerObject::getRestPlaceTarget() const
	{
		return RestPlaceTarget;
	}

	void PlayerObject::setRestPlaceTarget(const std::optional<Vector2*> &value)
	{
		RestPlaceTarget = value;
	}

	std::optional<Vector2*> PlayerObject::getSitPlaceTarget() const
	{
		return SitPlaceTarget;
	}

	void PlayerObject::setSitPlaceTarget(const std::optional<Vector2*> &value)
	{
		SitPlaceTarget = value;
	}

	std::wstring PlayerObject::getName() const
	{
		return Name;
	}

	void PlayerObject::setName(const std::wstring &value)
	{
		Name = value;
	}

	std::wstring PlayerObject::getDisplayName() const
	{
		return getName();
	}

	PlayerEquipment *PlayerObject::getEquipment() const
	{
		return Equipment;
	}

	AppearanceData PlayerObject::getAppearance() const
	{

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
