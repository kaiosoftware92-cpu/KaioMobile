#pragma once

//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include <string>
#include <unordered_set>
#include <vector>

namespace Client::Main::Controls::UI::Game::Inventory
{
	class ItemDefinition
	{
	private:
		int Id = 0;
		std::wstring Name;
		int Width = 0;
		int Height = 0;
		std::wstring TexturePath;
		int DamageMin = 0;
		int DamageMax = 0;
		int MagicPower = 0;
		int AttackSpeed = 0;
		int Defense = 0;
		int DefenseRate = 0;
		int BaseDurability = 0;
		int MagicDurability = 0;
		int WalkSpeed = 0;
		int RequiredStrength = 0;
		int RequiredDexterity = 0;
		int RequiredEnergy = 0;
		int RequiredLevel = 0;
		bool TwoHanded = false;
		int Group = 0;
		bool IsExpensive = false;
		bool CanSellToNpc = false;
		int Money = 0;
		int ItemValue = 0;
		int DropLevel = 0;
		std::vector<std::wstring> AllowedClasses = std::vector<std::wstring>();

		static readonly std::unordered_set<int> s_upgradeJewelIds = new()
		{
			13, 14, 16
		}
	public:
		int getId() const;
		void setId(int value);
		std::wstring getName() const;
		void setName(const std::wstring &value);
		int getWidth() const;
		void setWidth(int value);
		int getHeight() const;
		void setHeight(int value);
		std::wstring getTexturePath() const;
		void setTexturePath(const std::wstring &value);

		// Additional stats loaded from items.json for richer tooltips
		int getDamageMin() const;
		void setDamageMin(int value);
		int getDamageMax() const;
		void setDamageMax(int value);
		int getMagicPower() const;
		void setMagicPower(int value);
		int getAttackSpeed() const;
		void setAttackSpeed(int value);
		int getDefense() const;
		void setDefense(int value);
		int getDefenseRate() const;
		void setDefenseRate(int value);
		int getBaseDurability() const;
		void setBaseDurability(int value);
		int getMagicDurability() const;
		void setMagicDurability(int value);
		int getWalkSpeed() const;
		void setWalkSpeed(int value);
		int getRequiredStrength() const;
		void setRequiredStrength(int value);
		int getRequiredDexterity() const;
		void setRequiredDexterity(int value);
		int getRequiredEnergy() const;
		void setRequiredEnergy(int value);
		int getRequiredLevel() const;
		void setRequiredLevel(int value);
		bool getTwoHanded() const;
		void setTwoHanded(bool value);
		int getGroup() const;
		void setGroup(int value);
		bool getIsExpensive() const;
		void setIsExpensive(bool value);
		bool getCanSellToNpc() const;
		void setCanSellToNpc(bool value);
		int getMoney() const;

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
