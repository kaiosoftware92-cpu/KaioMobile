#pragma once

#include <string>
#include <unordered_map>
#include <optional>
#include "stringhelper.h"
#include "tangible_filesystem.h"

#nullable enable
using namespace Client::Data::BMD;
using namespace Microsoft::Extensions::Logging;

namespace Client::Main::Core::Utilities
{
	/// <summary>
	/// Static database for skill definitions loaded from skill_eng.bmd.
	/// </summary>
	class SkillDatabase final
	{
	private:
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private static readonly System.Nullable<ILogger> _logger = MuGame.AppLoggerFactory == null ? null : MuGame.AppLoggerFactory.CreateLogger("SkillDatabase");
		static std::optional<ILogger*> _logger;

		/// <summary>Lookup cache: SkillId → skill definition.</summary>
		static std::unordered_map<int, SkillBMD*> _skillDefinitions;

	public:
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public static async Task Initialize()
		static Task *Initialize();

		/// <summary>
		/// Loads skill_eng.bmd from an embedded resource and builds the definition table.
		/// </summary>
	private:
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: private static async Task<Dictionary<int, SkillBMD>> InitializeSkillData()
		static Task<std::unordered_map<int, SkillBMD*>> *InitializeSkillData();

//		#region Public API ------------------------------------------------------

		/// <summary>
		/// Gets skill definition by skill ID.
		/// </summary>
	public:
//C# TO C++ CONVERTER WARNING: Nullable reference types have no equivalent in C++:
//ORIGINAL LINE: public static SkillBMD? GetSkillDefinition(int skillId)
		static SkillBMD *GetSkillDefinition(int skillId);

		/// <summary>
		/// Gets skill name by skill ID.
		/// </summary>
		static std::wstring GetSkillName(int skillId);

		/// <summary>
		/// Gets skill type (AREA/TARGET/SELF) by skill ID.
		/// </summary>
		static SkillType GetSkillType(int skillId);

		/// <summary>
		/// Gets animation ID for skill by skill ID.
		/// Returns -1 if no specific animation.
		/// </summary>
		static int GetSkillAnimation(int skillId);

		/// <summary>
		/// Checks if skill is area type.
		/// </summary>
		static bool IsAreaSkill(int skillId);

		/// <summary>
		/// Checks if skill is target type.
		/// </summary>
		static bool IsTargetSkill(int skillId);

		/// <summary>
		/// Checks if skill is self-cast type.
		/// </summary>
		static bool IsSelfSkill(int skillId);

		/// <summary>
		/// Gets all loaded skills.
		/// </summary>
		static IReadOnlyDictionary<int, SkillBMD*> *GetAllSkills();

		/// <summary>
		/// Gets skill mana cost.
		/// </summary>
		static unsigned short GetSkillManaCost(int skillId);

		/// <summary>
		/// Gets skill AG cost.
		/// </summary>
		static unsigned short GetSkillAGCost(int skillId);

		/// <summary>
		/// Gets skill range/distance.
		/// </summary>
		static unsigned int GetSkillRange(int skillId);

		/// <summary>
		/// Gets skill cooldown delay in milliseconds.
		/// </summary>
		static int GetSkillCooldown(int skillId);

		/// <summary>
		/// Gets required level for skill.
		/// </summary>
		static unsigned short GetRequiredLevel(int skillId);

//		#endregion
	};
}
