#include "SkillDatabase.h"
#include "../../Constants.h"

using namespace Client::Data::BMD;
using namespace Microsoft::Extensions::Logging;

namespace Client::Main::Core::Utilities
{

std::optional<ILogger*> SkillDatabase::_logger = MuGame::getAppLoggerFactory() == nullptr ? nullptr : MuGame::getAppLoggerFactory()->CreateLogger(L"SkillDatabase");
std::unordered_map<int, SkillBMD*> SkillDatabase::_skillDefinitions = [];

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public static async Task Initialize()
	Task *SkillDatabase::Initialize()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		_skillDefinitions = await InitializeSkillData();
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: private static async Task<Dictionary<int, SkillBMD>> InitializeSkillData()
	Task<std::unordered_map<int, SkillBMD*>> *SkillDatabase::InitializeSkillData()
	{
		auto skillPath = FileSystem::combine(Constants::DataPath, L"Local", L"skill.bmd");
		auto reader = new SkillBMDReader();
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		auto skills = await reader->Load(skillPath);
		!_logger ? nullptr : _logger.LogInformation(StringHelper::formatSimple(L"Loaded {0} skills from skill_eng.bmd", skills->Count));

		delete reader;
		return skills;
	}

//C# TO C++ CONVERTER WARNING: Nullable reference types have no equivalent in C++:
//ORIGINAL LINE: public static SkillBMD? GetSkillDefinition(int skillId)
	SkillBMD *SkillDatabase::GetSkillDefinition(int skillId)
	{
		TValue def;
		std::unordered_map<int, SkillBMD*>::const_iterator _skillDefinitions_iterator = _skillDefinitions.find(skillId);
		def = _skillDefinitions_iterator->second;
		return def;
	}

	std::wstring SkillDatabase::GetSkillName(int skillId)
	{
		std::wstring tempVar = GetSkillDefinition(skillId).getName();
		return GetSkillDefinition(skillId) == nullptr ? L"" : (tempVar != nullptr) ? tempVar : StringHelper::formatSimple(L"Unknown Skill {0}", skillId);
	}

	SkillType SkillDatabase::GetSkillType(int skillId)
	{
		return SkillDefinitions::GetSkillType(skillId);
	}

	int SkillDatabase::GetSkillAnimation(int skillId)
	{
		return SkillDefinitions::GetSkillAnimation(skillId);
	}

	bool SkillDatabase::IsAreaSkill(int skillId)
	{
		return SkillDefinitions::IsAreaSkill(skillId);
	}

	bool SkillDatabase::IsTargetSkill(int skillId)
	{
		return SkillDefinitions::IsTargetSkill(skillId);
	}

	bool SkillDatabase::IsSelfSkill(int skillId)
	{
		return SkillDefinitions::IsSelfSkill(skillId);
	}

	IReadOnlyDictionary<int, SkillBMD*> *SkillDatabase::GetAllSkills()
	{
		return _skillDefinitions;
	}

	unsigned short SkillDatabase::GetSkillManaCost(int skillId)
	{
		unsigned short tempVar = GetSkillDefinition(skillId).getManaCost();
		return GetSkillDefinition(skillId) == nullptr ? nullptr : (tempVar != nullptr) ? tempVar : 0;
	}

	unsigned short SkillDatabase::GetSkillAGCost(int skillId)
	{
		unsigned short tempVar = GetSkillDefinition(skillId).getAbilityGaugeCost();
		return GetSkillDefinition(skillId) == nullptr ? nullptr : (tempVar != nullptr) ? tempVar : 0;
	}

	unsigned int SkillDatabase::GetSkillRange(int skillId)
	{
		unsigned int tempVar = GetSkillDefinition(skillId).getDistance();
		return GetSkillDefinition(skillId) == nullptr ? nullptr : (tempVar != nullptr) ? tempVar : 0;
	}

	int SkillDatabase::GetSkillCooldown(int skillId)
	{
		int tempVar = GetSkillDefinition(skillId).getDelay();
		return GetSkillDefinition(skillId) == nullptr ? nullptr : (tempVar != nullptr) ? tempVar : 0;
	}

	unsigned short SkillDatabase::GetRequiredLevel(int skillId)
	{
		unsigned short tempVar = GetSkillDefinition(skillId).getRequiredLevel();
		return GetSkillDefinition(skillId) == nullptr ? nullptr : (tempVar != nullptr) ? tempVar : 0;
	}
}
