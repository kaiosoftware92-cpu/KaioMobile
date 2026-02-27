#include "LangSkillReader.h"
#include "Skill.h"

namespace Client::Data::LANG
{

	std::unordered_map<int, Skill> LangSkillReader::Read(std::vector<unsigned char> &buffer)
	{
		std::unordered_map<int, Skill> list = [];
		auto str = euckr->GetString(buffer);
		auto lines = str.Split(L"\r\n").Where([&] (std::any line)
		{
			return line->Length > 0 && std::isdigit(line[0]);
		})->ToArray();
		for (auto line : lines)
		{
			auto parts = line->Split(L'\t');
			Skill entry = Skill()
			{
				Id = std::stoi(parts[0]), Name = parts[1]->Trim(L'"'), Level = std::stoi(parts[2]), Damage = std::stoi(parts[3]), ManaCost = std::stoi(parts[4]), AGCost = std::stoi(parts[5]), Distance = std::stoi(parts[6]), Delay = std::stoi(parts[7]), ReqEne = std::stoi(parts[8]), ReqStr = std::stoi(parts[9]), ReqDex = std::stoi(parts[10]), ReqVit = std::stoi(parts[11]), ReqCmd = std::stoi(parts[12]), ElementalType = std::stoi(parts[13]), UseType = std::stoi(parts[14]), Value1 = std::stoi(parts[15]), BaseSkill = std::stoi(parts[16]), ReqKillCount = std::stoi(parts[17]), Status1 = std::stoi(parts[18]), Status2 = std::stoi(parts[19]), Status3 = std::stoi(parts[20]), DW = std::stoi(parts[21]), DK = std::stoi(parts[22]), FE = std::stoi(parts[23]), MG = std::stoi(parts[24]), DL = std::stoi(parts[25]), SU = std::stoi(parts[26]), RF = std::stoi(parts[27]), GL = std::stoi(parts[28]), RW = std::stoi(parts[29]), SL = std::stoi(parts[30]), GC = std::stoi(parts[31]), KM = std::stoi(parts[32]), LM = std::stoi(parts[33]), IK = std::stoi(parts[34]), AL = std::stoi(parts[35]), Value2 = std::stoi(parts[36]), Value3 = std::stoi(parts[37]), Value4 = std::stoi(parts[38]), Value5 = std::stoi(parts[39]), Value39 = std::stoi(parts[40]), Value40 = std::stoi(parts[41]), Value41 = std::stoi(parts[42]), Value42 = std::stoi(parts[43]), Value43 = std::stoi(parts[44]), Value44 = std::stoi(parts[45]), BuffIcon = std::stoi(parts[46]), Animation = std::stoi(parts[47]), Value47 = std::stoi(parts[48]), Value48 = std::stoi(parts[49]), Value49 = std::stoi(parts[50]), Value50 = std::stoi(parts[51]), Value51 = std::stoi(parts[52]), ScalingStat = std::stoi(parts[53]), ScalingStatValue = std::stoi(parts[54]), ScalingStat2 = std::stoi(parts[55]), ScalingStat2Value = std::stoi(parts[56]), ImprintDMG = std::stoi(parts[57]), Value57 = std::stoi(parts[58]), Value58 = std::stoi(parts[59]),
			};
			list.emplace(entry.Id, entry);
		}
		return list;
	}
}
