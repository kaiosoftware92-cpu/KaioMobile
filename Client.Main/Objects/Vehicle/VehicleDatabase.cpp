//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "VehicleDatabase.h"
#include "VehicleDefinition.h"

IReadOnlyDictionary<int, VehicleDefinition*> *const VehicleDatabase::VehicleList = std::unordered_map<int, VehicleDefinition*>
{
	{
		0, new VehicleDefinition
		{
			Id = 0, Name = L"Dark Horse", TexturePath = L"DarkHorse.bmd", RiderHeightOffset = 0.0f, IdleActionIndex = 0, RunActionIndex = 2, SkillActionIndex = 6, ActionPlaySpeedOverrides = std::unordered_map<int, float>
			{
				{0, 0.3f},
				{2, 0.34f},
				{6, 0.34f}
			}
		}
	},
	{
		1, new VehicleDefinition {Id = 1, Name = L"Divine Horse", TexturePath = L"Divine_Horse.bmd", RiderHeightOffset = 0.0f, AnimationSpeedMultiplier = 1.0f}
	},
	{
		2, new VehicleDefinition {Id = 2, Name = L"Giant Dark Wizard 01", TexturePath = L"Giant_DarkWizard_01.bmd", RiderHeightOffset = 0.0f, AnimationSpeedMultiplier = 1.0f}
	},
	{
		3, new VehicleDefinition {Id = 3, Name = L"Giant Elf 01", TexturePath = L"Giant_Elf_01.bmd", RiderHeightOffset = 0.0f, AnimationSpeedMultiplier = 1.0f}
	},
	{
		4, new VehicleDefinition {Id = 4, Name = L"Giant Grow Lancer 01", TexturePath = L"Giant_GrowLancer_01.bmd", RiderHeightOffset = 0.0f, AnimationSpeedMultiplier = 1.0f}
	},
	{
		5, new VehicleDefinition {Id = 5, Name = L"Leviathan", TexturePath = L"Leviathan.bmd", RiderHeightOffset = 0.0f, AnimationSpeedMultiplier = 1.0f}
	},
	{
		6, new VehicleDefinition {Id = 6, Name = L"Leviathan rare", TexturePath = L"Leviathan_rare.bmd", RiderHeightOffset = 0.0f, AnimationSpeedMultiplier = 1.0f}
	},
	{
		7, new VehicleDefinition
		{
			Id = 7, Name = L"Rider 01", TexturePath = L"Rider01.bmd", RiderHeightOffset = 0.0f, IdleActionIndex = 0, RunActionIndex = 2, SkillActionIndex = 6, ActionPlaySpeedOverrides = std::unordered_map<int, float>
			{
				{0, 0.34f},
				{1, 0.34f},
				{2, 0.34f},
				{3, 0.34f},
				{4, 0.34f},
				{5, 0.34f},
				{6, 0.34f},
				{7, 0.34f}
			}
		}
	},
	{
		8, new VehicleDefinition
		{
			Id = 8, Name = L"Rider 02", TexturePath = L"Rider02.bmd", RiderHeightOffset = 0.0f, IdleActionIndex = 0, RunActionIndex = 2, SkillActionIndex = 6, ActionPlaySpeedOverrides = std::unordered_map<int, float>
			{
				{0, 0.34f},
				{1, 0.34f},
				{2, 0.34f},
				{3, 0.34f},
				{4, 0.34f},
				{5, 0.34f},
				{6, 0.34f},
				{7, 0.34f}
			}
		}
	},
	{
		9, new VehicleDefinition {Id = 9, Name = L"Ur", TexturePath = L"Ur.bmd", RiderHeightOffset = 0.0f, AnimationSpeedMultiplier = 1.0f}
	},
	{
		10, new VehicleDefinition {Id = 10, Name = L"Ur Up", TexturePath = L"UrUp.bmd", RiderHeightOffset = 0.0f, AnimationSpeedMultiplier = 1.0f}
	},
	{
		11, new VehicleDefinition
		{
			Id = 11, Name = L"Fenril Black", TexturePath = L"fenril_black.bmd", RiderHeightOffset = 0.0f, IdleActionIndex = 0, RunActionIndex = 2, SkillActionIndex = 4, ActionPlaySpeedOverrides = std::unordered_map<int, float>
			{
				{0, 0.4f},
				{1, 1.0f},
				{2, 0.6f},
				{3, 0.4f},
				{4, 0.4f},
				{5, 0.4f}
			}
		}
	},
	{
		12, new VehicleDefinition
		{
			Id = 12, Name = L"Fenril Blue", TexturePath = L"fenril_blue.bmd", RiderHeightOffset = 0.0f, IdleActionIndex = 0, RunActionIndex = 2, SkillActionIndex = 4, ActionPlaySpeedOverrides = std::unordered_map<int, float>
			{
				{0, 0.4f},
				{1, 1.0f},
				{2, 0.6f},
				{3, 0.4f},
				{4, 0.4f},
				{5, 0.4f}
			}
		}
	},
	{
		13, new VehicleDefinition
		{
			Id = 13, Name = L"Fenril Gold", TexturePath = L"fenril_gold.bmd", RiderHeightOffset = 0.0f, IdleActionIndex = 0, RunActionIndex = 2, SkillActionIndex = 4, ActionPlaySpeedOverrides = std::unordered_map<int, float>
			{
				{0, 0.4f},
				{1, 1.0f},
				{2, 0.6f},
				{3, 0.4f},
				{4, 0.4f},
				{5, 0.4f}
			}
		}
	},
	{
		14, new VehicleDefinition
		{
			Id = 14, Name = L"Fenril Red", TexturePath = L"fenril_red.bmd", RiderHeightOffset = 0.0f, IdleActionIndex = 0, RunActionIndex = 2, SkillActionIndex = 4, ActionPlaySpeedOverrides = std::unordered_map<int, float>
			{
				{0, 0.4f},
				{1, 1.0f},
				{2, 0.6f},
				{3, 0.4f},
				{4, 0.4f},
				{5, 0.4f}
			}
		}
	},
	{
		15, new VehicleDefinition
		{
			Id = 15, Name = L"Fenrir Black", TexturePath = L"fenrir_black.bmd", RiderHeightOffset = 0.0f, IdleActionIndex = 0, RunActionIndex = 2, SkillActionIndex = 4, ActionPlaySpeedOverrides = std::unordered_map<int, float>
			{
				{0, 0.4f},
				{1, 1.0f},
				{2, 0.6f},
				{3, 0.4f},
				{4, 0.4f},
				{5, 0.4f}
			}
		}
	},
	{
		16, new VehicleDefinition
		{
			Id = 16, Name = L"Fenrir Blue", TexturePath = L"fenrir_blue.bmd", RiderHeightOffset = 0.0f, IdleActionIndex = 0, RunActionIndex = 2, SkillActionIndex = 4, ActionPlaySpeedOverrides = std::unordered_map<int, float>
			{
				{0, 0.4f},
				{1, 1.0f},
				{2, 0.6f},
				{3, 0.4f},
				{4, 0.4f},
				{5, 0.4f}
			}
		}
	},
	{

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
