#include "LangGateReader.h"
#include "Gate.h"

namespace Client::Data::LANG
{

	std::unordered_map<int, Gate> LangGateReader::Read(std::vector<unsigned char> &buffer)
	{
		std::unordered_map<int, Gate> list = [];
		auto str = euckr->GetString(buffer);
		auto lines = str.Split(L"\r\n").Where([&] (std::any line)
		{
			return line->Length > 0 && std::isdigit(line[0]);
		})->ToArray();
		for (auto line : lines)
		{
			auto parts = line->Split(L'\t');
			if (parts[0] == L"0")
			{
				continue;
			}
			Gate gate = Gate()
			{
				Id = std::stoi(parts[0]), Flag = std::stoi(parts[1]), Map = std::stoi(parts[2]), X1 = std::stoi(parts[3]), Y1 = std::stoi(parts[4]), X2 = std::stoi(parts[5]), Y2 = std::stoi(parts[6]), Target = std::stoi(parts[7]), Direction = std::stoi(parts[8]), Level = std::stoi(parts[9]), Unk1 = std::stoi(parts[10]), Unk2 = std::stoi(parts[11]),
			};
			list.emplace(gate.Id, gate);
		}
		return list;
	}
}
