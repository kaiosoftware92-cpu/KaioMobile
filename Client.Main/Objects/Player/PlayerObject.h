#pragma once

//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "../WalkerObject.h"
#include "../../Models/Direction.h"
#include "PlayerEquipment.h"
#include <string>
#include <unordered_set>
#include <vector>
#include <deque>
#include <cmath>
#include <limits>
#include <stdexcept>
#include <optional>
#include <mutex>
#include "stringhelper.h"
#include "tangible_event.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Objects::Player { class PlayerMaskHelmObject; }
namespace Client::Main::Objects::Player { class PlayerHelmObject; }
namespace Client::Main::Objects::Player { class PlayerArmorObject; }
namespace Client::Main::Objects::Player { class PlayerPantObject; }
namespace Client::Main::Objects::Player { class PlayerGloveObject; }
namespace Client::Main::Objects::Player { class PlayerBootObject; }
namespace Client::Main::Objects::Player { class WeaponObject; }
class VehicleObject;
namespace Client::Main::Objects::Player { class PlayerEquipment; }
class AppearanceConfig;
namespace Client::Main::Objects { class MonsterObject; }
namespace Client::Main::Objects { class NPCObject; }
namespace Client::Main::Objects { class ModelObject; }

using namespace Client::Main::Content;
using namespace Client::Main::Controls;
using namespace Client::Main::Data;
using namespace Client::Main::Models;

using namespace Client::Main::Objects;
using namespace Client::Main::Objects::Wings;
using namespace Microsoft::Extensions::Logging;
using namespace Microsoft::Xna::Framework;
using namespace MUnique::OpenMU::Network::Packets; // CharacterClassNumber enum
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
	/// <summary>High-level movement states.</summary>
	enum class MovementMode
	{
		Walk,
		Fly,
		Swim
	};

	class PlayerObject : public WalkerObject
	{
	private:
		PlayerMaskHelmObject *HelmMask;
		PlayerHelmObject *Helm;
		PlayerArmorObject *Armor;
		PlayerPantObject *Pants;
		PlayerGloveObject *Gloves;
		PlayerBootObject *Boots;
		WeaponObject *Weapon1;
		WeaponObject *Weapon2;
		WingObject *EquippedWings;
		VehicleObject *Vehicle;
		bool IsResting = false;
		bool IsSitting = false;
		std::optional<Vector2*> RestPlaceTarget;
		std::optional<Vector2*> SitPlaceTarget;
		std::wstring Name = L"Character";
		PlayerEquipment *Equipment = new PlayerEquipment();
		AppearanceData Appearance;
		PlayerAction SelectedAttackAction = PlayerAction::PlayerAttackDeathstab;

	public:
		virtual ~PlayerObject()
		{
			delete _characterClass;
			delete _characterService;
			delete _networkManager;
		}

	protected:
		bool getRequiresPerFrameAnimation() const override;
	private:
		CharacterClassNumber *_characterClass;
		// Cached gender flag – avoids evaluating gender every frame
		bool _isFemale = false;

	public:
		PlayerMaskHelmObject *getHelmMask() const;
		void setHelmMask(PlayerMaskHelmObject *value);
		PlayerHelmObject *getHelm() const;
		void setHelm(PlayerHelmObject *value);
		PlayerArmorObject *getArmor() const;
		void setArmor(PlayerArmorObject *value);
		PlayerPantObject *getPants() const;
		void setPants(PlayerPantObject *value);
		PlayerGloveObject *getGloves() const;
		void setGloves(PlayerGloveObject *value);
		PlayerBootObject *getBoots() const;
		void setBoots(PlayerBootObject *value);
		WeaponObject *getWeapon1() const;
		void setWeapon1(WeaponObject *value);
		WeaponObject *getWeapon2() const;
		void setWeapon2(WeaponObject *value);
		WingObject *getEquippedWings() const;
		void setEquippedWings(WingObject *value);


//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
