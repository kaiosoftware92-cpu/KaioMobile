#pragma once

#include "WalkerObject.h"
#include <string>
#include <vector>
#include "stringhelper.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Objects { class ModelObject; }

using namespace Client::Main::Objects::Player;
using namespace Client::Main::Objects::Wings;
using namespace Client::Main::Controls;
using namespace Microsoft::Extensions::Logging;
using namespace Client::Main::Content;
using namespace Microsoft::Xna::Framework;
using namespace Client::Main::Models;

namespace Client::Main::Objects
{
	class NPCObject : public WalkerObject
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
		WingObject *Wings;

	protected:
		ILogger *_logger;
	private:
		DateTime _lastClickTime = DateTime::MinValue;
		static constexpr double CLICK_COOLDOWN_SECONDS = 0.5; // Global debounce for all NPCs

		/// <summary>
		/// Indicates whether this NPC can repair items. Override in derived classes for NPCs that offer repair services.
		/// </summary>
	public:
		virtual ~NPCObject()
		{
			delete _logger;
		}

		virtual bool getCanRepair() const;

		/// <summary>
		/// Gets the NPC's display name defined by <see cref="NpcInfoAttribute"/>.
		/// </summary>
		std::wstring getDisplayName() const override;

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
		WingObject *getWings() const;
		void setWings(WingObject *value);

		NPCObject();

		void OnClick() override;

		void ExecuteInteraction();

	private:
		bool TryQueueInteraction();
	protected:
		virtual void HandleClick() = 0;


		/// <summary>
		/// Loads the models for all body parts based on a specified path prefix, part prefixes, and a file suffix.
		/// Example: ("Npc/", "FemaleHead", "FemaleUpper", ..., 2) -> "Data/Npc/FemaleHead02.bmd"
		/// </summary>
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: protected async Task SetBodyPartsAsync(string pathPrefix, string helmPrefix, string armorPrefix, string pantPrefix, string glovePrefix, string bootPrefix, int skinIndex)
		Task *SetBodyPartsAsync(const std::wstring &pathPrefix, const std::wstring &helmPrefix, const std::wstring &armorPrefix, const std::wstring &pantPrefix, const std::wstring &glovePrefix, const std::wstring &bootPrefix, int skinIndex);

	private:
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: private async Task LoadPartAsync(ModelObject part, string modelPath)
		Task *LoadPartAsync(ModelObject *part, const std::wstring &modelPath);

	public:
		void Update(GameTime *gameTime) override;
	};
}
