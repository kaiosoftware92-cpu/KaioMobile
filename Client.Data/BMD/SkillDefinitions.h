#pragma once

//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "SkillBMD.h"
#include <string>
#include <unordered_map>

namespace Client::Data::BMD
{
	/// <summary>
	/// Static definitions for skills based on original MU client source code.
	/// Provides skill type and animation mappings that are not stored in BMD files.
	/// </summary>
	class SkillDefinitions final
	{
		/// <summary>
		/// Mapping of skill IDs to their types (AREA/TARGET/SELF).
		/// Based on SendRequestMagic vs SendRequestMagicContinue in original client.
		/// </summary>
	private:
		static readonly std::unordered_map<int, SkillType> SkillTypes = new()
		{
			{
			// ID 1-10: Wizard Skills
				1, SkillType::Target
			}
		   , // Poison
		   {
				2, SkillType::Target
		   }
		   , // Meteorite
		   {
				3, SkillType::Target
		   }
		   , // Lightning
		   {
				4, SkillType::Target
		   }
		   , // Fire Ball
		   {
				5, SkillType::Area
		   }
		   , // Flame
		   {
				6, SkillType::Area
		   }
		   , // Teleport
		   {
				7, SkillType::Target
		   }
		   , // Ice
		   {
				8, SkillType::Area
		   }
		   , // Twister
		   {
				9, SkillType::Area
		   }
		   , // Evil Spirit
		   {
				10, SkillType::Area
		   }
		   , // Hellfire

		   {
			// ID 11-25: Mixed Skills
				11, SkillType::Target
		   }
		   , // Power Wave
		   {
				12, SkillType::Area
		   }
		   , // Aqua Beam
		   {
				13, SkillType::Area
		   }
		   , // Cometfall
		   {
				14, SkillType::Area
		   }
		   , // Inferno
		   {
				15, SkillType::Self
		   }
		   , // Teleport Ally
		   {
				16, SkillType::Target
		   }
		   , // Soul Barrier
		   {
				17, SkillType::Target
		   }
		   , // Energy Ball
		   {
				18, SkillType::Self
		   }
		   , // Defense
		   {
				19, SkillType::Target
		   }
		   , // Falling Slash
		   {
				20, SkillType::Target
		   }
		   , // Lunge
		   {
				21, SkillType::Target
		   }
		   , // Uppercut
		   {
				22, SkillType::Target
		   }
		   , // Cyclone
		   {
				23, SkillType::Target
		   }
		   , // Slash
		   {
				24, SkillType::Target
		   }
		   , // Triple Shot
		   {
				26, SkillType::Target
		   }
		   , // Heal

		   {
			// ID 27-52: Elf/Summoner Skills
				27, SkillType::Self
		   }
		   , // Greater Defense
		   {
				28, SkillType::Self
		   }
		   , // Greater Damage
		   {
				30, SkillType::Self
		   }
		   , // Summon Goblin
		   {
				31, SkillType::Self
		   }
		   , // Summon Stone Golem
		   {
				32, SkillType::Self
		   }
		   , // Summon Assassin
		   {
				33, SkillType::Self
		   }
		   , // Summon Elite Yeti
		   {
				34, SkillType::Self
		   }
		   , // Summon Dark Knight
		   {
				35, SkillType::Self
		   }
		   , // Summon Bali
		   {
				36, SkillType::Self
		   }
		   , // Summon Soldier
		   {
				38, SkillType::Area
		   }
		   , // Decay
		   {
				39, SkillType::Area
		   }
		   , // Ice Storm
		   {
				40, SkillType::Target
		   }
		   , // Nova
		   {
				41, SkillType::Area
		   }
		   , // Twisting Slash
		   {
				42, SkillType::Area
		   }
		   , // Rageful Blow
		   {
				43, SkillType::Target
		   }
		   , // Death Stab
		   {
				44, SkillType::Target
		   }
		   , // Crescent Moon Slash
		   {
				45, SkillType::Target
		   }
		   , // Lance
		   {
				46, SkillType::Area
		   }
		   , // Starfall
		   {
				47, SkillType::Target
		   }
		   , // Impale
		   {
				48, SkillType::Self
		   }
		   , // Swell Life
		   {
				49, SkillType::Target
		   }
		   , // Fire Breath
		   {
				51, SkillType::Target
		   }
		   , // Ice Arrow
		   {
				52, SkillType::Target
		   }
		   , // Penetration

		   {
			// ID 55-79: Dark Lord/Mixed Skills

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
